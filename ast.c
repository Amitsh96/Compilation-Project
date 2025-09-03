#include "ast.h"
#include <string.h>

ASTNode* create_node(NodeType type) {
    ASTNode* node = malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "❌ MEMORY ERROR: Failed to allocate AST node\n");
        fprintf(stderr, "   Out of memory - cannot continue compilation\n");
        exit(EXIT_FAILURE);
    }
    
    node->type = type;
    node->children = NULL;
    node->child_count = 0;
    node->child_capacity = 0;
    
    // Initialize all union members to safe defaults
    memset(&node->data, 0, sizeof(node->data));
    
    return node;
}

ASTNode* create_code_node(ASTNode* functions) {
    ASTNode* node = create_node(NODE_CODE);
    if (functions) {
        node->children = malloc(sizeof(ASTNode*));
        node->children[0] = functions;
        node->child_count = 1;
        node->child_capacity = 1;
    }
    return node;
}

ASTNode* create_func_node(char* name, ASTNode* params, ASTNode* return_type, 
                         ASTNode* vars, ASTNode* body) {
    ASTNode* node = create_node(NODE_FUNC);
    if (name) {
        node->data.func.name = strdup(name);
    } else {
        node->data.func.name = strdup("unknown");
    }
    node->data.func.params = params;
    node->data.func.return_type = return_type;
    node->data.func.vars = vars;
    node->data.func.body = body;
    return node;
}

ASTNode* create_pars_node(ASTNode* param) {
    ASTNode* node = create_node(NODE_PARS);
    if (param) {
        node->children = malloc(sizeof(ASTNode*));
        node->children[0] = param;
        node->child_count = 1;
        node->child_capacity = 1;
    }
    return node;
}

ASTNode* create_param_node(char* param_name, ASTNode* type, char* var_name) {
    printf("DEBUG: create_param_node called with param_name='%s', var_name='%s'\n", 
           param_name ? param_name : "NULL", var_name ? var_name : "NULL");
    fflush(stdout);
    printf("DEBUG: type pointer = %p\n", (void*)type);
    fflush(stdout);
    
    if (!param_name) {
        printf("ERROR: param_name is NULL\n");
        return NULL;
    }
    if (!var_name) {
        printf("ERROR: var_name is NULL\n");
        return NULL;
    }
    if (!type) {
        printf("ERROR: type is NULL\n");
        return NULL;
    }
    
    ASTNode* node = create_node(NODE_PARAM);
    printf("DEBUG: created param node\n");
    fflush(stdout);
    
    node->data.param.param_name = strdup(param_name);
    printf("DEBUG: copied param_name\n");
    fflush(stdout);
    
    node->data.param.param_type = type;
    printf("DEBUG: assigned param_type\n");
    fflush(stdout);
    
    node->data.param.var_name = strdup(var_name);
    printf("DEBUG: copied var_name\n");
    fflush(stdout);
    
    return node;
}

ASTNode* create_list_node(ASTNode* item) {
    ASTNode* node = create_node(NODE_LIST);
    if (item) {
        node->children = malloc(sizeof(ASTNode*));
        node->children[0] = item;
        node->child_count = 1;
        node->child_capacity = 1;
    }
    return node;
}

ASTNode* create_block_node(ASTNode* vars, ASTNode* statements) {
    ASTNode* node = create_node(NODE_BLOCK);
    node->data.block.vars = vars;
    node->data.block.statements = statements;
    return node;
}

ASTNode* create_if_node(ASTNode* condition, ASTNode* then_stmt, ASTNode* else_stmt) {
    ASTNode* node = create_node(NODE_IF);
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.then_stmt = then_stmt;
    node->data.if_stmt.else_stmt = else_stmt;
    return node;
}

ASTNode* create_if_else_node(ASTNode* condition, ASTNode* then_stmt, ASTNode* else_stmt) {
    ASTNode* node = create_node(NODE_IF_ELSE);
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.then_stmt = then_stmt;
    node->data.if_stmt.else_stmt = else_stmt;
    return node;
}

