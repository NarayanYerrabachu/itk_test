#
# Makefile for Simple ITK Program
#
# Prerequisites:
# - TC_ROOT environment variable must be set to Teamcenter installation directory
# - TC_DATA environment variable must be set
#

# Compiler settings
CC = gcc
CFLAGS = -g -Wall

# Teamcenter directories
TC_ROOT ?= /opt/siemens/tcroot
TC_INCLUDE = $(TC_ROOT)/include
TC_LIB = $(TC_ROOT)/lib

# Program name
PROGRAM = simple_itk

# Source files
SOURCES = simple_itk.c
OBJECTS = $(SOURCES:.c=.o)

# Include paths
INCLUDES = -I$(TC_INCLUDE)

# Library paths and libraries
LDFLAGS = -L$(TC_LIB)
LIBS = -ltc -ltccore -lpom -lsa -lae -lfclasses -litk -lmld

# Default target
all: $(PROGRAM)

# Build the program
$(PROGRAM): $(OBJECTS)
	@echo "Linking $(PROGRAM)..."
	$(CC) $(OBJECTS) -o $(PROGRAM) $(LDFLAGS) $(LIBS)
	@echo "Build complete: $(PROGRAM)"

# Compile source files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(OBJECTS) $(PROGRAM)
	@echo "Clean complete"

# Run the program (example)
run:
	@echo "Running $(PROGRAM)..."
	@echo "Usage: ./$(PROGRAM) <username> <password> <group>"
	@echo "Example: ./$(PROGRAM) infodba infodba dba"

# Help target
help:
	@echo "Simple ITK Program - Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all     - Build the program (default)"
	@echo "  clean   - Remove build artifacts"
	@echo "  run     - Show usage instructions"
	@echo "  help    - Show this help message"
	@echo ""
	@echo "Prerequisites:"
	@echo "  TC_ROOT - Teamcenter installation directory"
	@echo "  TC_DATA - Teamcenter data directory"
	@echo ""
	@echo "Example:"
	@echo "  export TC_ROOT=/opt/siemens/tcroot"
	@echo "  export TC_DATA=/opt/siemens/tcdata"
	@echo "  make"
	@echo "  ./$(PROGRAM) infodba infodba dba"

.PHONY: all clean run help
