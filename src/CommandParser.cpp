/**
 * @file CommandParser.cpp
 * @brief Implementation of CommandParser methods.
 */

#include "CommandParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>

std::string CommandParser::trim(const std::string& str) {
    auto start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    auto end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::vector<std::string> CommandParser::tokenize(const std::string& str) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;
    char quoteChar = '\0';

    for (size_t i = 0; i < str.length(); ++i) {
        char ch = str[i];

        if ((ch == '"' || ch == '\'') && (!inQuotes || quoteChar == ch)) {
            inQuotes = !inQuotes;
            quoteChar = inQuotes ? ch : '\0';
        } else if (std::isspace(static_cast<unsigned char>(ch)) && !inQuotes) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += ch;
        }
    }

    if (!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}

ParsedCommand CommandParser::parse(const std::string& inputLine) {
    ParsedCommand result;
    result.rawCommand = inputLine;

    std::string trimmedLine = trim(inputLine);
    if (trimmedLine.empty()) {
        result.isValid = false;
        result.errorMessage = "Empty input.";
        return result;
    }

    // Check for output redirection operator '>'
    size_t redirectPos = trimmedLine.find('>');
    std::string commandPart = trimmedLine;
    std::string redirectPart = "";

    if (redirectPos != std::string::npos) {
        // Ensure no multiple '>' operators for simple output redirection
        if (trimmedLine.find('>', redirectPos + 1) != std::string::npos) {
            result.isValid = false;
            result.errorMessage = "Invalid syntax: Multiple redirection operators detected.";
            return result;
        }

        result.hasRedirection = true;
        commandPart = trim(trimmedLine.substr(0, redirectPos));
        redirectPart = trim(trimmedLine.substr(redirectPos + 1));

        if (commandPart.empty()) {
            result.isValid = false;
            result.errorMessage = "Invalid syntax: Missing command before redirection operator '>'.";
            return result;
        }

        if (redirectPart.empty()) {
            result.isValid = false;
            result.errorMessage = "Invalid syntax: Missing output filename after redirection operator '>'.";
            return result;
        }

        // Validate that redirection target is a single valid filename (no extra spaces/args)
        std::vector<std::string> redirectTokens = tokenize(redirectPart);
        if (redirectTokens.size() > 1) {
            result.isValid = false;
            result.errorMessage = "Invalid syntax: Multiple output targets specified for redirection.";
            return result;
        }
        result.outputFile = redirectTokens[0];
    }

    // Tokenize command section
    std::vector<std::string> tokens = tokenize(commandPart);
    if (tokens.empty()) {
        result.isValid = false;
        result.errorMessage = "Invalid syntax: Empty command.";
        return result;
    }

    result.commandName = tokens[0];
    for (size_t i = 1; i < tokens.size(); ++i) {
        result.args.push_back(tokens[i]);
    }

    result.isValid = true;
    return result;
}
