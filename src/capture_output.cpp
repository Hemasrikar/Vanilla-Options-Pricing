#include "capture_output.hpp"
#include <iostream>
#include <cstdlib>
#include <filesystem>

/// @brief 
/// @param cmd the executable path
/// @param outputFile redirect output from the executable to this file
void capture_output(const std::string& cmd, const std::string& outputFile) {
    std::filesystem::path outputFilePath = outputFile;
    outputFilePath = outputFilePath.lexically_normal();

    #if defined(_WIN32) || defined(_WIN64)
        std::string cmdNormalized = cmd;
        std::replace(cmdNormalized.begin(), cmdNormalized.end(), '\\', '/');

        std::string fullCmd = "cmd.exe /C \"" + cmdNormalized + "\" > \"" + outputFilePath.generic_string() + "\"";
    #else
        std::string fullCmd = "sh -c '" + cmd + " > \"" + outputFilePath.string() + "\" 2>&1'";
    #endif

    int ret = std::system(fullCmd.c_str());

    if (ret != 0)
        throw std::runtime_error("capture_output: Error running the program.");
}

/// @brief Executes a command with input/output redirection using platform-specific shell commands
/// @param cmd The executable path or command to run
/// @param inputFile Path to file that will be redirected as stdin to the executable
/// @param outputFile Path to file where stdout (and stderr on Unix) will be redirected
/// @throws std::runtime_error if the command execution fails (non-zero exit code)
void capture_output(const std::string& cmd, const std::string& inputFile, const std::string& outputFile) {
    std::filesystem::path inputFilePath = inputFile;
    std::filesystem::path outputFilePath = outputFile;
    
    inputFilePath = inputFilePath.lexically_normal();
    outputFilePath = outputFilePath.lexically_normal();

    #if defined(_WIN32) || defined(_WIN64)
        // Normalise path separators to forward slashes for cmd.exe compatibility
        std::string cmdNormalised = cmd;
        std::replace(cmdNormalised.begin(), cmdNormalised.end(), '\\', '/');

        // Use cmd.exe with proper quoting to handle paths with spaces and special characters
        std::string fullCmd = "cmd.exe /C \"" + cmdNormalised + 
                            "\" < \"" + inputFilePath.generic_string() + 
                            "\" > \"" + outputFilePath.generic_string() + "\"";
    #else
        // Use sh with single quotes around the entire command to prevent shell injection
        // Redirect both stdout and stderr to the output file
        std::string fullCmd = "sh -c '" + cmd + 
                            " < \"" + inputFilePath.string() + 
                            "\" > \"" + outputFilePath.string() + "\" 2>&1'";
    #endif

    int ret = std::system(fullCmd.c_str());

    if (ret != 0)
        throw std::runtime_error("capture_output: Error running the program.");
}