#ifndef OPENMW_MP_REQUIREDDATAFILESGENERATOR_HPP
#define OPENMW_MP_REQUIREDDATAFILESGENERATOR_HPP

#include <string>

namespace mwmp
{
    /*
        Start of tes3mp change

        Generate a requiredDataFiles.json for the data files selected in openmw.cfg (#569)
    */
    bool isRequiredDataFilesGeneratorRequested(int argc, char* argv[]);
    int generateRequiredDataFiles(int argc, char* argv[]);
    /*
        End of tes3mp change
    */
}

#endif