ASTNode* create_elif_node(ASTNode* condition, ASTNode* then_stmt) {
    ASTNode* node = create_node(NODE_ELIF);
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.then_stmt = then_stmt;
    node->data.if_stmt.else_stmt = NULL;
    return node;
}

ASTNode* create_while_node(ASTNode* condition, ASTNode* body) {
    ASTNode* node = create_node(NODE_WHILE);
    node->data.while_stmt.condition = condition;
    node->data.while_stmt.body = body;
    return node;
}

ASTNode* create_do_while_node(ASTNode* body, ASTNode* condition) {
    ASTNode* node = create_node(NODE_DO_WHILE);
    node->data.do_while_stmt.body = body;
    node->data.do_while_stmt.condition = condition;
    return node;
}

ASTNode* create_for_node(ASTNode* init, ASTNode* condition, ASTNode* update, ASTNode* body) {
    ASTNode* node = create_node(NODE_FOR);
    node->data.for_stmt.init = init;
    node->data.for_stmt.condition = condition;
    node->data.for_stmt.update = update;
    node->data.for_stmt.body = body;
    return node;
}

ASTNode* create_assignment_node(char* var_name, ASTNode* value) {
    ASTNode* node = create_node(NODE_ASSIGNMENT);
    node->data.assignment.var_name = strdup(var_name);
    node->data.assignment.value = value;
    return node;
}

ASTNode* create_array_assign_node(char* var_name, ASTNode* index, ASTNode* value) {
    ASTNode* node = create_node(NODE_ARRAY_ASSIGN);
    node->data.array_assignment.var_name = strdup(var_name);
    node->data.array_assignment.index = index;
    node->data.array_assignment.value = value;
    return node;
}

ASTNode* create_call_node(char* func_name, ASTNode* args) {
    ASTNode* node = create_node(NODE_CALL);
    node->data.call.func_name = strdup(func_name);
    node->data.call.args = args;
    return node;
}

ASTNode* create_return_node(ASTNode* value) {
    ASTNode* node = create_node(NODE_RETURN);
    node->data.return_stmt.value = value;
    return node;
}

ASTNode* create_binary_op(int op, ASTNode* left, ASTNode* right) {
    ASTNode* node = create_node(NODE_BINARY_OP);
    node->data.binary_op.op = get_op_string(op);
    node->data.binary_op.left = left;
    node->data.binary_op.right = right;
    return node;
}

ASTNode* create_unary_op(int op, ASTNode* operand) {
    ASTNode* node = create_node(NODE_UNARY_OP);
    node->data.unary_op.op = get_op_string(op);
    node->data.unary_op.operand = operand;
    return node;
}

ASTNode* create_id_node(char* name) {
    ASTNode* node = create_node(NODE_ID);
    node->data.id.name = strdup(name);
    return node;
}

ASTNode* create_array_access_node(char* name, ASTNode* index) {
    ASTNode* node = create_node(NODE_ARRAY_ACCESS);
    node->data.array_access.name = strdup(name);
    node->data.array_access.index = index;
    return node;
}

ASTNode* create_string_length_node(char* name) {
    ASTNode* node = create_node(NODE_STRING_LENGTH);
    node->data.id.name = strdup(name);
    return node;
}

ASTNode* create_address_node(char* name) {
    ASTNode* node = create_node(NODE_ADDRESS);
    node->data.id.name = strdup(name);
    return node;
}

ASTNode* create_deref_node(ASTNode* expr) {
    ASTNode* node = create_node(NODE_DEREF);
    node->data.unary_op.operand = expr;
    return node;
}

ASTNode* create_int_literal(int value) {
    ASTNode* node = create_node(NODE_INT_LITERAL);
    node->data.int_literal.value = value;
    return node;
}

