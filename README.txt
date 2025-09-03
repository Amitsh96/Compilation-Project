Build Commands

  # Navigate to project directory
  cd "C:\Users\User\Desktop\Compilation Project"

  # Generate lexical analyzer from scanner.l
  flex scanner.l

  # Generate parser from parser.y
  bison -d parser.y

  # Compile all source files into executable
  gcc -o compiler lex.yy.c parser.tab.c Main.c ast.c codegen.c -lfl

  Alternative Build (using build script)

  # If build.sh works in your environment
  bash build.sh

  Test Run Commands

  # Test individual files (shows both AST and 3AC)
  ./compiler test_programs/my_test.txt
  ...


# Run make:
  make

# Manually add the missing codegen parts:
  gcc -Wall -Wextra -g -std=c99 -O2 -c codegen.c
  gcc -Wall -Wextra -g -std=c99 -O2 -o compiler lex.yy.o parser.tab.o ast.o main.o codegen.o -lfl

Test Run Commands:
./compiler test_def/part1.txt
./compiler test_def/part3.txt