# Mini Command Shell (System Programming in C++17)

![C++17](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![Build](https://img.shields.io/badge/Build-Passing-brightgreen.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

A lightweight, high-performance, object-oriented command-line shell written in modern **C++17**. Developed for a System Programming internship assignment, this project demonstrates core operating system concepts including process execution, input/output redirection, interactive command parsing, persistent session logging, and structured error handling.

---

## 📌 Table of Contents

- [Overview](#-overview)
- [Key Features](#-key-features)
- [Project Architecture](#-project-architecture)
- [Folder Structure](#-folder-structure)
- [Compilation & Build](#-compilation--build)
- [Usage Instructions](#-usage-instructions)
- [Supported Commands](#-supported-commands)
- [Logging & Error Handling](#-logging--error-handling)
- [Complexity Analysis](#-complexity-analysis)
- [Design Decisions](#-design-decisions)
- [Future Enhancements](#-future-enhancements)
- [License](#-license)

---

## 🔍 Overview

The **Mini Command Shell** acts as a lightweight command-line interpreter (similar to `cmd` or `bash`). It parses user input, tokenizes arguments, handles built-in commands natively, spawns sub-processes for system binaries, supports file output redirection (`>`), processes non-interactive batch script files, and logs session history with ISO-8601 timestamps.

### System Programming Concepts Covered:
- **Process Creation & Execution**: Delegating command execution to the underlying OS environment.
- **I/O Streams & Redirection**: Redirecting `std::cout` and process standard streams to files via `>`.
- **String Tokenization & Lexing**: Parsing whitespace-separated tokens while respecting quoted substrings.
- **Persistent File Logging**: Using C++17 `<chrono>` and `<filesystem>` to log every action with status codes.
- **Batch Script Processing**: Sequential command execution from text files.

---

## ⭐ Key Features

1. **Interactive Prompt (`MiniShell>`)**: Dynamic REPL shell loop with prompt styling.
2. **Built-in Commands**: Native implementations of `help`, `clear` / `cls`, `history`, and `exit`.
3. **External Command Execution**: Seamless execution of standard OS commands (`dir`, `ls`, `pwd`, `date`, `echo`, `whoami`).
4. **Output Redirection (`>`)**: Redirects command output directly to disk files (e.g. `dir > files.txt`).
5. **Batch Processing Mode**: Execute non-interactive script files sequentially (e.g. `minishell commands.txt`).
6. **Persistent Logging**: Appends command history, status (`Success`/`Failed`), and timestamps to `logs/command_history.txt`.
7. **Robust Syntax & Error Handling**: Graceful error handling for missing target files, invalid syntax, empty lines, and non-existent commands.

---

## 🏗️ Project Architecture

```
                                +-------------------+
                                |    User Input /   |
                                |  Batch File Line  |
                                +---------+---------+
                                          |
                                          v
                                +-------------------+
                                |   CommandParser   |
                                | Tokenize & Syntax |
                                +---------+---------+
                                          |
                        +-----------------+-----------------+
                        |                                   |
              [Valid Built-In]                     [External Command]
                        v                                   v
             +--------------------+              +--------------------+
             |   Shell::handle    |              | Shell::executeExt  |
             |     BuiltIn()      |              |   (std::system)    |
             +----------+---------+              +----------+---------+
                        |                                   |
                        +-----------------+-----------------+
                                          |
                                          v
                                +-------------------+
                                |    Logger Module  |
                                | logs/command_     |
                                |    history.txt    |
                                +-------------------+
```

---

## 📁 Folder Structure

```
Task-3-System-Programming/
│
├── include/
│   ├── CommandParser.h      # Parser declaration, tokenization & redirection rules
│   ├── Logger.h             # Logger class header with filesystem/chrono support
│   └── Shell.h              # REPL controller & built-in execution definitions
│
├── src/
│   ├── CommandParser.cpp    # String trimming, quotes-aware tokenizing & validation
│   ├── Logger.cpp           # Persistent file writer & ISO timestamp generator
│   ├── Shell.cpp            # Command dispatch, built-in logic & external process call
│   └── main.cpp             # CLI entry point (Interactive & Batch modes)
│
├── logs/
│   └── command_history.txt  # Auto-generated runtime execution log
│
├── screenshots/
│   └── README.md            # Terminal walkthroughs and screenshots catalog
│
├── commands.txt             # Sample batch input script for testing
├── Makefile                 # C++17 g++ build script (make, run, clean, test)
├── README.md                # Comprehensive documentation
└── LICENSE                  # MIT License
```

---

## ⚙️ Compilation & Build

### Prerequisites
- **Compiler**: `g++` (GCC 7.0+ supporting C++17) or `clang++`
- **Build System**: GNU `make`

### Using Makefile

```bash
# Compile project
make

# Build and run in Interactive Mode
make run

# Build and execute sample batch script
make run-batch

# Clean binaries and object files
make clean
```

### Manual Compilation Command

If `make` is not available, compile directly using `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/CommandParser.cpp src/Logger.cpp src/Shell.cpp src/main.cpp -o minishell
```

---

## 🚀 Usage Instructions

### 1. Interactive Mode
Run the shell executable without parameters to launch the REPL prompt:

```bash
./minishell
```

**Sample Session:**
```text
=========================================
           Welcome to Mini Shell          
  Type 'help' for commands or 'exit' to quit
=========================================

MiniShell> echo Welcome to System Programming
Welcome to System Programming

MiniShell> whoami
desktop-user\madhu

MiniShell> dir > directory_list.txt
Command executed successfully. Output saved to directory_list.txt

MiniShell> history

--- Command History (3 entries) ---
  1. echo Welcome to System Programming
  2. whoami
  3. dir > directory_list.txt
-------------------------------------------

MiniShell> exit
Exiting Mini Shell. Goodbye!
```

---

### 2. Batch File Mode
Execute sequential commands stored in a `.txt` batch script file:

```bash
./minishell commands.txt
```

---

## 📋 Supported Commands

| Command | Category | Description | Syntax Example |
| :--- | :--- | :--- | :--- |
| `help` | Built-in | Displays supported commands menu | `help` |
| `clear` / `cls` | Built-in | Clears terminal screen | `clear` |
| `history` | Built-in | Lists executed commands in current session | `history` |
| `exit` | Built-in | Gracefully terminates shell | `exit` |
| `echo <msg>` | System | Prints message to console | `echo Hello World` |
| `dir` / `ls` | System | Lists directory contents | `dir` |
| `pwd` | System | Displays current working directory | `pwd` |
| `date` | System | Shows system date and time | `date` |
| `whoami` | System | Shows logged-in user name | `whoami` |
| `cmd > file` | Redirection| Redirects output to a file | `dir > files.txt` |

---

## 📝 Logging & Error Handling

### Log File Format (`logs/command_history.txt`)
All commands (built-in, external, and batch mode) are logged automatically:

```text
========================================
Date & Time: 2026-07-26 18:25:01
Command:     echo Hello Systems Programming!
Status:      Success
========================================

========================================
Date & Time: 2026-07-26 18:25:05
Command:     invalid_command_name
Status:      Failed
Details:     Exit code: 1
========================================
```

### Error Handling Coverage
- **Command Not Found**: Reports non-zero exit codes gracefully without crashing.
- **Missing Redirection File**: Traps syntax errors like `dir >`.
- **Missing Command Before Redirection**: Traps syntax errors like `> file.txt`.
- **Multiple Redirection Operators**: Detects illegal syntax like `dir > file1 > file2`.
- **Empty Input**: Suppresses execution cleanly on blank returns.

---

## 📊 Complexity Analysis

| Operation | Time Complexity | Space Complexity | Rationale |
| :--- | :--- | :--- | :--- |
| **Command Parsing** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | Single pass scan over input string length $N$ |
| **History Addition** | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | Vector push back of length $N$ string |
| **Logging to Disk** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | Sequential stream write to file handle |
| **Batch Execution** | $\mathcal{O}(K \cdot N)$ | $\mathcal{O}(N)$ | Processing $K$ batch lines of length $N$ |

---

## 💡 Design Decisions

1. **Object-Oriented Separation**: Clear responsibility separation across `CommandParser` (lexing/parsing), `Logger` (disk persistence), and `Shell` (REPL execution).
2. **Standard C++ Streams for Redirection**: Built-in commands support redirection by dynamically swapping `std::cout.rdbuf()` during output generation.
3. **C++17 Filesystem Integration**: Uses `std::filesystem::create_directories` to ensure `logs/` directory creation regardless of working directory context.
4. **No External Dependencies**: Built entirely using C++17 standard library components for maximum portability.

---

## 🔮 Future Enhancements

- Support background job execution (`command &`).
- Implement pipe chaining (`command1 | command2`).
- Add environment variable expansion (`$HOME`, `$PATH`).
- Implement command auto-completion using `readline`.

---

## 📄 License

This project is licensed under the [MIT License](LICENSE).
