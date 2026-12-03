#ifndef CLINEARPATH_H
#define CLINEARPATH_H

#include <ECS/Components/CTransform.h>
#include <vector>
#include <nlohmann_json/json.hpp>

namespace Spurv::Components
{
struct CLinearPath
{
    std::vector<CTransform> mPath;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(CLinearPath, mPath);
};
}


#endif // CLINEARPATH_H
