#pragma once

#include <spdlog/sinks/basic_file_sink.h>
#include <filesystem>
#include <Windows.h>       
#include <shlobj.h>         
#include <objbase.h>


std::filesystem::path GetDocumentsPath() {
    wchar_t* pathTmp = nullptr;
    const auto result = SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &pathTmp);

    if (result != S_OK) {
        auto logsFolder = SKSE::log::log_directory();
        if (!logsFolder) {
            SKSE::stl::report_and_fail("SKSE log_directory not provided, logs disabled.");
        }
        return logsFolder.value();  
        
    }

    std::filesystem::path path(pathTmp);
    CoTaskMemFree(pathTmp);
    return path; 
}
std::filesystem::path GetSkyrimLogsFolder()
{
        auto docs = GetDocumentsPath();

        const auto runtime = REL::Module::GetRuntime();

        std::filesystem::path gameFolder;

        switch (runtime) {
        case REL::Module::Runtime::VR:
            gameFolder = "Skyrim VR";
            break;

        case REL::Module::Runtime::AE:
        case REL::Module::Runtime::SE:
        default:
            gameFolder = "Skyrim Special Edition";
            break;
        }

        auto logDir = docs / "My Games" / gameFolder / "SKSE";

        std::filesystem::create_directories(logDir);

        return logDir;
}

void SetupLog() {
    auto logsFolder = GetSkyrimLogsFolder();
    auto pluginName = SKSE::PluginDeclaration::GetSingleton()->GetName();
    auto logFilePath = logsFolder / std::format("{}.log", pluginName);  
    auto fileLoggerPtr = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logFilePath.string(), true);
    auto loggerPtr = std::make_shared<spdlog::logger>("log", std::move(fileLoggerPtr));
    spdlog::set_default_logger(std::move(loggerPtr));
    spdlog::set_level(spdlog::level::debug);
    spdlog::flush_on(spdlog::level::info);
}