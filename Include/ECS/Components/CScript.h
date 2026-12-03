//
// Created by marti on 14/10/2026.
//

#ifndef SPURV_SCRIPTCOMPONENTS_H
#define SPURV_SCRIPTCOMPONENTS_H

#include <string>
#include <sol/sol.hpp>


namespace Spurv::Components
{

struct  CScript
{
    std::string mScriptFilePath{};
    bool bDisabled{false};
    sol::table mScriptTable{};

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CScript, mScriptFilePath, bDisabled);
};

}


#endif //SPURV_SCRIPTCOMPONENTS_H
