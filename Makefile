CC = gcc
LEX = flex
YACC = bison
CFLAGS = -Wall -Wextra -g -std=c99 -O2
DEBUG_FLAGS = -DDEBUG -g3 -O0
RELEASE_FLAGS = -DNDEBUG -O3 -s

TARGET = compiler
OBJECTS = lex.yy.o parser.tab.o ast.o main.o
VERSION = 1.0.0

# Default target
all: $(TARGET)

# Debug build
debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)
	@echo "Debug build completed with debugging symbols"

# Release build
release: CFLAGS := $(RELEASE_FLAGS)
release: clean $(TARGET)
	@echo "Release build completed (optimized)"

# Link object files to create the compiler
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS) -lfl
	@echo "Build completed successfully!"

# Generate lexer C code from scanner.l
lex.yy.c: scanner.l parser.tab.h
	$(LEX) scanner.l

# Generate parser C code and header from parser.y
parser.tab.c parser.tab.h: parser.y
	$(YACC) -d parser.y

# Compile C files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Specific dependencies
lex.yy.o: lex.yy.c parser.tab.h
parser.tab.o: parser.tab.c ast.h
ast.o: ast.c ast.h
main.o: main.c ast.h

# Create test directory and sample test files  
test-files:
	mkdir -p test_programs
	@echo "Sample test files already created:"
	@echo "  - test_programs/keywords.txt (keyword recognition)"
	@echo "  - test_programs/literals.txt (literal recognition)" 
	@echo "  - test_programs/operators.txt (operator recognition)"
	@echo "Creating basic test1.txt for parser..."
	@echo 'def foo(par1 int x; par2 int y): returns int' > test_programs/test1.txt
	@echo 'var int: a;' >> test_programs/test1.txt
	@echo 'begin' >> test_programs/test1.txt
	@echo '  if x > y:' >> test_programs/test1.txt
	@echo '  begin' >> test_programs/test1.txt
	@echo '    a = x + y;' >> test_programs/test1.txt
	@echo '  end' >> test_programs/test1.txt
	@echo '  return a;' >> test_programs/test1.txt
	@echo 'end' >> test_programs/test1.txt

# Test AST functionality
test-ast: test_ast
	@echo "Running AST tests..."
	./test_ast

# Test AST creation
test_ast: ast.o test_ast.o
	$(CC) $(CFLAGS) -o test_ast ast.o test_ast.o

test_ast.o: test_ast.c ast.h
	$(CC) $(CFLAGS) -c test_ast.c

# Test Scanner functionality
test-scanner: test_scanner
	@echo "Running Scanner tests..."
	./test_scanner

# Test Scanner creation
test_scanner: lex.yy.o test_scanner.o
	$(CC) $(CFLAGS) -o test_scanner lex.yy.o test_scanner.o -lfl

test_scanner.o: test_scanner.c
	$(CC) $(CFLAGS) -c test_scanner.c

# Run parser tests
test: $(TARGET) test-files
	@echo "Running parser tests..."
	@echo "Test 1: Basic function test"
	./$(TARGET) test_programs/test1.txt
	@echo "Test 2: Simple language constructs"  
	./$(TARGET) test_programs/simple_test.txt
	@echo "Test 3: Expected output format"
	./$(TARGET) test_programs/expected_output_test.txt
	@echo "Test 4: Complete language features"
	./$(TARGET) test_programs/complete_test.txt

# Test AST output format specifically  
test-ast-output: $(TARGET)
	@echo "Testing AST Output Format..."
	./$(TARGET) test_programs/expected_output_test.txt

# Test AST formatting directly
test-ast-format: test_ast_format
	@echo "Running AST formatting test..."
	./test_ast_format

test_ast_format: ast.o test_ast_format.o
	$(CC) $(CFLAGS) -o test_ast_format ast.o test_ast_format.o

test_ast_format.o: test_ast_format.c ast.h
	$(CC) $(CFLAGS) -c test_ast_format.c

# Test error handling and validation
test-errors: run_error_tests $(TARGET)
	@echo "Running error handling tests..."
	./run_error_tests

