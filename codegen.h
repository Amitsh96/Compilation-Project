#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 3-Address Code Instruction Types */
typedef enum {
    OP_ASSIGN,          // t0 = value
    OP_ADD,             // t0 = t1 + t2
    OP_SUB,             // t0 = t1 - t2
    OP_MUL,             // t0 = t1 * t2
    OP_DIV,             // t0 = t1 / t2
    OP_MOD,             // t0 = t1 % t2
    OP_EQ,              // t0 = t1 == t2
    OP_NE,              // t0 = t1 != t2
    OP_LT,              // t0 = t1 < t2
    OP_LE,              // t0 = t1 <= t2
    OP_GT,              // t0 = t1 > t2
    OP_GE,              // t0 = t1 >= t2
    OP_AND,             // t0 = t1 && t2 (with short-circuit)
    OP_OR,              // t0 = t1 || t2 (with short-circuit)
    OP_NOT,             // t0 = !t1
    OP_UMINUS,          // t0 = -t1
    OP_GOTO,            // goto L1
    OP_IF_FALSE,        // if t0 == FALSE goto L1
    OP_IF_TRUE,         // if t0 == TRUE goto L1
    OP_LABEL,           // L1:
    OP_FUNC_START,      // foo:
    OP_BEGIN_FUNC,      // BeginFunc frameSize
    OP_END_FUNC,        // EndFunc
    OP_RETURN,          // Return t0
    OP_RETURN_VOID,     // Return
    OP_PUSH_PARAM,      // PushParam t0
    OP_POP_PARAMS,      // PopParams n
    OP_LCALL,           // LCall foo
    OP_ARRAY_ACCESS,    // t0 = arr[index]
    OP_ARRAY_ASSIGN,    // arr[index] = value
    OP_ADDRESS,         // t0 = &var
    OP_DEREF,           // t0 = *ptr
    OP_STRING_LENGTH    // t0 = |str|
} OpType;

/* 3AC Instruction structure */
typedef struct TAC_Instruction {
    OpType op;
    char* dest;         // Destination (left side)
    char* src1;         // First source operand
    char* src2;         // Second source operand (for binary ops)
    char* label;        // Label name (for jumps/labels)
    int value;          // Integer value (for constants)
    double real_value;  // Real value (for constants)
    char char_value;    // Character value (for constants)
    struct TAC_Instruction* next;
} TAC_Instruction;

/* 3AC Program structure */
typedef struct TAC_Program {
    TAC_Instruction* head;
    TAC_Instruction* tail;
    int temp_counter;       // Counter for temporary variables (t0, t1, t2, ...)
    int label_counter;      // Counter for labels (L1, L2, L3, ...)
} TAC_Program;

/* Code generation context */
typedef struct CodeGenContext {
    TAC_Program* program;
    char* current_function;
    int in_function;
    char* loop_break_label;    // For break statements
    char* loop_continue_label; // For continue statements
} CodeGenContext;

/* Function prototypes */

/* Program and instruction management */
TAC_Program* create_tac_program();
void free_tac_program(TAC_Program* prog);
TAC_Instruction* create_tac_instruction(OpType op);
void append_tac_instruction(TAC_Program* prog, TAC_Instruction* instr);
void print_tac_program(TAC_Program* prog);

/* Temporary variable and label generation */
char* generate_temp_var(TAC_Program* prog);
char* generate_label(TAC_Program* prog);
char* generate_function_label(const char* func_name);

/* Code generation context */
CodeGenContext* create_codegen_context();
void free_codegen_context(CodeGenContext* ctx);

/* Main code generation functions */
TAC_Program* generate_code(ASTNode* ast);
void generate_code_for_node(ASTNode* node, CodeGenContext* ctx, char** result);

/* Expression code generation */
void generate_expression_code(ASTNode* expr, CodeGenContext* ctx, char** result);
void generate_binary_op_code(ASTNode* node, CodeGenContext* ctx, char** result);
void generate_unary_op_code(ASTNode* node, CodeGenContext* ctx, char** result);
void generate_assignment_code(ASTNode* node, CodeGenContext* ctx);
void generate_call_code(ASTNode* node, CodeGenContext* ctx, char** result);

/* Control flow code generation */
void generate_if_code(ASTNode* node, CodeGenContext* ctx);
void generate_while_code(ASTNode* node, CodeGenContext* ctx);
void generate_for_code(ASTNode* node, CodeGenContext* ctx);

/* Function code generation */
void generate_function_code(ASTNode* node, CodeGenContext* ctx);
void generate_return_code(ASTNode* node, CodeGenContext* ctx);

/* Short-circuit evaluation */
void generate_and_code(ASTNode* left, ASTNode* right, CodeGenContext* ctx, char** result);
void generate_or_code(ASTNode* left, ASTNode* right, CodeGenContext* ctx, char** result);

/* Utility functions */
char* get_operator_string(OpType op);
char* ast_node_to_string(ASTNode* node, CodeGenContext* ctx);
int is_literal(ASTNode* node);
char* get_literal_string(ASTNode* node);

#endif /* CODEGEN_H */