# Makefile for SIC/XE Assembler
# Cross-platform build system

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
TARGET = assembler
SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin

# Source files
SOURCES = $(SRCDIR)/main.cpp \
          $(SRCDIR)/assembler.cpp \
          $(SRCDIR)/pass1.cpp \
          $(SRCDIR)/pass2.cpp \
          $(SRCDIR)/symbol_table.cpp \
          $(SRCDIR)/literal_table.cpp \
          $(SRCDIR)/optab.cpp \
          $(SRCDIR)/expression.cpp \
          $(SRCDIR)/utils.cpp

# Object files
OBJECTS = $(OBJDIR)/main.o \
          $(OBJDIR)/assembler.o \
          $(OBJDIR)/pass1.o \
          $(OBJDIR)/pass2.o \
          $(OBJDIR)/symbol_table.o \
          $(OBJDIR)/literal_table.o \
          $(OBJDIR)/optab.o \
          $(OBJDIR)/expression.o \
          $(OBJDIR)/utils.o

# Default target
all: directories $(BINDIR)/$(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)

# Link object files to create executable
$(BINDIR)/$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build successful! Executable: $(BINDIR)/$(TARGET)"

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(OBJDIR) $(BINDIR)
	@echo "Clean complete"

# Run with default test file
run: all
	./$(BINDIR)/$(TARGET) input/program.asm

# Run with test file
test: all
	./$(BINDIR)/$(TARGET) input/test.asm

# Run comprehensive test
comprehensive: all
	./$(BINDIR)/$(TARGET) input/comprehensive.asm

# Help
help:
	@echo "SIC/XE Assembler - Makefile Commands"
	@echo "===================================="
	@echo "  make         - Build the assembler"
	@echo "  make clean   - Remove build files"
	@echo "  make run     - Build and run with program.asm"
	@echo "  make test    - Build and run with test.asm"
	@echo "  make comprehensive - Build and run with comprehensive.asm"
	@echo "  make help    - Show this help"

.PHONY: all clean run test comprehensive help directories
