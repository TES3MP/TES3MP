#include "RequiredDataFilesGenerator.hpp"

#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>

#include <components/files/collections.hpp>
#include <components/files/configurationmanager.hpp>
#include <components/files/escape.hpp>
#include <components/misc/stringops.hpp>

#include <components/openmw-mp/Utils.hpp>

namespace
{
    const char* const generatorOption = "generate-required-data-files";

    std::string jsonEscape(const std::string& str)
    {
        std::ostringstream escaped;
        for (std::string::const_iterator it = str.begin(); it != str.end(); ++it)
        {
            unsigned char c = static_cast<unsigned char>(*it);
            if (c == '"')
                escaped << "\\\"";
            else if (c == '\\')
                escaped << "\\\\";
            else if (c < 0x20)
                escaped << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c) << std::dec;
            else
                escaped << *it;
        }
        return escaped.str();
    }
}

namespace mwmp
{
    bool isRequiredDataFilesGeneratorRequested(int argc, char* argv[])
    {
        const std::string option = std::string("--") + generatorOption;
        for (int i = 1; i < argc; ++i)
        {
            if (argv[i] == option || std::strncmp(argv[i], (option + "=").c_str(), option.size() + 1) == 0)
                return true;
        }
        return false;
    }

    int generateRequiredDataFiles(int argc, char* argv[])
    {
        namespace bpo = boost::program_options;

        try
        {
            Files::ConfigurationManager cfgMgr;

            // The same options, with the same types, that the client uses to find its data files
            bpo::options_description desc("Syntax: tes3mp-server --generate-required-data-files[=<output file>] [options]\nAllowed options");
            desc.add_options()
                ("help", "print this help message")
                (generatorOption, bpo::value<std::string>()->implicit_value(""),
                    "generate requiredDataFiles.json for the data files selected in openmw.cfg and quit.\n"
                    "Without a file name the result is printed to the standard output")
                ("replace", bpo::value<Files::EscapeStringVector>()->default_value(Files::EscapeStringVector(), "")
                    ->multitoken()->composing(), "settings where the values from the current source should replace those from lower-priority sources instead of being appended")
                ("data", bpo::value<Files::EscapePathContainer>()->default_value(Files::EscapePathContainer(), "data")
                    ->multitoken()->composing(), "set data directories (later directories have higher priority)")
                ("data-local", bpo::value<Files::EscapePath>()->default_value(Files::EscapePath(), ""),
                    "set local data directory (highest priority)")
                ("content", bpo::value<Files::EscapeStringVector>()->default_value(Files::EscapeStringVector(), "")
                    ->multitoken()->composing(), "content file(s): esm/esp, or omwgame/omwaddon")
                ("fs-strict", bpo::value<bool>()->implicit_value(true)
                    ->default_value(false), "strict file system handling (no case folding)");

            // Read the command line and the config files in the same order as the client
            bpo::variables_map variables;
            bpo::parsed_options commandLine = bpo::command_line_parser(argc, argv).options(desc).run();
            bpo::store(commandLine, variables);
            bpo::notify(variables);

            if (variables.count("help"))
            {
                std::cout << desc << std::endl;
                return 0;
            }

            // If no openmw.cfg can be found at all, the steps below would drop the composing
            // options given on the command line, so read the config files the way
            // ConfigurationManager::readConfiguration does, but only when there is one
            bool haveConfig = false;
            for (const boost::filesystem::path& dir : { cfgMgr.getUserConfigPath(), cfgMgr.getLocalPath(), cfgMgr.getGlobalPath() })
                haveConfig = haveConfig || boost::filesystem::is_regular_file(dir / "openmw.cfg");

            bpo::variables_map composingVariables;
            if (haveConfig)
            {
                composingVariables = cfgMgr.separateComposingVariables(variables, desc);
                cfgMgr.readConfiguration(variables, desc, true);
                cfgMgr.mergeComposingVariables(variables, composingVariables, desc);
            }

            Files::PathContainer dataDirs(Files::EscapePath::toPathContainer(variables["data"].as<Files::EscapePathContainer>()));

            Files::PathContainer::value_type local(variables["data-local"].as<Files::EscapePath>().mPath);
            if (!local.empty())
                dataDirs.push_back(local);

            cfgMgr.processPaths(dataDirs);

            std::vector<std::string> content = variables["content"].as<Files::EscapeStringVector>().toStdStringVector();
            if (content.empty())
            {
                std::cerr << "No content file given (esm/esp, nor omwgame/omwaddon). Check the content= lines in openmw.cfg." << std::endl;
                return 1;
            }

            std::set<std::string> contentDedupe;
            for (const std::string& contentFile : content)
            {
                if (!contentDedupe.insert(contentFile).second)
                {
                    std::cerr << "Content file specified more than once: " << contentFile << std::endl;
                    return 1;
                }
            }

            Files::Collections collections(dataDirs, !variables["fs-strict"].as<bool>());

            std::ostringstream output;
            output << "// Generated by tes3mp-server --generate-required-data-files from the content files in openmw.cfg" << std::endl;
            output << "[" << std::endl;

            bool missing = false;
            for (size_t i = 0; i < content.size(); ++i)
            {
                const std::string& contentFile = content[i];
                boost::filesystem::path filename(contentFile);
                std::string extension = filename.extension().string();
                Misc::StringUtils::lowerCaseInPlace(extension);

                const Files::MultiDirCollection& collection = collections.getCollection(extension);
                if (!collection.doesExist(contentFile))
                {
                    std::cerr << "Content file not found in the data directories: " << contentFile << std::endl;
                    missing = true;
                    continue;
                }

                unsigned int crc32 = Utils::crc32Checksum(collection.getPath(contentFile).string());
                output << "    {\"" << jsonEscape(contentFile) << "\": [\"0x" << std::uppercase << std::hex
                       << std::setw(8) << std::setfill('0') << crc32 << std::dec << "\"]}"
                       << (i + 1 < content.size() ? "," : "") << std::endl;
            }

            if (missing)
                return 1;

            output << "]" << std::endl;

            std::string outputFile = variables[generatorOption].as<std::string>();
            if (outputFile.empty())
            {
                std::cout << output.str();
                return 0;
            }

            if (boost::filesystem::exists(outputFile))
            {
                std::cerr << "Refusing to overwrite existing file: " << outputFile << std::endl;
                return 1;
            }

            std::ofstream file(outputFile.c_str(), std::ios::binary);
            file << output.str();
            file.close();
            if (!file)
            {
                std::cerr << "Could not write " << outputFile << std::endl;
                return 1;
            }

            std::cerr << "Wrote " << outputFile << " with " << content.size() << " data file(s)." << std::endl;
            return 0;
        }
        catch (std::exception& e)
        {
            std::cerr << "Could not generate requiredDataFiles.json: " << e.what() << std::endl;
            return 1;
        }
    }
}
