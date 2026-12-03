#include <Core/Log.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif
//
// Created by mhalden on 01/09/2026.
//
namespace
{
    const auto ProgramStart = std::chrono::steady_clock::now();

    // Just to enable colours in logging for Windows. Linux superiority (its enabled by default on Linux without extra code)
    const bool ColourEnabled = []
    {
#ifdef _WIN32
        const HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (not GetConsoleMode(out, &mode))
            return false;
        return SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
#else
        return true;
#endif
    }();


    float SecondsSinceStart()
    {
        const std::chrono::duration<float> elapsed = std::chrono::steady_clock::now() - ProgramStart;
        return elapsed.count();
    }

    const char* LevelName(Spurv::LogLevel level)
    {
        switch (level)
        {
            case Spurv::LogLevel::Verbose:
                return "VERBOSE";
                break;
            case Spurv::LogLevel::Game:
                return "GAME";
                break;
            case Spurv::LogLevel::Info:
                return "INFO";
                break;
            case Spurv::LogLevel::Warning:
                return "WARNING";
                break;
            case Spurv::LogLevel::Error:
                return "ERROR";
                break;
            case Spurv::LogLevel::Fatal:
                return "FATAL";
                break;
        }
        return "UNKNOWN";
    }
    const char* LevelColour(Spurv::LogLevel level)
    {
        switch (level)
        {
            case Spurv::LogLevel::Verbose:
                return "\033[90m";
                break;
            case Spurv::LogLevel::Game:
                return "\033[32m";
                break;
            case Spurv::LogLevel::Info:
                return "\033[0m";
                break;
            case Spurv::LogLevel::Warning:
                return "\033[33m";
                break;
            case Spurv::LogLevel::Error:
                return "\033[91m";
                break;
            case Spurv::LogLevel::Fatal:
                return "\033[97;41m";
                break;
        }
        return "\033[0m";
    }
}


bool Spurv::LoadedWrongFileLog(const std::string_view category, const std::string& path, const std::vector<std::string>& fileTypes)
{
    LogFormatted(LogLevel::Error, category, "Failed to open: {}", path);


    const std::filesystem::path folder = std::filesystem::path(path).parent_path();

    // Goes trough all files in the same folder/directory to see if there are any familiar files with similar name and same filetype
    // Not perfect, as it only checks first letter, so please write the first letter at leat correct
    std::error_code errorCode;
    std::vector<std::filesystem::directory_entry> possibleFileEntries;
    for (const std::filesystem::directory_entry& fileEntry : std::filesystem::directory_iterator(folder, errorCode))
    {
        if (not fileEntry.is_regular_file())
            continue;

        if (not fileTypes.empty())
        {
            bool fileTypeFound = false;
            for (const std::string& fileType : fileTypes)
            {
                if (fileEntry.path().extension() == fileType)
                    fileTypeFound = true;
            }
            if (not fileTypeFound)
                continue;
        }


        if (fileEntry.path().stem().string().starts_with(std::filesystem::path(path).stem().string()) and
            fileEntry.path().extension().string().starts_with(std::filesystem::path(path).extension().string()))
        {
            possibleFileEntries.push_back(fileEntry);
        }
    }

    if (not possibleFileEntries.empty())
        LogFormatted(LogLevel::Error, category, "Perhaps you meant to load in:");
    for (const std::filesystem::directory_entry& fileEntry : possibleFileEntries)
    {
        LogFormatted(LogLevel::Error, category, " - {}", fileEntry.path().filename().string());
    }
    possibleFileEntries.clear();





    // Goes trough the folders in the engine, to see if there is a folder with a similar name
    // Not perfect, as it only checks first letter, so please write the first letter at leat correct
    std::vector<std::filesystem::directory_entry> possibleFolderEntries;
    if (errorCode)
    {
        LogFormatted(LogLevel::Error, category, "No such folder or directory as: {} in the path {}", folder.string(), path);

        for (const std::filesystem::directory_entry& folderEntry : std::filesystem::directory_iterator(std::filesystem::absolute(folder).parent_path()))
        {
            if (not is_directory(folderEntry))
                continue;

            if (folderEntry.path().string().starts_with(std::filesystem::absolute(folder).string()))
            {
                possibleFolderEntries.emplace_back(folderEntry);
            }
        }
    }
    if (not possibleFolderEntries.empty())
        LogFormatted(LogLevel::Error, category, "Perhaps you meant the folder or directory:");
    for (const std::filesystem::directory_entry& folderEntry : possibleFolderEntries)
    {
        LogFormatted(LogLevel::Error, category, " - /{}", folderEntry.path().filename().string());
    }
    possibleFolderEntries.clear();

    return true;
}



void Spurv::LogMessage(LogLevel level, std::string_view category, std::string_view message)
{
    const char* colour = "";
    const char* reset = "";

    if (ColourEnabled)
    {
        colour = LevelColour(level);
        reset = "\033[0m";
    }


    std::cout << std::format("{}[{:8.4f}] [{:<7}] [{}] {}{}\n",
        colour, SecondsSinceStart(), LevelName(level), category, message, reset) << std::flush;
}