ASTNode* create_real_literal(double value) {
    ASTNode* node = create_node(NODE_REAL_LITERAL);
    node->data.real_literal.value = value;
    return node;
}

ASTNode* create_char_literal(char value) {
    ASTNode* node = create_node(NODE_CHAR_LITERAL);
    node->data.char_literal.value = value;
    return node;
}

ASTNode* create_string_literal(char* value) {
    ASTNode* node = create_node(NODE_STRING_LITERAL);
    node->data.string_literal.value = strdup(value);
    return node;
}

ASTNode* create_bool_literal(int value) {
    ASTNode* node = create_node(NODE_BOOL_LITERAL);
    node->data.bool_literal.value = value;
    return node;
}

ASTNode* create_null_literal() {
    return create_node(NODE_NULL_LITERAL);
}

ASTNode* create_type_node(char* type_name) {
    printf("DEBUG: create_type_node called with type_name='%s'\n", 
           type_name ? type_name : "NULL");
    fflush(stdout);
    
    if (!type_name) {
        printf("DEBUG: ERROR - type_name is NULL\n");
        fflush(stdout);
        return NULL;
    }
    
    ASTNode* node = create_node(NODE_TYPE);
    printf("DEBUG: created type node\n");
    fflush(stdout);
    
    node->data.type.type_name = strdup(type_name);
    printf("DEBUG: copied type_name\n");
    fflush(stdout);
    
    return node;
}

ASTNode* create_var_decl(ASTNode* type, char* var_name) {
    ASTNode* node = create_node(NODE_VAR_DECL);
    node->data.var_decl.type = type;
    node->data.var_decl.var_name = strdup(var_name);
    node->data.var_decl.array_size = 0;
    return node;
}

ASTNode* create_array_decl(ASTNode* type, char* var_name, int size) {
    ASTNode* node = create_node(NODE_ARRAY_DECL);
    node->data.var_decl.type = type;
    node->data.var_decl.var_name = strdup(var_name);
    node->data.var_decl.array_size = size;
    return node;
}

ASTNode* create_var_decl_init(ASTNode* type, char* var_name, ASTNode* init_value) {
    ASTNode* node = create_node(NODE_VAR_DECL_INIT);
    node->data.var_decl.type = type;
    node->data.var_decl.var_name = strdup(var_name);
    node->data.var_decl.array_size = 0;
    node->data.var_decl.init_value = init_value;
    return node;
}

ASTNode* create_multi_var_decl(ASTNode* type, ASTNode* var_items) {
    // Convert the var_items list into actual variable declarations
    ASTNode* decl_list = create_list_node(NULL);
    if (var_items && var_items->type == NODE_LIST) {
        for (int i = 0; i < var_items->child_count; i++) {
            ASTNode* item = var_items->children[i];
            ASTNode* decl;
            if (item->data.var_item.init_value) {
                decl = create_var_decl_init(type, item->data.var_item.var_name, item->data.var_item.init_value);
            } else if (item->data.var_item.array_size > 0) {
                decl = create_array_decl(type, item->data.var_item.var_name, item->data.var_item.array_size);
            } else {
                decl = create_var_decl(type, item->data.var_item.var_name);
            }
            if (i == 0) {
                decl_list->children[0] = decl;
                decl_list->child_count = 1;
            } else {
                append_to_list(decl_list, decl);
            }
        }
    }
    return decl_list;
}

ASTNode* create_var_item(char* var_name, ASTNode* init_value, int array_size) {
    ASTNode* node = create_node(NODE_VAR_ITEM);
    node->data.var_item.var_name = strdup(var_name);
    node->data.var_item.init_value = init_value;
    node->data.var_item.array_size = array_size;
    return node;
}

ASTNode* create_simple_multi_var_decl(ASTNode* type, char* var1, char* var2) {
    // Create a list containing both variable declarations
    ASTNode* decl1 = create_var_decl(type, var1);
    ASTNode* decl2 = create_var_decl(type, var2);
    ASTNode* list = create_list_node(decl1);
    return append_to_list(list, decl2);
}

