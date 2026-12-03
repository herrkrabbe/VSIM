//
// Created by mhalden on 01/09/2026.
//

#ifndef SPURV_LOG_H
#define SPURV_LOG_H

#include <format>
#include <string_view>
#include <utility>
#include <vector>



namespace Spurv
{
enum class LogLevel
{
    Verbose,
    Game,
    Info,
    Warning,
    Error,
    Fatal
};

bool LoadedWrongFileLog(const std::string_view category, const std::string& path, const std::vector<std::string>& fileTypes = {});

void LogMessage(LogLevel level, std::string_view category, std::string_view message);

template <typename... Args>
void LogFormatted(LogLevel level, std::string_view category,
        std::format_string<Args...> format, Args&&... args)
{
    LogMessage(level, category, std::format(format, std::forward<Args>(args)...));
}
}
#define LOG(Category, Level, ...) Spurv::LogFormatted(Level, #Category, __VA_ARGS__)


#endif //SPURV_LOG_H
