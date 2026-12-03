//
// Created by marti on 04/09/2026.
//

#include <Renderer/GLDebug.h>

#include <Core/Log.h>
#include <glad/gl.h>

namespace
{
    void GLAPIENTRY OnGLMessage(GLenum, GLuint, GLuint id, GLenum severity,
                                GLsizei, const GLchar* message, const void*)
    {
        Spurv::LogLevel level;
        switch (severity)
        {
            case GL_DEBUG_SEVERITY_HIGH:
                level = Spurv::LogLevel::Error;
                break;
            case GL_DEBUG_SEVERITY_NOTIFICATION:
                level = Spurv::LogLevel::Verbose;
                break;
            default:
                level = Spurv::LogLevel::Warning;
        }
        LogFormatted(level, "GL", "({}) {}", id, message);
    }
}

void Spurv::InstallGLDebugOutput()
{
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(OnGLMessage, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION,
                    0, nullptr, GL_FALSE);
}
