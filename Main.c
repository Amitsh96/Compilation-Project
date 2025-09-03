#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ast.h"
#include "codegen.h"

extern FILE* yyin;
extern ASTNode* root;
extern int yyparse();
extern int yylex_destroy();
extern void print_parse_success();

int main(int argc, char** argv) {
    FILE* input_file = NULL;
    int verbose = 0;
    int ast_only = 0;
    char* input_filename = NULL;
    
    // Parse command line arguments
    if (argc < 2) {
        printf("Custom Procedural Language Compiler v1.0.0\n");
        printf("Usage: %s [options] <input_file>\n", argv[0]);
        printf("Options:\n");
        printf("  -v, --verbose    Enable verbose output\n");
        printf("  --ast-only       Show only AST (Part 1 mode)\n");
        printf("  -h, --help       Show this help message\n");
        return 1;
    }
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "--ast-only") == 0) {
            ast_only = 1;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Custom Procedural Language Compiler v1.0.0\n");
            printf("Usage: %s [options] <input_file>\n", argv[0]);
            printf("Options:\n");
            printf("  -v, --verbose    Enable verbose output with statistics\n");
            printf("  --ast-only       Show only AST (Part 1 mode)\n");
            printf("  -h, --help       Show this help message\n");
            return 0;
        } else {
            input_filename = argv[i];
        }
    }
    
    if (!input_filename) {
        fprintf(stderr, "Error: No input file specified\n");
        return 1;
    }
    
    input_file = fopen(input_filename, "r");
    if (!input_file) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", input_filename);
        return 1;
    }
    yyin = input_file;
    
    printf("Starting parser on file: %s\n", input_filename);
    fflush(stdout);
    
    // Performance monitoring
    clock_t start_time = clock();
    printf("About to call yyparse()...\n");
    fflush(stdout);
    int parse_result = yyparse();
    printf("yyparse() returned: %d\n", parse_result);
    fflush(stdout);
    clock_t end_time = clock();
    
    double parse_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    if (parse_result == 0) {
        print_parse_success();
        
        if (root) {
            printf("✅ AST generated successfully!\n");
            printf("Root node type: %d\n", root->type);
            
            // Try simple node count first
            printf("Counting nodes...\n");
            int node_count = count_ast_nodes(root);
            printf("AST has %d nodes\n", node_count);
            
            // Always print AST first
            printf("Attempting to print AST...\n");
            printf("\nAbstract Syntax Tree:\n");
            printf("=====================\n");
            print_ast(root, 0);
            printf("\n");
            
            // Always generate 3-Address Code
            {
                printf("🔄 Starting 3AC code generation...\n");
                fflush(stdout);
                clock_t codegen_start = clock();
                TAC_Program* tac_program = generate_code(root);
                clock_t codegen_end = clock();
                
                if (tac_program) {
                    double codegen_time = ((double)(codegen_end - codegen_start)) / CLOCKS_PER_SEC;
                    printf("✅ 3AC generation completed in %.3f seconds\n", codegen_time);
                    fflush(stdout);
                    
                    printf("\n3-Address Code:\n");
                    printf("===============\n");
                    fflush(stdout);
                    print_tac_program(tac_program);
                    fflush(stdout);
                    
                    printf("\n=== 3AC OUTPUT COMPLETED ===\n");
                    fflush(stdout);
                    
                    free_tac_program(tac_program);
                } else {
                    printf("❌ 3AC generation failed!\n");
                    fflush(stdout);
                }
            }
        } else {
            printf("⚠️ Warning: No AST generated.\n");
        }
    } else {
        fprintf(stderr, "❌ COMPILATION FAILED:\n");
        fprintf(stderr, "   Parser encountered syntax errors\n");
        fprintf(stderr, "   Fix the errors above and try again\n\n");
        if (input_file) {
            fclose(input_file);
        }
        return 1;
    }
    
    if (root) {
        free_ast(root);
    }
    
    if (input_file) {
        fclose(input_file);
    }
    
    yylex_destroy();
    
    return 0;
}