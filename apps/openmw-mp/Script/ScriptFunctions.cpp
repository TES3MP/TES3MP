#include "ScriptFunctions.hpp"
#include "API/PublicFnAPI.hpp"
#include <cstdarg>
#include <iostream>
#include <apps/openmw-mp/Player.hpp>
#include <apps/openmw-mp/Networking.hpp>
#include <components/openmw-mp/NetworkMessages.hpp>

template<typename... Types>
constexpr char TypeString<Types...>::value[];
constexpr ScriptFunctionData ScriptFunctions::functions[];

/*
    Start of tes3mp change

    The function addresses are stored outside of the constexpr table, because GCC does not allow
    converting a function pointer to void* in a constant expression (#547, #552)
*/
#define TES3MP_SCRIPT_FUNCTION(name, function) (void*)(function)

void *ScriptFunctions::functionAddresses[]{
        TES3MP_SCRIPT_FUNCTION_LIST
};

#undef TES3MP_SCRIPT_FUNCTION

static_assert(sizeof(ScriptFunctions::functionAddresses) / sizeof(ScriptFunctions::functionAddresses[0]) ==
        sizeof(ScriptFunctions::functions) / sizeof(ScriptFunctions::functions[0]),
        "Script function address table does not match the script function table");

void *ScriptFunctions::GetFunctionAddress(const ScriptFunctionData &data)
{
    return functionAddresses[&data - functions];
}
/*
    End of tes3mp change
*/
constexpr ScriptCallbackData ScriptFunctions::callbacks[];

void ScriptFunctions::MakePublic(ScriptFunc _public, const char *name, char ret_type, const char *def) noexcept
{
    Public::MakePublic(_public, name, ret_type, def);
}

boost::any ScriptFunctions::CallPublic(const char *name, va_list args) noexcept
{
    std::vector<boost::any> params;

    try
    {
        std::string def = Public::GetDefinition(name);
        Utils::getArguments(params, args, def);

        return Public::Call(name, params);
    }
    catch (...) {}

    return 0;
}
