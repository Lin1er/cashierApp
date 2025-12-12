# Compiler
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I./src

# Directories
SRC_DIR = src
MODEL_DIR = $(SRC_DIR)/models
CONTROLLER_DIR = $(SRC_DIR)/controllers
UTIL_DIR = $(SRC_DIR)/utils
BUILD_DIR = build
BIN_DIR = bin

# Target executable (cross-platform)
ifeq ($(OS),Windows_NT)
    TARGET = $(BIN_DIR)/cashierApp.exe
    RM = del /Q /F
    RMDIR = rmdir /S /Q
    MKDIR = mkdir
    PATHSEP = \\
else
    TARGET = $(BIN_DIR)/cashierApp
    RM = rm -f
    RMDIR = rm -rf
    MKDIR = mkdir -p
    PATHSEP = /
endif

# Source files
SOURCES = $(SRC_DIR)/main.cpp \
          $(MODEL_DIR)/Product.cpp \
          $(MODEL_DIR)/TransactionItem.cpp \
          $(MODEL_DIR)/Transaction.cpp \
          $(CONTROLLER_DIR)/InventoryController.cpp \
          $(CONTROLLER_DIR)/TransactionController.cpp \
          $(CONTROLLER_DIR)/CashierApp.cpp \
          $(UTIL_DIR)/FileManager.cpp \
          $(UTIL_DIR)/InputValidator.cpp

# Object files
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)/$(SRC_DIR)
	@mkdir -p $(BUILD_DIR)/$(MODEL_DIR)
	@mkdir -p $(BUILD_DIR)/$(CONTROLLER_DIR)
	@mkdir -p $(BUILD_DIR)/$(UTIL_DIR)
	@mkdir -p $(BIN_DIR)
	@mkdir -p database

# Link object files to create executable
$(TARGET): $(OBJECTS)
	@echo "Linking..."
	$(CXX) $(OBJECTS) -o $(TARGET)
	@echo "Build successful! Executable: $(TARGET)"

# Compile source files to object files
$(BUILD_DIR)/%.o: %.cpp
	@echo "Compiling $<..."
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the application
run: all
	@echo "Running Cashier App..."
	@./$(TARGET)

# Clean build files
clean:
	@echo "Cleaning build files..."
ifeq ($(OS),Windows_NT)
	@if exist $(BUILD_DIR) $(RMDIR) $(BUILD_DIR)
	@if exist $(BIN_DIR) $(RMDIR) $(BIN_DIR)
else
	$(RMDIR) $(BUILD_DIR) $(BIN_DIR)
endif
	@echo "Clean complete!"

# Clean everything including database
cleanall: clean
	@echo "Cleaning database..."
	rm -rf database
	@echo "All cleaned!"

# Install dependencies (for PlantUML diagram generation)
install-plantuml:
	@echo "Installing PlantUML dependencies..."
	@if command -v pacman > /dev/null; then \
		sudo pacman -S --needed --noconfirm plantuml graphviz; \
	elif command -v apt-get > /dev/null; then \
		sudo apt-get update && sudo apt-get install -y plantuml graphviz; \
	elif command -v yum > /dev/null; then \
		sudo yum install -y plantuml graphviz; \
	elif command -v brew > /dev/null; then \
		brew install plantuml graphviz; \
	else \
		echo "Package manager not found. Please install PlantUML and Graphviz manually."; \
		echo "For Arch Linux: sudo pacman -S plantuml graphviz"; \
	fi

# Generate UML diagrams from PlantUML files
uml:
	@echo "Generating UML diagrams..."
	@mkdir -p UMLDiagram/output
	@if command -v plantuml > /dev/null; then \
		plantuml UMLDiagram/*.puml -o output; \
		echo "UML diagrams generated in UMLDiagram/output/"; \
	else \
		echo "PlantUML not installed. Run 'make install-plantuml' first."; \
	fi

# Help target
help:
	@echo "Cashier App - Makefile Commands:"
	@echo "  make              - Build the application"
	@echo "  make run          - Build and run the application"
	@echo "  make clean        - Remove build files"
	@echo "  make cleanall     - Remove build files and database"
	@echo "  make uml          - Generate UML diagrams from .puml files"
	@echo "  make install-plantuml - Install PlantUML for diagram generation"
	@echo "  make help         - Show this help message"

.PHONY: all directories run clean cleanall install-plantuml uml help
