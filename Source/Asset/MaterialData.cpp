//
// Created by mhalden on 11/10/2026.
//

#include <Asset/MaterialData.h>
#include <fstream>
#include <filesystem>
#include <Tools/GlmJson.h>
#include <Core/Log.h>


std::optional<Spurv::Rendering::Internal::MaterialData> Spurv::Rendering::Internal::LoadMaterialFile(const std::string &filePath)
{
    std::ifstream file(filePath);
    if (not file.is_open())
    {
        LOG(Material, LogLevel::Error, "No material: {}",  filePath);
        return std::nullopt;
    }

    nlohmann::json jsonContent = nlohmann::json::parse(file, nullptr, false);
    if (jsonContent.is_discarded())
    {
        LOG(Material, LogLevel::Error, "Could not open material: {}",  filePath);
        return std::nullopt;
    }

    if (not jsonContent.is_object())
    {
        LOG(Material, LogLevel::Error, "No material in: {}",  filePath);
        return std::nullopt;
    }

    MaterialData newMaterialData;
    newMaterialData.ShaderName = jsonContent.value("shader", "Basic");
    newMaterialData.AlbedoTexture = jsonContent.value("albedoTexture", "engine:WhiteTexture");
    newMaterialData.Colour = jsonContent.value("colour", glm::vec3(1.0f));

    return newMaterialData;
}

bool Spurv::Rendering::Internal::SaveMaterialFile(const Rendering::Internal::MaterialData &material, const std::string &filePath)
{
    std::filesystem::create_directories(std::filesystem::path(filePath).parent_path());

    nlohmann::json jsonContent;

    jsonContent["shader"] = material.ShaderName;
    if (not material.AlbedoTexture.empty())
        jsonContent["albedoTexture"] = material.AlbedoTexture;
    jsonContent["colour"] = material.Colour;

    std::ofstream file(filePath);
    if (not file.is_open())
    {
        LOG(Material, LogLevel::Error, "Could not save Material to: {}",  filePath);
        return false;
    }
    file << jsonContent.dump(4);

    return true;
}