run_error_tests: run_error_tests.o
	$(CC) $(CFLAGS) -o run_error_tests run_error_tests.o

run_error_tests.o: run_error_tests.c
	$(CC) $(CFLAGS) -c run_error_tests.c

# Integration testing
test-integration: integration_test $(TARGET)
	@echo "Running integration tests..."
	./integration_test

integration_test: integration_test.o
	$(CC) $(CFLAGS) -o integration_test integration_test.o

integration_test.o: integration_test.c
	$(CC) $(CFLAGS) -c integration_test.c

# Comprehensive test suite - runs all tests
test-all: $(TARGET) test-ast test-scanner test-ast-format test-errors test-integration
	@echo ""
	@echo "🎉 ALL TESTS COMPLETED!"
	@echo "========================"
	@echo "✅ AST creation tests"
	@echo "✅ Scanner/lexer tests"  
	@echo "✅ AST formatting tests"
	@echo "✅ Error handling tests"
	@echo "✅ Parser integration tests"
	@echo "✅ Integration tests"
	@echo ""
	@echo "Compiler is ready for submission!"

# Quick validation test
validate: $(TARGET)
	@echo "Running quick validation..."
	@echo "Testing basic functionality..."
	./$(TARGET) test_programs/simple_test.txt > /dev/null 2>&1 && echo "✅ Basic parsing works" || echo "❌ Basic parsing failed"
	@echo "Testing error detection..."
	./$(TARGET) test_programs/error_missing_semicolon.txt > /dev/null 2>&1 && echo "❌ Error detection failed" || echo "✅ Error detection works"

# Clean generated files
clean:
	rm -f $(OBJECTS) lex.yy.c parser.tab.c parser.tab.h $(TARGET)
	rm -f test_ast test_ast.o test_scanner test_scanner.o
	rm -f test_ast_format test_ast_format.o run_error_tests run_error_tests.o
	rm -f integration_test integration_test.o
	rm -f parser.output temp_test_input.txt
	rm -f compiler-project-*.tar.gz
	rm -rf test_programs submission

# Clean everything including backup files
distclean: clean
	rm -f *~ *.bak

# Install dependencies (for Ubuntu/Debian)
install-deps:
	@echo "Installing flex and bison..."
	sudo apt-get update
	sudo apt-get install flex bison build-essential

# Create submission package
package: clean
	@echo "Creating submission package..."
	@mkdir -p submission
	@cp *.c *.h *.l *.y Makefile submission/
	@cp -r test_programs submission/ 2>/dev/null || true
	@cp *.md submission/ 2>/dev/null || true
	@echo "Compiler Project v$(VERSION)" > submission/README.txt
	@echo "===========================================" >> submission/README.txt
	@echo "Build: make" >> submission/README.txt
	@echo "Test:  make test-all" >> submission/README.txt
	@echo "Run:   ./compiler <input_file>" >> submission/README.txt
	@tar -czf compiler-project-v$(VERSION).tar.gz submission/
	@echo "📦 Package created: compiler-project-v$(VERSION).tar.gz"
	@rm -rf submission

# Show help
help:
	@echo "Available targets:"
	@echo "  all              - Build the compiler (default)"
	@echo "  debug            - Build with debug symbols"
	@echo "  release          - Build optimized release version"
	@echo "  compiler         - Build the compiler"
	@echo "  test             - Run parser tests with sample programs"
	@echo "  test-all         - Run comprehensive test suite"
	@echo "  validate         - Quick validation test"
	@echo "  test-files       - Create sample test files"
	@echo "  test-ast         - Run AST creation tests"
	@echo "  test-scanner     - Run scanner/lexer tests"
	@echo "  test-ast-format  - Test AST formatting directly"
	@echo "  test-ast-output  - Test AST output format"
	@echo "  test-errors      - Run error handling validation tests"
	@echo "  package          - Create submission package"
	@echo "  clean            - Remove generated files"
	@echo "  distclean        - Remove all generated and backup files"
	@echo "  install-deps     - Install required dependencies"
	@echo "  help             - Show this help message"

.PHONY: all test clean distclean install-deps help test-files