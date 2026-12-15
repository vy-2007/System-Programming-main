/**
 * @file Shell.h
 * @brief Declaration of Shell class.
 * @details Core engine handling interactive REPL loop, built-in commands (help, clear, history, exit),
 *          system process execution, output redirection, and batch script mode.
 */

#ifndef SHELL_H
#define SHELL_H

#include "CommandParser.h"
#include "Logger.h"
#include <string>
#include <vector>

/**
 * @class Shell
 * @brief Mini Command Shell controller class.
 */
class Shell {
public:
    /**
     * @brief Constructs Shell with default or specified log filepath.
     * @param logPath Target log filepath for session history logging.
     */
    explicit Shell(const std::string& logPath = "logs/command_history.txt");

    /**
     * @brief Destructor for Shell.
     */
    ~Shell() = default;

    /**
     * @brief Starts the interactive REPL shell loop.
     */
    void runInteractive();

    /**
     * @brief Executes a single command string input line.
     * @param line Raw input command string line.
     * @return True if shell should continue running, false if 'exit' command was invoked.
     */
    bool executeLine(const std::string& line);

    /**
     * @brief Executes sequential commands read from a batch text file.
     * @param filePath Path to batch file containing shell commands.
     * @return True if batch execution completed successfully, false on I/O error.
     */
    bool executeBatchFile(const std::string& filePath);

    /**
     * @brief Returns whether shell is currently active and running.
     * @return True if active.
     */
    [[nodiscard]] bool isRunning() const { return m_isRunning; }

private:
    Logger m_logger;
    std::vector<std::string> m_history;
    bool m_isRunning{true};

    /**
     * @brief Displays shell command prompt: "MiniShell> "
     */
    void printPrompt() const;

    /**
     * @brief Determines if given command name is a shell built-in command.
     * @param cmdName Name of command.
     * @return True if built-in, false otherwise.
     */
    static bool isBuiltIn(const std::string& cmdName);

    /**
     * @brief Handles execution of built-in commands (help, clear, history, exit).
     * @param cmd Parsed command object.
     */
    void handleBuiltIn(const ParsedCommand& cmd);

    /**
     * @brief Handles execution of external OS system commands.
     * @param cmd Parsed command object.
     */
    void executeExternalCommand(const ParsedCommand& cmd);

    /**
     * @brief Prints help menu listing supported commands.
     */
    void printHelp() const;

    /**
     * @brief Displays session command history.
     */
    void printHistory() const;

    /**
     * @brief Clears terminal screen cross-platform.
     */
    void clearScreen() const;
};

#endif // SHELL_H
