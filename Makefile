# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -Iextern/tigr -g
LDFLAGS = -lm

# Detect OS for platform-specific flags
ifeq ($(OS),Windows_NT)
    LDFLAGS += -lopengl32 -lgdi32
    RM_CMD = del /q
else
    OS := $(shell uname -s)
    ifeq ($(OS),Darwin)
        LDFLAGS += -framework OpenGL -framework Cocoa
        RM_CMD = rm -f
    else ifeq ($(OS),Linux)
        LDFLAGS += -lGLU -lGL -lX11
        RM_CMD = rm -f
    else
        # unknown systems
        RM_CMD = rm -f
        $(warning Unknown operating system ($(OS)). No link flags and using "rm -f" for cleanup.)
    endif
endif

# Directories
SRC_DIR = src
BIN_DIR = bin
TIGR_DIR = extern/tigr

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/Chip8.c $(TIGR_DIR)/tigr.c
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = $(BIN_DIR)/chip8

# Default target
all: $(TARGET)

# Create bin directory if it doesn't exist
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compile source files to object files (with explicit pattern for nested dirs)
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TIGR_DIR)/%.o: $(TIGR_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	$(RM_CMD) $(OBJS) $(TARGET)
	$(RM_CMD) $(SRC_DIR)/a.out

# Run the emulator with the IBM logo ROM
run: $(TARGET)
	./$(TARGET) roms/2-ibm-logo.ch8

# Phony targets
.PHONY: all clean run