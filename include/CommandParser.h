/**
 * @file CommandParser.h
 * @brief Declaration of CommandParser class and ParsedCommand structure.
 * @details Responsible for tokenizing raw shell input lines, detecting output redirection,
 *          and validating command syntax.
 */

#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include <vector>

/**
 * @struct ParsedCommand
 * @brief Represents the structured result of parsing a shell command line.
 */
struct ParsedCommand {
    std::string rawCommand;             ///< Original raw command string entered by user
    std::string commandName;            ///< The primary executable or built-in command name
    std::vector<std::string> args;     ///< List of arguments passed to the command
    std::string outputFile;            ///< File path for output redirection (if present)
    bool hasRedirection{false};         ///< True if output redirection operator '>' was found
    bool isValid{true};                ///< True if syntax validation passed
    std::string errorMessage;          ///< Detailed error message if syntax validation failed
};

/**
 * @class CommandParser
 * @brief Utility class providing static methods to parse raw command input.
 */
class CommandParser {
public:
    /**
     * @brief Parses a raw command string line into a ParsedCommand structure.
     * @param inputLine The raw input string read from stdin or a batch file.
     * @return ParsedCommand structure containing parsed tokens and validation state.
     */
    static ParsedCommand parse(const std::string& inputLine);

    /**
     * @brief Trims leading and trailing whitespace from a string.
     * @param str Input string to trim.
     * @return Trimmed string.
     */
    static std::string trim(const std::string& str);

    /**
     * @brief Splits a string by whitespace, respecting quoted substrings.
     * @param str The string to tokenize.
     * @return Vector of tokens.
     */
    static std::vector<std::string> tokenize(const std::string& str);
};

#endif // COMMAND_PARSER_H
