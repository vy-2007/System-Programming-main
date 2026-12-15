# =====================================================================
# Makefile for Mini Command Shell (C++17 System Programming)
# =====================================================================
 
CXX      := g++ 
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -O2 -Iinclude
SRC_DIR  := src
INC_DIR  := include
OBJ_DIR  := obj
LOG_DIR  := logs

# Detect OS for executable extension and clean command
ifeq ($(OS),Windows_NT) 
    TARGET   := minishell.exe
    RM       := del /Q /F
    RMDIR    := rmdir /S /Q
    MKDIR    := if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
    MKLOG    := if not exist $(LOG_DIR) mkdir $(LOG_DIR)
else
    TARGET   := minishell
    RM       := rm -f
    RMDIR    := rm -rf
    MKDIR    := mkdir -p $(OBJ_DIR)
    MKLOG    := mkdir -p $(LOG_DIR)
endif

SRCS := $(SRC_DIR)/CommandParser.cpp \
        $(SRC_DIR)/Logger.cpp \
        $(SRC_DIR)/Shell.cpp \
        $(SRC_DIR)/main.cpp

OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))

.PHONY: all run run-batch test clean setup help

all: setup $(TARGET)

setup:
	@$(MKDIR)
	@$(MKLOG)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)
	@echo "[BUILD SUCCESS] Compiled $(TARGET) successfully."

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

run-batch: all
	./$(TARGET) commands.txt

test: run-batch

clean:
	@echo "Cleaning build artifacts..."
	-$(RM) $(OBJ_DIR)/*.o
	-$(RM) $(TARGET)
	-$(RM) batch_output.txt
	-$(RM) batch_history.txt
	-$(RM) batch_dir.txt
	@echo "Clean completed."

help:
	@echo "Available Makefile Targets:"
	@echo "  make            - Build the minishell executable"
	@echo "  make run        - Build and run in interactive REPL mode"
	@echo "  make run-batch  - Build and execute sample batch script (commands.txt)"
	@echo "  make test       - Alias for make run-batch"
	@echo "  make clean      - Remove built binaries, object files, and test outputs"
