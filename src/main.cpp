/**
 * @file main.cpp
 * @brief Entry point for the Mini Command Shell application.
 * @details Supports interactive REPL mode and batch execution mode via CLI argument.
 */

#include "Shell.h"
#include <iostream>
#include <string>

void printUsage(const char* progName) {
    std::cout << "Usage:\n"
              << "  Interactive Mode: " << progName << "\n"
              << "  Batch Script Mode: " << progName << " <batch_file.txt>\n"
              << "  Help:              " << progName << " --help\n";
}

int main(int argc, char* argv[]) {
    try {
        Shell shell("logs/command_history.txt");

        if (argc == 1) {
            // Interactive REPL Mode
            shell.runInteractive();
        } else if (argc == 2) {
            std::string arg = argv[1];
            if (arg == "--help" || arg == "-h") {
                printUsage(argv[0]);
                return 0;
            }
            // Batch Execution Mode
            bool success = shell.executeBatchFile(arg);
            return success ? 0 : 1;
        } else if (argc == 3 && std::string(argv[1]) == "--batch") {
            // Batch Execution Mode with explicit --batch flag
            bool success = shell.executeBatchFile(argv[2]);
            return success ? 0 : 1;
        } else {
            std::cerr << "Error: Invalid CLI arguments.\n";
            printUsage(argv[0]);
            return 1;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Fatal Exception: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
