#ifndef AST_H
#define AST_H

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NODE_CODE,
    NODE_FUNC,
    NODE_PARS,
    NODE_PARAM,
    NODE_RET,
    NODE_BODY,
    NODE_BLOCK,
    NODE_IF,
    NODE_IF_ELSE,
    NODE_ELIF,
    NODE_WHILE,
    NODE_DO_WHILE,
    NODE_FOR,
    NODE_ASSIGNMENT,
    NODE_ARRAY_ASSIGN,
    NODE_CALL,
    NODE_RETURN,
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_ID,
    NODE_ARRAY_ACCESS,
    NODE_STRING_LENGTH,
    NODE_ADDRESS,
    NODE_DEREF,
    NODE_INT_LITERAL,
    NODE_REAL_LITERAL,
    NODE_CHAR_LITERAL,
    NODE_STRING_LITERAL,
    NODE_BOOL_LITERAL,
    NODE_NULL_LITERAL,
    NODE_TYPE,
    NODE_VAR_DECL,
    NODE_ARRAY_DECL,
    NODE_LIST,
    NODE_VAR_DECL_INIT,
    NODE_VAR_ITEM
} NodeType;

typedef struct ASTNode {
    NodeType type;
    union {
        struct {
            char* name;
            struct ASTNode* params;
            struct ASTNode* return_type;
            struct ASTNode* vars;
            struct ASTNode* body;
        } func;
        
        struct {
            char* param_name;
            struct ASTNode* param_type;
            char* var_name;
        } param;
        
        struct {
            char* op;
            struct ASTNode* left;
            struct ASTNode* right;
        } binary_op;
        
        struct {
            char* op;
            struct ASTNode* operand;
        } unary_op;
        
        struct {
            char* name;
        } id;
        
        struct {
            char* name;
            struct ASTNode* index;
        } array_access;
        
        struct {
            char* var_name;
            struct ASTNode* value;
        } assignment;
        
        struct {
            char* var_name;
            struct ASTNode* index;
            struct ASTNode* value;
        } array_assignment;
        
        struct {
            struct ASTNode* condition;
            struct ASTNode* then_stmt;
            struct ASTNode* else_stmt;
        } if_stmt;
        
        struct {
            struct ASTNode* condition;
            struct ASTNode* body;
        } while_stmt;
        
        struct {
            struct ASTNode* body;
            struct ASTNode* condition;
        } do_while_stmt;
        
        struct {
            struct ASTNode* init;
            struct ASTNode* condition;
            struct ASTNode* update;
            struct ASTNode* body;
        } for_stmt;
        
        struct {
            struct ASTNode* vars;
            struct ASTNode* statements;
        } block;
        
        struct {
            char* func_name;
            struct ASTNode* args;
        } call;
        
        struct {
            struct ASTNode* value;
        } return_stmt;
        
        struct {
            char* type_name;
        } type;
        
        struct {
            struct ASTNode* type;
            char* var_name;
            int array_size;
            struct ASTNode* init_value;
        } var_decl;
        
        struct {
            char* var_name;
            struct ASTNode* init_value;
            int array_size;
        } var_item;
        
        struct {
            int value;
        } int_literal;
        
        struct {
            double value;
        } real_literal;
        
        struct {
            char value;
        } char_literal;
        
        struct {
            char* value;
        } string_literal;
        
        struct {
            int value;
        } bool_literal;
    } data;
    
    struct ASTNode** children;
    int child_count;
    int child_capacity;
} ASTNode;

/* Node creation functions */
ASTNode* create_node(NodeType type);
ASTNode* create_code_node(ASTNode* functions);
ASTNode* create_func_node(char* name, ASTNode* params, ASTNode* return_type, 
                         ASTNode* vars, ASTNode* body);
ASTNode* create_pars_node(ASTNode* param);
ASTNode* create_param_node(char* param_name, ASTNode* type, char* var_name);
ASTNode* create_list_node(ASTNode* item);
ASTNode* create_block_node(ASTNode* vars, ASTNode* statements);
ASTNode* create_if_node(ASTNode* condition, ASTNode* then_stmt, ASTNode* else_stmt);
ASTNode* create_if_else_node(ASTNode* condition, ASTNode* then_stmt, ASTNode* else_stmt);
ASTNode* create_elif_node(ASTNode* condition, ASTNode* then_stmt);
ASTNode* create_while_node(ASTNode* condition, ASTNode* body);
ASTNode* create_do_while_node(ASTNode* body, ASTNode* condition);
ASTNode* create_for_node(ASTNode* init, ASTNode* condition, ASTNode* update, ASTNode* body);
ASTNode* create_assignment_node(char* var_name, ASTNode* value);
ASTNode* create_array_assign_node(char* var_name, ASTNode* index, ASTNode* value);
ASTNode* create_call_node(char* func_name, ASTNode* args);
ASTNode* create_return_node(ASTNode* value);
ASTNode* create_binary_op(int op, ASTNode* left, ASTNode* right);
ASTNode* create_unary_op(int op, ASTNode* operand);
ASTNode* create_id_node(char* name);
ASTNode* create_array_access_node(char* name, ASTNode* index);
ASTNode* create_string_length_node(char* name);
ASTNode* create_address_node(char* name);
ASTNode* create_deref_node(ASTNode* expr);
ASTNode* create_int_literal(int value);
ASTNode* create_real_literal(double value);
ASTNode* create_char_literal(char value);
ASTNode* create_string_literal(char* value);
ASTNode* create_bool_literal(int value);
ASTNode* create_null_literal();
ASTNode* create_type_node(char* type_name);
ASTNode* create_var_decl(ASTNode* type, char* var_name);
ASTNode* create_var_decl_init(ASTNode* type, char* var_name, ASTNode* init_value);
ASTNode* create_multi_var_decl(ASTNode* type, ASTNode* var_items);
ASTNode* create_var_item(char* var_name, ASTNode* init_value, int array_size);
ASTNode* create_simple_multi_var_decl(ASTNode* type, char* var1, char* var2);
ASTNode* create_multi_array_decl(ASTNode* type, char* var1, int size1, char* var2, int size2);
ASTNode* create_mixed_var_decl(ASTNode* type, char* var1, ASTNode* init1, char* var2);
ASTNode* create_triple_var_init_decl(ASTNode* type, char* var1, ASTNode* init1, char* var2, ASTNode* init2, char* var3);
ASTNode* create_array_decl(ASTNode* type, char* var_name, int size);

/* List manipulation functions */
ASTNode* append_to_list(ASTNode* list, ASTNode* item);
ASTNode* append_param(ASTNode* params, ASTNode* param);

/* AST traversal and printing */
void print_ast(ASTNode* node, int indent);
void print_ast_inline(ASTNode* node);
void print_indent(int indent);
void print_node_type(ASTNode* node);
char* get_op_string(int op);

/* Memory management */
void free_ast(ASTNode* node);
int count_ast_nodes(ASTNode* node);
void validate_ast_integrity(ASTNode* node);

#endif