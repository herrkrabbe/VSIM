//
// Created by marti on 17/10/2026.
//

#ifndef SPURV_ASSETHANDLE_H
#define SPURV_ASSETHANDLE_H

#include <Core/Handle.h>
#include <string>

namespace Spurv::Rendering::Internal
{
class Mesh;
class Material;
class Texture;
}

namespace Spurv
{
class SoundData;
}

namespace Spurv
{

using MeshHandle = Internal::Handle<Rendering::Internal::Mesh>;
using MeshFilepathHandle = Internal::Handle<std::string>;

using MaterialHandle = Internal::Handle<Rendering::Internal::Material>;
using MaterialFilepathHandle = Internal::Handle<std::string>;

using TextureHandle = Internal::Handle<Rendering::Internal::Texture>;
using TextureFilepathHandle = Internal::Handle<std::string>;

using SoundHandle = Internal::Handle<SoundData>;
using SoundFilepathHandle = Internal::Handle<std::string>;

}

#endif //SPURV_ASSETHANDLE_H
