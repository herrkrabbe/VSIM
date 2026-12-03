#include <Renderer/Shader.h>


#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <Core/Log.h>
std::string Spurv::Rendering::Internal::Shader::readShader(const std::string& path)
{
    std::ifstream file(path);
    if (not file.is_open())
    {
        bool loadedWrongFile = Spurv::LoadedWrongFileLog(std::string_view("Shader"),path, {".vert", ".frag", ".comp"});
        if (loadedWrongFile)
            return {};
    }

    std::stringstream ss;
    ss << file.rdbuf();

    LOG(Shader, Spurv::LogLevel::Info, "Loaded in: {}", path);
    return ss.str();
}

unsigned int Spurv::Rendering::Internal::Shader::compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (not success)
    {
        char log[512];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        LOG(Shader, LogLevel::Error, "Compile failed:\n{}", log);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}




Spurv::Rendering::Internal::Shader::Shader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
{
    std::string vertexSource = readShader(vertexShaderPath);
    std::string fragmentSource = readShader(fragmentShaderPath);

    if (vertexSource.empty() or fragmentSource.empty())
    {
        return;
    }

    unsigned int vertex = compileShader(GL_VERTEX_SHADER, vertexSource.c_str());
    unsigned int fragment = compileShader(GL_FRAGMENT_SHADER, fragmentSource.c_str());

    if (vertex == 0 or fragment == 0)
    {
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return;
    }

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (not success)
    {
        char log[512];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        LOG(Shader, LogLevel::Error, "Program link failed:\n{}", log);
        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    
    id = program;
    cacheActiveUniformLocations();
}



Spurv::Rendering::Internal::Shader::Shader(const std::string &computeShaderPath)
{
    std::string computeSource = readShader(computeShaderPath);
    if (computeSource.empty())
    {
        return;
    }

    unsigned int compute = compileShader(GL_COMPUTE_SHADER, computeSource.c_str());

    if (compute == 0)
    {
        glDeleteShader(compute);
        return;
    }

    unsigned int program = glCreateProgram();
    glAttachShader(program, compute);
    glLinkProgram(program);

    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (not success)
    {
        char log[512];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        LOG(Shader, LogLevel::Error, "Program link failed:\n{}", log);
        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(compute);

    id = program;
    cacheActiveUniformLocations();
}




Spurv::Rendering::Internal::Shader::~Shader()
{
    glDeleteProgram(id);
}

Spurv::Rendering::Internal::Shader& Spurv::Rendering::Internal::Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        reset();
        id = other.id;
        ActiveUniformLocations = std::move(other.ActiveUniformLocations);
        other.id = 0;
        other.ActiveUniformLocations.clear();
    }
    return *this;
}

Spurv::Rendering::Internal::Shader::Shader(Shader&& other) noexcept
    : id(other.id), ActiveUniformLocations(std::move(other.ActiveUniformLocations))
{
    other.id = 0;
    other.ActiveUniformLocations.clear();
}

void Spurv::Rendering::Internal::Shader::use() const
{
    glUseProgram(id);
}

bool Spurv::Rendering::Internal::Shader::hasUniform(int location, unsigned int expectedType) const
{
    const auto found = ActiveUniformLocations.find(location);
    if (found == ActiveUniformLocations.end())
        return false;

    if (found->second != expectedType)
    {
        LOG(Shader, LogLevel::Warning, "Location {} holds type {:#x}, expected {:#x} - skipped",
            location, found->second, expectedType);
        return false;
    }

    return true;
}


void Spurv::Rendering::Internal::Shader::setVec4(int location, float x, float y, float z, float w) const
{
    if (not hasUniform(location, GL_FLOAT_VEC4))
        return;
    glProgramUniform4f(id, location, x, y, z, w);
}

void Spurv::Rendering::Internal::Shader::setVec3(int location, float x, float y, float z) const
{
    if (not hasUniform(location, GL_FLOAT_VEC3))
        return;
    glProgramUniform3f(id, location, x, y, z);
}

void Spurv::Rendering::Internal::Shader::setMat3(int location, const glm::mat3 &valueMatrix) const
{
    if (not hasUniform(location, GL_FLOAT_MAT3))
        return;
    glProgramUniformMatrix3fv(id, location, 1, GL_FALSE, glm::value_ptr(valueMatrix));
}

void Spurv::Rendering::Internal::Shader::setMat4(int location, const glm::mat4& valueMatrix) const
{
    if (not hasUniform(location, GL_FLOAT_MAT4))
        return;
    glProgramUniformMatrix4fv(id, location, 1, GL_FALSE, glm::value_ptr(valueMatrix));
}

void Spurv::Rendering::Internal::Shader::setSampler2D(int location, int textureUnit) const
{
    if (not hasUniform(location, GL_SAMPLER_2D))
        return;
    glProgramUniform1i(id, location, textureUnit);
}

void Spurv::Rendering::Internal::Shader::setInt(int location, int value) const
{
    if (not hasUniform(location, GL_INT))
        return;
    glProgramUniform1i(id, location, value);
}


void Spurv::Rendering::Internal::Shader::reset() noexcept
{
    glDeleteProgram(id);
    id = 0;
    ActiveUniformLocations.clear();
}

void Spurv::Rendering::Internal::Shader::cacheActiveUniformLocations()
{
    ActiveUniformLocations.clear();
    if (id == 0)
        return;

    GLint count = 0;
    glGetProgramInterfaceiv(id, GL_UNIFORM, GL_ACTIVE_RESOURCES, &count);

    const GLenum props[2] = {GL_LOCATION, GL_TYPE};
    for (GLint i = 0; i < count; i++)
    {
        GLint values[2] = {-1, 0};
        glGetProgramResourceiv(id, GL_UNIFORM, i, 2, props, 2, nullptr, values);

        if (values[0] >= 0)
            ActiveUniformLocations.emplace(values[0], static_cast<unsigned int>(values[1]));
    }
}
