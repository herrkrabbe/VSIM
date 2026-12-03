#pragma once
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <glm/fwd.hpp>


namespace Spurv::Rendering::Internal
{

class Shader
{
private:
    unsigned int id = 0;
    std::unordered_map<int, unsigned int> ActiveUniformLocations;
    
public:
    Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
    explicit Shader(const std::string& computeShaderPath);
    ~Shader();
    
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader& operator=(Shader&& other) noexcept;
    Shader(Shader&& other) noexcept;
    
    void use() const;
    bool isValid() const { return id != 0; }
    bool hasUniform(int location, unsigned int expectedType) const;

    void setVec4(int location, float x, float y, float z, float w) const;
    void setVec3(int location, float x, float y, float z) const;
    void setMat3(int location, const glm::mat3& valueMatrix) const;
    void setMat4(int location, const glm::mat4& valueMatrix) const;
    void setSampler2D(int location, int textureUnit) const;
    void setInt(int location, int value) const;


    
private:
    void reset() noexcept;
    void cacheActiveUniformLocations();
    std::string readShader(const std::string& path);
    unsigned int compileShader(unsigned int type, const char* source);
};
}