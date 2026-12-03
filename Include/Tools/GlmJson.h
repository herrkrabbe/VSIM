#ifndef SPURV_GLMJSON_H
#define SPURV_GLMJSON_H

#include <nlohmann_json/json.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace glm
{

inline void to_json(nlohmann::json& json, const glm::vec3& vector)
{
    json = nlohmann::json::array({vector.x, vector.y, vector.z});
}

inline void from_json(const nlohmann::json& json, glm::vec3& vector)
{
    vector = glm::vec3(json.at(0).get<float>(), json.at(1).get<float>(), json.at(2).get<float>());
}



inline void to_json(nlohmann::json& json, const glm::vec4& vector)
{
    json = nlohmann::json::array({vector.x, vector.y, vector.z, vector.w});
}

inline void from_json(const nlohmann::json& json, glm::vec4& vector)
{
    vector = glm::vec4(json.at(0).get<float>(), json.at(1).get<float>(), json.at(2).get<float>(), json.at(3).get<float>());
}

}

#endif //SPURV_GLMJSON_H