ASTNode* create_multi_array_decl(ASTNode* type, char* var1, int size1, char* var2, int size2) {
    // Create a list containing both array declarations
    ASTNode* decl1 = create_array_decl(type, var1, size1);
    ASTNode* decl2 = create_array_decl(type, var2, size2);
    ASTNode* list = create_list_node(decl1);
    return append_to_list(list, decl2);
}

ASTNode* create_mixed_var_decl(ASTNode* type, char* var1, ASTNode* init1, char* var2) {
    // Create a list with one initialized and one uninitialized variable
    ASTNode* decl1 = create_var_decl_init(type, var1, init1);
    ASTNode* decl2 = create_var_decl(type, var2);
    ASTNode* list = create_list_node(decl1);
    return append_to_list(list, decl2);
}

ASTNode* create_triple_var_init_decl(ASTNode* type, char* var1, ASTNode* init1, char* var2, ASTNode* init2, char* var3) {
    // Create a list with three variable declarations
    ASTNode* decl1 = create_var_decl_init(type, var1, init1);
    ASTNode* decl2 = create_var_decl_init(type, var2, init2);
    ASTNode* decl3 = create_var_decl(type, var3);
    ASTNode* list = create_list_node(decl1);
    list = append_to_list(list, decl2);
    return append_to_list(list, decl3);
}

ASTNode* append_to_list(ASTNode* list, ASTNode* item) {
    if (!list) {
        return create_list_node(item);
    }
    
    if (!item) {
        fprintf(stderr, "⚠️  Warning: Attempting to append NULL item to list\n");
        return list;
    }
    
    if (list->child_count >= list->child_capacity) {
        size_t new_capacity = (list->child_capacity == 0) ? 4 : list->child_capacity * 2;
        ASTNode** new_children = realloc(list->children, new_capacity * sizeof(ASTNode*));
        if (!new_children) {
            fprintf(stderr, "❌ MEMORY ERROR: Failed to expand list capacity\n");
            fprintf(stderr, "   Requested size: %zu nodes\n", new_capacity);
            exit(EXIT_FAILURE);
        }
        list->children = new_children;
        list->child_capacity = new_capacity;
    }
    
    list->children[list->child_count++] = item;
    return list;
}

ASTNode* append_param(ASTNode* params, ASTNode* param) {
    return append_to_list(params, param);
}

char* get_op_string(int op) {
    switch (op) {
        case '+': return "+";
        case '-': return "-";
        case '*': return "*";
        case '/': return "/";
        case '=': return "=";
        case '>': return ">";
        case '<': return "<";
        case 258: return "==";  // EQ token value
        case 259: return "!=";  // NE token value
        case 260: return ">=";  // GE token value
        case 261: return "<=";  // LE token value
        case 262: return "and"; // AND token value
        case 263: return "or";  // OR token value
        case 264: return "not"; // NOT token value
        default: {
            char* str = malloc(10);
            sprintf(str, "%c", op);
            return str;
        }
    }
}

void print_indent(int indent) {
    for (int i = 0; i < indent; i++) {
        printf("  ");
    }
}

void print_ast_inline(ASTNode* node) {
    if (!node) return;
    
    switch (node->type) {
        case NODE_PARS:
            printf("(PARS");
            if (node->children && node->child_count > 0) {
                printf("\n");
                for (int i = 0; i < node->child_count; i++) {
                    printf("      ");  // Indent for parameters
                    print_ast_inline(node->children[i]);
                    printf("\n");
                }
                printf("    ");  // Closing indent
            } else {
                printf(" NONE");
            }
            printf(")");
            break;
            
        case NODE_PARAM:
            printf("(%s %s %s)", 
                   node->data.param.param_name,
                   node->data.param.param_type->data.type.type_name,
                   node->data.param.var_name);
            break;
            
        default:
            break;
    }
}

