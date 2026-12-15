/**
 * @file Logger.h
 * @brief Declaration of Logger class for persistent file logging.
 * @details Records executed commands, status (Success/Failed), and ISO-8601 formatted timestamps
 *          into a designated history log file (logs/command_history.txt).
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <filesystem>

/**
 * @class Logger
 * @brief Manages session command history logging to disk.
 */
class Logger {
public:
    /**
     * @brief Constructs a Logger with target log filepath.
     * @param logFilePath Path to destination log file (default: logs/command_history.txt).
     */
    explicit Logger(const std::string& logFilePath = "logs/command_history.txt");

    /**
     * @brief Destructor closing log file stream gracefully.
     */
    ~Logger();

    /**
     * @brief Logs a command entry to the log file.
     * @param command Command string executed.
     * @param success Execution status true for Success, false for Failed.
     * @param details Optional detailed message or output note.
     */
    void logCommand(const std::string& command, bool success, const std::string& details = "");

    /**
     * @brief Helper utility returning current timestamp formatted as YYYY-MM-DD HH:MM:SS.
     * @return Formatted timestamp string.
     */
    static std::string getCurrentTimestamp();

    /**
     * @brief Gets current log file path.
     * @return Log file path.
     */
    [[nodiscard]] std::string getLogFilePath() const;

private:
    std::string m_logFilePath;
    std::ofstream m_logStream;

    /**
     * @brief Ensures parent directory for log file exists.
     */
    void ensureDirectoryExists();
};

#endif // LOGGER_H
