/**
 * @file Shell.cpp
 * @brief Implementation of Shell class methods.
 */

#include "Shell.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>

Shell::Shell(const std::string& logPath)
    : m_logger(logPath), m_isRunning(true) {}

void Shell::printPrompt() const {
    std::cout << "MiniShell> " << std::flush;
}

bool Shell::isBuiltIn(const std::string& cmdName) {
    std::string lowerCmd = cmdName;
    std::transform(lowerCmd.begin(), lowerCmd.end(), lowerCmd.begin(), ::tolower);
    return (lowerCmd == "help" || lowerCmd == "clear" || lowerCmd == "cls" ||
            lowerCmd == "history" || lowerCmd == "exit");
}

void Shell::printHelp() const {
    std::cout << "\n=========================================\n"
              << "          MINI SHELL HELP MENU           \n"
              << "=========================================\n"
              << "Built-in Commands:\n"
              << "  help                - Display this help menu\n"
              << "  clear / cls         - Clear terminal screen\n"
              << "  history             - View all executed commands in current session\n"
              << "  exit                - Terminate Mini Shell gracefully\n\n"
              << "System Commands Supported (Examples):\n"
              << "  dir / ls            - List files in current directory\n"
              << "  pwd                 - Display current working directory\n"
              << "  date                - Display current system date and time\n"
              << "  echo <message>      - Output text message\n"
              << "  whoami              - Display current user name\n\n"
              << "Output Redirection Syntax:\n"
              << "  <command> > <file>  - Redirect command output to a file\n"
              << "  Example: dir > files.txt\n\n"
              << "Batch Mode Execution:\n"
              << "  minishell commands.txt - Execute commands from batch file\n"
              << "=========================================\n\n";
}

void Shell::printHistory() const {
    std::cout << "\n--- Command History (" << m_history.size() << " entries) ---\n";
    if (m_history.empty()) {
        std::cout << "  (No commands executed yet)\n";
    } else {
        for (size_t i = 0; i < m_history.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << m_history[i] << "\n";
        }
    }
    std::cout << "-------------------------------------------\n\n";
}

void Shell::clearScreen() const {
#if defined(_WIN32) || defined(_WIN64)
    std::system("cls");
#else
    std::system("clear");
#endif
}

void Shell::handleBuiltIn(const ParsedCommand& cmd) {
    std::string lowerCmd = cmd.commandName;
    std::transform(lowerCmd.begin(), lowerCmd.end(), lowerCmd.begin(), ::tolower);

    // Optional redirection handling for built-ins
    std::streambuf* origCoutBuffer = nullptr;
    std::ofstream fileStream;

    if (cmd.hasRedirection) {
        fileStream.open(cmd.outputFile, std::ios::out | std::ios::trunc);
        if (!fileStream.is_open()) {
            std::cerr << "Error: Could not open output redirection file: " << cmd.outputFile << "\n";
            m_logger.logCommand(cmd.rawCommand, false, "Failed to open output file for redirection");
            return;
        }
        origCoutBuffer = std::cout.rdbuf();
        std::cout.rdbuf(fileStream.rdbuf());
    }

    if (lowerCmd == "help") {
        printHelp();
        m_logger.logCommand(cmd.rawCommand, true);
    } else if (lowerCmd == "clear" || lowerCmd == "cls") {
        clearScreen();
        m_logger.logCommand(cmd.rawCommand, true);
    } else if (lowerCmd == "history") {
        printHistory();
        m_logger.logCommand(cmd.rawCommand, true);
    } else if (lowerCmd == "exit") {
        std::cout << "Exiting Mini Shell. Goodbye!\n";
        m_isRunning = false;
        m_logger.logCommand(cmd.rawCommand, true);
    }

    // Restore stdout if redirected
    if (cmd.hasRedirection && origCoutBuffer != nullptr) {
        std::cout.rdbuf(origCoutBuffer);
        fileStream.close();
        std::cout << "Command output redirected to " << cmd.outputFile << " successfully.\n";
    }
}

void Shell::executeExternalCommand(const ParsedCommand& cmd) {
    std::string systemCmdStr = cmd.commandName;
    for (const auto& arg : cmd.args) {
        systemCmdStr += " ";
        // Wrap arguments containing spaces in double quotes
        if (arg.find(' ') != std::string::npos) {
            systemCmdStr += "\"" + arg + "\"";
        } else {
            systemCmdStr += arg;
        }
    }

    if (cmd.hasRedirection) {
        systemCmdStr += " > " + cmd.outputFile;
    }

    int retCode = std::system(systemCmdStr.c_str());

    if (retCode == 0) {
        if (cmd.hasRedirection) {
            std::cout << "Command executed successfully. Output saved to " << cmd.outputFile << "\n";
        }
        m_logger.logCommand(cmd.rawCommand, true);
    } else {
        std::cerr << "Error: Command failed or not found (Exit code: " << retCode << ")\n";
        m_logger.logCommand(cmd.rawCommand, false, "Exit code: " + std::to_string(retCode));
    }
}

bool Shell::executeLine(const std::string& line) {
    ParsedCommand parsed = CommandParser::parse(line);

    if (!parsed.isValid) {
        // Handle empty input gracefully without log noise or error if whitespace
        if (parsed.errorMessage == "Empty input.") {
            return m_isRunning;
        }
        std::cerr << "Error: " << parsed.errorMessage << "\n";
        m_logger.logCommand(line, false, parsed.errorMessage);
        return m_isRunning;
    }

    // Record non-empty valid raw line into in-memory history
    m_history.push_back(line);

    if (isBuiltIn(parsed.commandName)) {
        handleBuiltIn(parsed);
    } else {
        executeExternalCommand(parsed);
    }

    return m_isRunning;
}

void Shell::runInteractive() {
    std::cout << "=========================================\n"
              << "           Welcome to Mini Shell          \n"
              << "  Type 'help' for commands or 'exit' to quit\n"
              << "=========================================\n\n";

    std::string inputLine;
    while (m_isRunning) {
        printPrompt();
        if (!std::getline(std::cin, inputLine)) {
            // EOF reached (Ctrl+D / Ctrl+Z)
            std::cout << "\nEOF received. Exiting Mini Shell.\n";
            break;
        }
        executeLine(inputLine);
    }
}

bool Shell::executeBatchFile(const std::string& filePath) {
    std::ifstream batchFile(filePath);
    if (!batchFile.is_open()) {
        std::cerr << "Error: Could not open batch file '" << filePath << "'\n";
        m_logger.logCommand("Batch File Execution: " + filePath, false, "File not found or unreadable");
        return false;
    }

    std::cout << "--- Executing Batch File: " << filePath << " ---\n";
    std::string line;
    int lineNum = 0;

    while (std::getline(batchFile, line) && m_isRunning) {
        lineNum++;
        std::string trimmed = CommandParser::trim(line);
        if (trimmed.empty() || trimmed[0] == '#') {
            continue; // Skip blank lines and comment lines starting with #
        }

        std::cout << "\nBatch[" << lineNum << "]> " << line << "\n";
        executeLine(line);
    }

    std::cout << "\n--- Completed Batch File Execution ---\n\n";
    batchFile.close();
    return true;
}