void print_ast(ASTNode* node, int indent) {
    if (!node) return;
    
    print_indent(indent);
    
    switch (node->type) {
        case NODE_CODE:
            printf("(CODE\n");
            if (node->children) {
                for (int i = 0; i < node->child_count; i++) {
                    print_ast(node->children[i], indent + 1);
                }
            }
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_FUNC:
            printf("(FUNC\n");
            
            // Print function name and parameters on same line
            print_indent(indent + 1);
            printf("%s ", node->data.func.name);
            if (node->data.func.params) {
                print_ast_inline(node->data.func.params);
            } else {
                printf("(PARS NONE)");
            }
            printf("\n");
            
            // Print return type
            print_indent(indent + 1);
            printf("(RET ");
            if (node->data.func.return_type) {
                printf("%s", node->data.func.return_type->data.type.type_name);
            } else {
                printf("NONE");
            }
            printf(")\n");
            
            // Print body
            print_indent(indent + 1);
            printf("(BODY\n");
            if (node->data.func.body) {
                print_ast(node->data.func.body, indent + 2);
            }
            print_indent(indent + 1);
            printf(")\n");
            
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_PARS:
            // This should be handled by print_ast_inline
            printf("(PARS\n");
            if (node->children) {
                for (int i = 0; i < node->child_count; i++) {
                    print_indent(indent + 1);
                    printf("(%s %s %s)\n", 
                           node->children[i]->data.param.param_name,
                           node->children[i]->data.param.param_type->data.type.type_name,
                           node->children[i]->data.param.var_name);
                }
            } else {
                print_indent(indent + 1);
                printf("NONE\n");
            }
            print_indent(indent);
            printf(")\n");
            return;
            
        case NODE_PARAM:
            printf("(%s %s %s)\n", 
                   node->data.param.param_name,
                   node->data.param.param_type->data.type.type_name,
                   node->data.param.var_name);
            return;
            
        case NODE_IF_ELSE:
            printf("(IF-ELSE\n");
            print_ast(node->data.if_stmt.condition, indent + 1);
            print_ast(node->data.if_stmt.then_stmt, indent + 1);
            print_ast(node->data.if_stmt.else_stmt, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_ELIF:
            printf("(ELIF\n");
            print_ast(node->data.if_stmt.condition, indent + 1);
            print_ast(node->data.if_stmt.then_stmt, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_WHILE:
            printf("(WHILE\n");
            print_ast(node->data.while_stmt.condition, indent + 1);
            print_ast(node->data.while_stmt.body, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_DO_WHILE:
            printf("(DO-WHILE\n");
            print_ast(node->data.do_while_stmt.body, indent + 1);
            print_ast(node->data.do_while_stmt.condition, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_BLOCK:
            printf("(BLOCK\n");
            if (node->data.block.statements) {
                if (node->data.block.statements->type == NODE_LIST) {
                    for (int i = 0; i < node->data.block.statements->child_count; i++) {
                        print_ast(node->data.block.statements->children[i], indent + 1);
                    }
                } else {
                    print_ast(node->data.block.statements, indent + 1);
                }
            }
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_ASSIGNMENT:
            printf("(= %s\n", node->data.assignment.var_name);
            print_ast(node->data.assignment.value, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_BINARY_OP:
            printf("(%s\n", node->data.binary_op.op);
            print_ast(node->data.binary_op.left, indent + 1);
            print_ast(node->data.binary_op.right, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_ID:
            printf("%s\n", node->data.id.name);
            return;
            
        case NODE_INT_LITERAL:
            printf("%d\n", node->data.int_literal.value);
            return;
            
        case NODE_REAL_LITERAL:
            printf("%.2f\n", node->data.real_literal.value);
            return;
            
        case NODE_CHAR_LITERAL:
            printf("'%c'\n", node->data.char_literal.value);
            return;
            
        case NODE_STRING_LITERAL:
            printf("%s\n", node->data.string_literal.value);
            return;
            
        case NODE_BOOL_LITERAL:
            printf("%s\n", node->data.bool_literal.value ? "TRUE" : "FALSE");
            return;
            
        case NODE_RETURN:
            if (node->data.return_stmt.value) {
                printf("(RET\n");
                print_ast(node->data.return_stmt.value, indent + 1);
                print_indent(indent);
                printf(")\n");
            } else {
                printf("(RET)\n");
            }
            return;
            
        case NODE_CALL:
            printf("(CALL %s\n", node->data.call.func_name);
            if (node->data.call.args) {
                print_ast(node->data.call.args, indent + 1);
            }
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_FOR:
            printf("(FOR\n");
            print_ast(node->data.for_stmt.init, indent + 1);
            print_ast(node->data.for_stmt.condition, indent + 1);
            print_ast(node->data.for_stmt.update, indent + 1);
            print_ast(node->data.for_stmt.body, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_UNARY_OP:
            printf("(%s\n", node->data.unary_op.op);
            print_ast(node->data.unary_op.operand, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_ARRAY_ACCESS:
            printf("(ARRAY_ACCESS %s\n", node->data.array_access.name);
            print_ast(node->data.array_access.index, indent + 1);
            print_indent(indent);
            printf(")\n");
            break;
            
        case NODE_NULL_LITERAL:
            printf("null\n");
            return;
            
        case NODE_LIST:
            if (node->children) {
                for (int i = 0; i < node->child_count; i++) {
                    print_ast(node->children[i], indent);
                }
            }
            return;
            
        default:
            printf("(UNKNOWN)\n");
            return;
    }
}

void free_ast(ASTNode* node) {
    if (!node) return;
    
    switch (node->type) {
        case NODE_FUNC:
            free(node->data.func.name);
            free_ast(node->data.func.params);
            free_ast(node->data.func.return_type);
            free_ast(node->data.func.vars);
            free_ast(node->data.func.body);
            break;
            
        case NODE_PARAM:
            free(node->data.param.param_name);
            free(node->data.param.var_name);
            free_ast(node->data.param.param_type);
            break;
            
        case NODE_ID:
        case NODE_ADDRESS:
        case NODE_STRING_LENGTH:
            free(node->data.id.name);
            break;
            
        case NODE_STRING_LITERAL:
            free(node->data.string_literal.value);
            break;
            
        case NODE_ASSIGNMENT:
            free(node->data.assignment.var_name);
            free_ast(node->data.assignment.value);
            break;
            
        case NODE_TYPE:
            free(node->data.type.type_name);
            break;
            
        case NODE_VAR_DECL:
        case NODE_ARRAY_DECL:
        case NODE_VAR_DECL_INIT:
            free(node->data.var_decl.var_name);
            free_ast(node->data.var_decl.type);
            if (node->data.var_decl.init_value) {
                free_ast(node->data.var_decl.init_value);
            }
            break;
            
        case NODE_VAR_ITEM:
            free(node->data.var_item.var_name);
            if (node->data.var_item.init_value) {
                free_ast(node->data.var_item.init_value);
            }
            break;
            
        case NODE_BINARY_OP:
            free_ast(node->data.binary_op.left);
            free_ast(node->data.binary_op.right);
            break;
            
        case NODE_UNARY_OP:
            free_ast(node->data.unary_op.operand);
            break;
            
        case NODE_IF:
        case NODE_IF_ELSE:
        case NODE_ELIF:
            free_ast(node->data.if_stmt.condition);
            free_ast(node->data.if_stmt.then_stmt);
            free_ast(node->data.if_stmt.else_stmt);
            break;
            
        case NODE_WHILE:
            free_ast(node->data.while_stmt.condition);
            free_ast(node->data.while_stmt.body);
            break;
            
        case NODE_DO_WHILE:
            free_ast(node->data.do_while_stmt.body);
            free_ast(node->data.do_while_stmt.condition);
            break;
            
        case NODE_FOR:
            free_ast(node->data.for_stmt.init);
            free_ast(node->data.for_stmt.condition);
            free_ast(node->data.for_stmt.update);
            free_ast(node->data.for_stmt.body);
            break;
            
        case NODE_BLOCK:
            free_ast(node->data.block.vars);
            free_ast(node->data.block.statements);
            break;
            
        case NODE_CALL:
            free(node->data.call.func_name);
            free_ast(node->data.call.args);
            break;
            
        case NODE_RETURN:
            free_ast(node->data.return_stmt.value);
            break;
            
        case NODE_ARRAY_ACCESS:
            free(node->data.array_access.name);
            free_ast(node->data.array_access.index);
            break;
            
        case NODE_ARRAY_ASSIGN:
            free(node->data.array_assignment.var_name);
            free_ast(node->data.array_assignment.index);
            free_ast(node->data.array_assignment.value);
            break;
            
        case NODE_DEREF:
            free_ast(node->data.unary_op.operand);
            break;
    }
    
    if (node->children) {
        for (int i = 0; i < node->child_count; i++) {
            free_ast(node->children[i]);
        }
        free(node->children);
    }
    
    free(node);
}

int count_ast_nodes(ASTNode* node) {
    if (!node) return 0;
    
    int count = 1;  // Count this node
    
    // Count children in the children array
    if (node->children) {
        for (int i = 0; i < node->child_count; i++) {
            count += count_ast_nodes(node->children[i]);
        }
    }
    
    // Count nodes in union members
    switch (node->type) {
        case NODE_FUNC:
            count += count_ast_nodes(node->data.func.params);
            count += count_ast_nodes(node->data.func.return_type);
            count += count_ast_nodes(node->data.func.vars);
            count += count_ast_nodes(node->data.func.body);
            break;
        case NODE_PARAM:
            count += count_ast_nodes(node->data.param.param_type);
            break;
        case NODE_BINARY_OP:
            count += count_ast_nodes(node->data.binary_op.left);
            count += count_ast_nodes(node->data.binary_op.right);
            break;
        case NODE_UNARY_OP:
            count += count_ast_nodes(node->data.unary_op.operand);
            break;
        // Add other node types as needed
        default:
            break;
    }
    
    return count;
}

void validate_ast_integrity(ASTNode* node) {
    if (!node) return;
    
    // Check for valid node type
    if (node->type < NODE_CODE || node->type > NODE_LIST) {
        fprintf(stderr, "⚠️  Warning: Invalid node type: %d\n", node->type);
        return;
    }
    
    // Check children array consistency
    if (node->child_count > 0 && !node->children) {
        fprintf(stderr, "⚠️  Warning: Node has child_count %d but NULL children array\n", 
                node->child_count);
        return;
    }
    
    if (node->child_count > node->child_capacity) {
        fprintf(stderr, "⚠️  Warning: child_count (%d) > child_capacity (%d)\n", 
                node->child_count, node->child_capacity);
        return;
    }
    
    // Recursively validate children
    if (node->children) {
        for (int i = 0; i < node->child_count; i++) {
            validate_ast_integrity(node->children[i]);
        }
    }
    
    // Validate union members based on node type
    switch (node->type) {
        case NODE_FUNC:
            validate_ast_integrity(node->data.func.params);
            validate_ast_integrity(node->data.func.return_type);
            validate_ast_integrity(node->data.func.vars);
            validate_ast_integrity(node->data.func.body);
            break;
        case NODE_BINARY_OP:
            validate_ast_integrity(node->data.binary_op.left);
            validate_ast_integrity(node->data.binary_op.right);
            break;
        case NODE_UNARY_OP:
            validate_ast_integrity(node->data.unary_op.operand);
            break;
        default:
            break;
    }
}