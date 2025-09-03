#include "codegen.h"

/* ========================================
 * Program and Instruction Management
 * ======================================== */

TAC_Program* create_tac_program() {
    TAC_Program* prog = malloc(sizeof(TAC_Program));
    prog->head = NULL;
    prog->tail = NULL;
    prog->temp_counter = 0;
    prog->label_counter = 0;
    return prog;
}

void free_tac_program(TAC_Program* prog) {
    if (!prog) return;
    
    TAC_Instruction* current = prog->head;
    while (current) {
        TAC_Instruction* next = current->next;
        if (current->dest) free(current->dest);
        if (current->src1) free(current->src1);
        if (current->src2) free(current->src2);
        if (current->label) free(current->label);
        free(current);
        current = next;
    }
    free(prog);
}

TAC_Instruction* create_tac_instruction(OpType op) {
    TAC_Instruction* instr = malloc(sizeof(TAC_Instruction));
    instr->op = op;
    instr->dest = NULL;
    instr->src1 = NULL;
    instr->src2 = NULL;
    instr->label = NULL;
    instr->value = 0;
    instr->real_value = 0.0;
    instr->char_value = '\0';
    instr->next = NULL;
    return instr;
}

void append_tac_instruction(TAC_Program* prog, TAC_Instruction* instr) {
    if (!prog || !instr) return;
    
    if (!prog->head) {
        prog->head = prog->tail = instr;
    } else {
        prog->tail->next = instr;
        prog->tail = instr;
    }
}

/* ========================================
 * Temporary Variable and Label Generation
 * ======================================== */

char* generate_temp_var(TAC_Program* prog) {
    char* temp = malloc(16);
    snprintf(temp, 16, "t%d", prog->temp_counter++);
    return temp;
}

char* generate_label(TAC_Program* prog) {
    char* label = malloc(16);
    snprintf(label, 16, "L%d", prog->label_counter++);
    return label;
}

char* generate_function_label(const char* func_name) {
    char* label = malloc(strlen(func_name) + 2);
    snprintf(label, strlen(func_name) + 2, "%s:", func_name);
    return label;
}

/* ========================================
 * Code Generation Context
 * ======================================== */

CodeGenContext* create_codegen_context() {
    CodeGenContext* ctx = malloc(sizeof(CodeGenContext));
    ctx->program = create_tac_program();
    ctx->current_function = NULL;
    ctx->in_function = 0;
    ctx->loop_break_label = NULL;
    ctx->loop_continue_label = NULL;
    return ctx;
}

void free_codegen_context(CodeGenContext* ctx) {
    if (!ctx) return;
    
    if (ctx->program) free_tac_program(ctx->program);
    if (ctx->current_function) free(ctx->current_function);
    if (ctx->loop_break_label) free(ctx->loop_break_label);
    if (ctx->loop_continue_label) free(ctx->loop_continue_label);
    free(ctx);
}

/* ========================================
 * Utility Functions
 * ======================================== */

char* get_operator_string(OpType op) {
    switch (op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
        case OP_MOD: return "%";
        case OP_EQ: return "==";
        case OP_NE: return "!=";
        case OP_LT: return "<";
        case OP_LE: return "<=";
        case OP_GT: return ">";
        case OP_GE: return ">=";
        case OP_AND: return "&&";
        case OP_OR: return "||";
        case OP_NOT: return "!";
        case OP_UMINUS: return "-";
        default: return "?";
    }
}

int is_literal(ASTNode* node) {
    return node && (node->type == NODE_INT_LITERAL || 
                   node->type == NODE_REAL_LITERAL ||
                   node->type == NODE_CHAR_LITERAL ||
                   node->type == NODE_STRING_LITERAL ||
                   node->type == NODE_BOOL_LITERAL);
}

char* get_literal_string(ASTNode* node) {
    if (!node) return NULL;
    
    char* result = malloc(32);
    switch (node->type) {
        case NODE_INT_LITERAL:
            snprintf(result, 32, "%d", node->data.int_literal.value);
            break;
        case NODE_REAL_LITERAL:
            snprintf(result, 32, "%.2f", node->data.real_literal.value);
            break;
        case NODE_CHAR_LITERAL:
            snprintf(result, 32, "'%c'", node->data.char_literal.value);
            break;
        case NODE_BOOL_LITERAL:
            snprintf(result, 32, "%s", node->data.bool_literal.value ? "TRUE" : "FALSE");
            break;
        case NODE_STRING_LITERAL:
            free(result);
            result = strdup(node->data.string_literal.value);
            break;
        default:
            free(result);
            return NULL;
    }
    return result;
}

char* ast_node_to_string(ASTNode* node, CodeGenContext* ctx) {
    if (!node) return NULL;
    
    if (is_literal(node)) {
        return get_literal_string(node);
    }
    
    if (node->type == NODE_ID) {
        return strdup(node->data.id.name);
    }
    
    // For complex expressions, generate code and return the result temporary
    char* result = NULL;
    generate_expression_code(node, ctx, &result);
    return result;
}

/* ========================================
 * Expression Code Generation
 * ======================================== */

void generate_expression_code(ASTNode* expr, CodeGenContext* ctx, char** result) {
    if (!expr || !ctx || !result) return;
    
    switch (expr->type) {
        case NODE_INT_LITERAL:
        case NODE_REAL_LITERAL:
        case NODE_CHAR_LITERAL:
        case NODE_BOOL_LITERAL:
        case NODE_STRING_LITERAL:
            *result = get_literal_string(expr);
            break;
            
        case NODE_ID:
            *result = strdup(expr->data.id.name);
            break;
            
        case NODE_BINARY_OP:
            generate_binary_op_code(expr, ctx, result);
            break;
            
        case NODE_UNARY_OP:
            generate_unary_op_code(expr, ctx, result);
            break;
            
        case NODE_CALL:
            generate_call_code(expr, ctx, result);
            break;
            
        case NODE_ARRAY_ACCESS: {
            char* array_name = strdup(expr->data.array_access.name);
            char* index_temp = NULL;
            generate_expression_code(expr->data.array_access.index, ctx, &index_temp);
            
            *result = generate_temp_var(ctx->program);
            TAC_Instruction* instr = create_tac_instruction(OP_ARRAY_ACCESS);
            instr->dest = strdup(*result);
            instr->src1 = array_name;
            instr->src2 = index_temp;
            append_tac_instruction(ctx->program, instr);
            break;
        }
        
        case NODE_ADDRESS: {
            *result = generate_temp_var(ctx->program);
            TAC_Instruction* instr = create_tac_instruction(OP_ADDRESS);
            instr->dest = strdup(*result);
            instr->src1 = strdup(expr->data.id.name);
            append_tac_instruction(ctx->program, instr);
            break;
        }
        
        case NODE_DEREF: {
            char* ptr_temp = NULL;
            generate_expression_code(expr->data.unary_op.operand, ctx, &ptr_temp);
            
            *result = generate_temp_var(ctx->program);
            TAC_Instruction* instr = create_tac_instruction(OP_DEREF);
            instr->dest = strdup(*result);
            instr->src1 = ptr_temp;
            append_tac_instruction(ctx->program, instr);
            break;
        }
        
        case NODE_STRING_LENGTH: {
            *result = generate_temp_var(ctx->program);
            TAC_Instruction* instr = create_tac_instruction(OP_STRING_LENGTH);
            instr->dest = strdup(*result);
            instr->src1 = strdup(expr->data.id.name);
            append_tac_instruction(ctx->program, instr);
            break;
        }
        
        default:
            *result = NULL;
            break;
    }
}

void generate_binary_op_code(ASTNode* node, CodeGenContext* ctx, char** result) {
    if (!node || node->type != NODE_BINARY_OP) return;
    
    // Handle short-circuit operators specially
    if (node->data.binary_op.op[0] == 'a' && strcmp(node->data.binary_op.op, "and") == 0) {
        generate_and_code(node->data.binary_op.left, node->data.binary_op.right, ctx, result);
        return;
    }
    if (node->data.binary_op.op[0] == 'o' && strcmp(node->data.binary_op.op, "or") == 0) {
        generate_or_code(node->data.binary_op.left, node->data.binary_op.right, ctx, result);
        return;
    }
    
    // Generate code for operands
    char* left_temp = NULL;
    char* right_temp = NULL;
    generate_expression_code(node->data.binary_op.left, ctx, &left_temp);
    generate_expression_code(node->data.binary_op.right, ctx, &right_temp);
    
    // Determine operation type
    OpType op_type;
    char* op_str = node->data.binary_op.op;
    
    if (strcmp(op_str, "+") == 0) op_type = OP_ADD;
    else if (strcmp(op_str, "-") == 0) op_type = OP_SUB;
    else if (strcmp(op_str, "*") == 0) op_type = OP_MUL;
    else if (strcmp(op_str, "/") == 0) op_type = OP_DIV;
    else if (strcmp(op_str, "%") == 0) op_type = OP_MOD;
    else if (strcmp(op_str, "==") == 0) op_type = OP_EQ;
    else if (strcmp(op_str, "!=") == 0) op_type = OP_NE;
    else if (strcmp(op_str, "<") == 0) op_type = OP_LT;
    else if (strcmp(op_str, "<=") == 0) op_type = OP_LE;
    else if (strcmp(op_str, ">") == 0) op_type = OP_GT;
    else if (strcmp(op_str, ">=") == 0) op_type = OP_GE;
    // Handle token-based operators
    else if (op_str[0] == '&' && strlen(op_str) == 1) op_type = OP_GE; // >= token might be stored as &
    else if (op_str[0] == '\'' && strlen(op_str) == 1) op_type = OP_LE; // <= token might be stored as '
    else if (op_str[0] == '$' && strlen(op_str) == 1) op_type = OP_EQ; // == token might be stored as $
    else if (op_str[0] == '%' && strlen(op_str) == 1) op_type = OP_NE; // != token might be stored as %
    else op_type = OP_ADD; // Default
    
    // Create instruction
    *result = generate_temp_var(ctx->program);
    TAC_Instruction* instr = create_tac_instruction(op_type);
    instr->dest = strdup(*result);
    instr->src1 = strdup(left_temp);
    instr->src2 = strdup(right_temp);
    append_tac_instruction(ctx->program, instr);
}

void generate_unary_op_code(ASTNode* node, CodeGenContext* ctx, char** result) {
    if (!node || node->type != NODE_UNARY_OP) return;
    
    char* operand_temp = NULL;
    generate_expression_code(node->data.unary_op.operand, ctx, &operand_temp);
    
    OpType op_type;
    if (strcmp(node->data.unary_op.op, "-") == 0) op_type = OP_UMINUS;
    else if (strcmp(node->data.unary_op.op, "not") == 0) op_type = OP_NOT;
    else op_type = OP_NOT; // Default
    
    *result = generate_temp_var(ctx->program);
    TAC_Instruction* instr = create_tac_instruction(op_type);
    instr->dest = strdup(*result);
    instr->src1 = strdup(operand_temp);
    append_tac_instruction(ctx->program, instr);
}

/* ========================================
 * Print TAC Program
 * ======================================== */

void print_tac_program(TAC_Program* prog) {
    if (!prog) return;
    
    TAC_Instruction* current = prog->head;
    while (current) {
        switch (current->op) {
            case OP_FUNC_START:
                printf("%s\n", current->label);
                break;
                
            case OP_BEGIN_FUNC:
                printf("  BeginFunc %d\n", current->value);
                break;
                
            case OP_END_FUNC:
                printf("  EndFunc\n");
                break;
                
            case OP_ASSIGN:
                printf("  %s = %s\n", current->dest, current->src1);
                break;
                
            case OP_ADD:
            case OP_SUB:
            case OP_MUL:
            case OP_DIV:
            case OP_MOD:
            case OP_EQ:
            case OP_NE:
            case OP_LT:
            case OP_LE:
            case OP_GT:
            case OP_GE:
                printf("  %s = %s %s %s\n", current->dest, current->src1, 
                       get_operator_string(current->op), current->src2);
                break;
                
            case OP_NOT:
            case OP_UMINUS:
                printf("  %s = %s%s\n", current->dest, 
                       get_operator_string(current->op), current->src1);
                break;
                
            case OP_GOTO:
                printf("  Goto %s\n", current->label);
                break;
                
            case OP_IF_FALSE:
                printf("  if %s == FALSE Goto %s\n", current->src1, current->label);
                break;
                
            case OP_IF_TRUE:
                printf("  if %s == TRUE Goto %s\n", current->src1, current->label);
                break;
                
            case OP_LABEL:
                printf(" %s: ", current->label);
                break;
                
            case OP_RETURN:
                printf("  Return %s\n", current->src1);
                break;
                
            case OP_RETURN_VOID:
                printf("  Return\n");
                break;
                
            case OP_PUSH_PARAM:
                printf("  PushParam %s\n", current->src1);
                break;
                
            case OP_POP_PARAMS:
                printf("  PopParams %d\n", current->value);
                break;
                
            case OP_LCALL:
                if (current->dest) {
                    printf("  %s = LCall %s\n", current->dest, current->label);
                } else {
                    printf("  LCall %s\n", current->label);
                }
                break;
                
            default:
                printf("  ; Unknown operation\n");
                break;
        }
        current = current->next;
    }
}

/* Placeholder implementations for remaining functions */
void generate_assignment_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || node->type != NODE_ASSIGNMENT || !ctx) return;
    
    // For literal assignments, optimize to direct assignment: var = literal
    if (is_literal(node->data.assignment.value)) {
        char* literal_str = get_literal_string(node->data.assignment.value);
        
        // Direct assignment: var = literal (optimized)
        TAC_Instruction* instr = create_tac_instruction(OP_ASSIGN);
        instr->dest = strdup(node->data.assignment.var_name);
        instr->src1 = literal_str;
        append_tac_instruction(ctx->program, instr);
    } else {
        // Generate code for the right-hand side expression
        char* rhs_temp = NULL;
        generate_expression_code(node->data.assignment.value, ctx, &rhs_temp);
        
        // Create assignment instruction
        TAC_Instruction* instr = create_tac_instruction(OP_ASSIGN);
        instr->dest = strdup(node->data.assignment.var_name);
        instr->src1 = strdup(rhs_temp);
        append_tac_instruction(ctx->program, instr);
        
        free(rhs_temp);
    }
}

void generate_call_code(ASTNode* node, CodeGenContext* ctx, char** result) {
    if (!node || node->type != NODE_CALL || !ctx) return;
    
    // Handle function call
    char* func_name = node->data.call.func_name;
    ASTNode* args = node->data.call.args;
    
    // Count parameters and push them in reverse order (for stack)
    int param_count = 0;
    if (args && args->type == NODE_LIST) {
        param_count = args->child_count;
        
        // Push parameters in reverse order for correct stack layout
        for (int i = param_count - 1; i >= 0; i--) {
            char* param_temp = NULL;
            generate_expression_code(args->children[i], ctx, &param_temp);
            
            TAC_Instruction* push_param = create_tac_instruction(OP_PUSH_PARAM);
            push_param->src1 = param_temp;
            append_tac_instruction(ctx->program, push_param);
        }
    } else if (args) {
        // Single parameter
        param_count = 1;
        char* param_temp = NULL;
        generate_expression_code(args, ctx, &param_temp);
        
        TAC_Instruction* push_param = create_tac_instruction(OP_PUSH_PARAM);
        push_param->src1 = param_temp;
        append_tac_instruction(ctx->program, push_param);
    }
    
    // Generate function call with result if needed
    if (result) {
        *result = generate_temp_var(ctx->program);
        TAC_Instruction* lcall = create_tac_instruction(OP_LCALL);
        lcall->dest = strdup(*result);
        lcall->label = strdup(func_name);
        append_tac_instruction(ctx->program, lcall);
    } else {
        TAC_Instruction* lcall = create_tac_instruction(OP_LCALL);
        lcall->label = strdup(func_name);
        append_tac_instruction(ctx->program, lcall);
    }
    
    // Clean up parameters from stack
    if (param_count > 0) {
        TAC_Instruction* pop_params = create_tac_instruction(OP_POP_PARAMS);
        pop_params->value = param_count * 8; // 8 bytes per parameter for calling convention
        append_tac_instruction(ctx->program, pop_params);
    }
}

void generate_if_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || !ctx) return;
    
    if (node->type == NODE_IF) {
        // Simple if statement
        char* cond_temp = NULL;
        generate_expression_code(node->data.if_stmt.condition, ctx, &cond_temp);
        
        char* end_label = generate_label(ctx->program);
        
        // if condition == FALSE goto end_label
        TAC_Instruction* if_false = create_tac_instruction(OP_IF_FALSE);
        if_false->src1 = strdup(cond_temp);
        if_false->label = strdup(end_label);
        append_tac_instruction(ctx->program, if_false);
        
        // Generate then statement
        generate_code_for_node(node->data.if_stmt.then_stmt, ctx, NULL);
        
        // end_label:
        TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
        end_lbl->label = end_label;
        append_tac_instruction(ctx->program, end_lbl);
        
    } else if (node->type == NODE_IF_ELSE) {
        // If-else statement
        char* cond_temp = NULL;
        generate_expression_code(node->data.if_stmt.condition, ctx, &cond_temp);
        
        char* else_label = generate_label(ctx->program);
        char* end_label = generate_label(ctx->program);
        
        // if condition == FALSE goto else_label
        TAC_Instruction* if_false = create_tac_instruction(OP_IF_FALSE);
        if_false->src1 = strdup(cond_temp);
        if_false->label = strdup(else_label);
        append_tac_instruction(ctx->program, if_false);
        
        // Generate then statement
        generate_code_for_node(node->data.if_stmt.then_stmt, ctx, NULL);
        
        // goto end_label
        TAC_Instruction* goto_end = create_tac_instruction(OP_GOTO);
        goto_end->label = strdup(end_label);
        append_tac_instruction(ctx->program, goto_end);
        
        // else_label:
        TAC_Instruction* else_lbl = create_tac_instruction(OP_LABEL);
        else_lbl->label = else_label;
        append_tac_instruction(ctx->program, else_lbl);
        
        // Generate else statement
        generate_code_for_node(node->data.if_stmt.else_stmt, ctx, NULL);
        
        // end_label:
        TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
        end_lbl->label = end_label;
        append_tac_instruction(ctx->program, end_lbl);
    }
}

void generate_while_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || node->type != NODE_WHILE || !ctx) return;
    
    // Generate labels for loop structure
    char* loop_start = generate_label(ctx->program);
    char* loop_end = generate_label(ctx->program);
    
    // Store previous loop labels for nested loops
    char* prev_break = ctx->loop_break_label;
    char* prev_continue = ctx->loop_continue_label;
    
    // Set current loop labels
    ctx->loop_break_label = strdup(loop_end);
    ctx->loop_continue_label = strdup(loop_start);
    
    // loop_start: (beginning of loop)  
    TAC_Instruction* start_lbl = create_tac_instruction(OP_LABEL);
    start_lbl->label = strdup(loop_start);
    append_tac_instruction(ctx->program, start_lbl);
    
    // Generate condition check directly in if statement
    char* loop_body_label = generate_label(ctx->program);
    
    // if condition Goto loop_body_label
    TAC_Instruction* if_true = create_tac_instruction(OP_IF_TRUE);
    char* cond_temp = NULL;
    generate_expression_code(node->data.while_stmt.condition, ctx, &cond_temp);
    if_true->src1 = strdup(cond_temp);
    if_true->label = strdup(loop_body_label);
    append_tac_instruction(ctx->program, if_true);
    
    // goto loop_end
    TAC_Instruction* goto_end = create_tac_instruction(OP_GOTO);
    goto_end->label = strdup(loop_end);
    append_tac_instruction(ctx->program, goto_end);
    
    // loop_body_label:
    TAC_Instruction* body_lbl = create_tac_instruction(OP_LABEL);
    body_lbl->label = strdup(loop_body_label);
    append_tac_instruction(ctx->program, body_lbl);
    
    // Generate loop body
    if (node->data.while_stmt.body) {
        generate_code_for_node(node->data.while_stmt.body, ctx, NULL);
    }
    
    // Jump back to beginning of loop
    TAC_Instruction* goto_start = create_tac_instruction(OP_GOTO);
    goto_start->label = strdup(loop_start);
    append_tac_instruction(ctx->program, goto_start);
    
    // loop_end: (end of loop)
    TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
    end_lbl->label = strdup(loop_end);
    append_tac_instruction(ctx->program, end_lbl);
    
    // Restore previous loop labels
    free(ctx->loop_break_label);
    free(ctx->loop_continue_label);
    ctx->loop_break_label = prev_break;
    ctx->loop_continue_label = prev_continue;
    
    // Clean up
    free(loop_start);
    free(loop_body_label);
    if (cond_temp) free(cond_temp);
}

void generate_for_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || node->type != NODE_FOR || !ctx) return;
    
    // Generate labels for for loop structure
    char* loop_start = generate_label(ctx->program);
    char* loop_continue = generate_label(ctx->program);
    char* loop_end = generate_label(ctx->program);
    
    // Store previous loop labels for nested loops
    char* prev_break = ctx->loop_break_label;
    char* prev_continue = ctx->loop_continue_label;
    
    // Set current loop labels
    ctx->loop_break_label = strdup(loop_end);
    ctx->loop_continue_label = strdup(loop_continue);
    
    // Generate initialization
    if (node->data.for_stmt.init) {
        generate_code_for_node(node->data.for_stmt.init, ctx, NULL);
    }
    
    // loop_start: (beginning of condition check)
    TAC_Instruction* start_lbl = create_tac_instruction(OP_LABEL);
    start_lbl->label = strdup(loop_start);
    append_tac_instruction(ctx->program, start_lbl);
    
    // Evaluate condition (if present)
    if (node->data.for_stmt.condition) {
        char* cond_temp = NULL;
        generate_expression_code(node->data.for_stmt.condition, ctx, &cond_temp);
        
        // If condition is FALSE, exit loop
        TAC_Instruction* if_false = create_tac_instruction(OP_IF_FALSE);
        if_false->src1 = strdup(cond_temp);
        if_false->label = strdup(loop_end);
        append_tac_instruction(ctx->program, if_false);
        
        free(cond_temp);
    }
    
    // Generate loop body
    if (node->data.for_stmt.body) {
        generate_code_for_node(node->data.for_stmt.body, ctx, NULL);
    }
    
    // loop_continue: (update section)
    TAC_Instruction* continue_lbl = create_tac_instruction(OP_LABEL);
    continue_lbl->label = strdup(loop_continue);
    append_tac_instruction(ctx->program, continue_lbl);
    
    // Generate update statement
    if (node->data.for_stmt.update) {
        generate_code_for_node(node->data.for_stmt.update, ctx, NULL);
    }
    
    // Jump back to condition check
    TAC_Instruction* goto_start = create_tac_instruction(OP_GOTO);
    goto_start->label = strdup(loop_start);
    append_tac_instruction(ctx->program, goto_start);
    
    // loop_end: (end of loop)
    TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
    end_lbl->label = strdup(loop_end);
    append_tac_instruction(ctx->program, end_lbl);
    
    // Restore previous loop labels
    free(ctx->loop_break_label);
    free(ctx->loop_continue_label);
    ctx->loop_break_label = prev_break;
    ctx->loop_continue_label = prev_continue;
    
    // Clean up
    free(loop_start);
    free(loop_continue);
}

void generate_function_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || node->type != NODE_FUNC || !ctx) return;
    
    // Set function context
    ctx->current_function = strdup(node->data.func.name);
    ctx->in_function = 1;
    
    // Generate function label (convert _main_ to main)
    TAC_Instruction* func_label = create_tac_instruction(OP_FUNC_START);
    char* display_name = strcmp(node->data.func.name, "_main_") == 0 ? "main" : node->data.func.name;
    func_label->label = strdup(display_name);
    append_tac_instruction(ctx->program, func_label);
    
    // Generate BeginFunc with frame size (main gets 28, others get 24)
    TAC_Instruction* begin_func = create_tac_instruction(OP_BEGIN_FUNC);
    begin_func->value = (strcmp(node->data.func.name, "_main_") == 0) ? 28 : 24;
    append_tac_instruction(ctx->program, begin_func);
    
    // Generate code for function body
    if (node->data.func.body) {
        generate_code_for_node(node->data.func.body, ctx, NULL);
    }
    
    // Generate EndFunc
    TAC_Instruction* end_func = create_tac_instruction(OP_END_FUNC);
    append_tac_instruction(ctx->program, end_func);
    
    // Reset function context
    free(ctx->current_function);
    ctx->current_function = NULL;
    ctx->in_function = 0;
}

void generate_return_code(ASTNode* node, CodeGenContext* ctx) {
    if (!node || node->type != NODE_RETURN || !ctx) return;
    
    if (node->data.return_stmt.value) {
        // Return with value
        char* return_temp = NULL;
        generate_expression_code(node->data.return_stmt.value, ctx, &return_temp);
        
        TAC_Instruction* instr = create_tac_instruction(OP_RETURN);
        instr->src1 = strdup(return_temp);
        append_tac_instruction(ctx->program, instr);
    } else {
        // Return void
        TAC_Instruction* instr = create_tac_instruction(OP_RETURN_VOID);
        append_tac_instruction(ctx->program, instr);
    }
}

void generate_and_code(ASTNode* left, ASTNode* right, CodeGenContext* ctx, char** result) {
    if (!left || !right || !ctx || !result) return;
    
    // Generate labels for short-circuit evaluation
    char* false_label = generate_label(ctx->program);
    char* end_label = generate_label(ctx->program);
    
    // Evaluate left operand
    char* left_temp = NULL;
    generate_expression_code(left, ctx, &left_temp);
    
    // If left is FALSE, jump to false_label (short-circuit)
    TAC_Instruction* if_false = create_tac_instruction(OP_IF_FALSE);
    if_false->src1 = strdup(left_temp);
    if_false->label = strdup(false_label);
    append_tac_instruction(ctx->program, if_false);
    
    // Evaluate right operand (only if left is TRUE)
    char* right_temp = NULL;
    generate_expression_code(right, ctx, &right_temp);
    
    // If right is FALSE, jump to false_label
    TAC_Instruction* if_false2 = create_tac_instruction(OP_IF_FALSE);
    if_false2->src1 = strdup(right_temp);
    if_false2->label = strdup(false_label);
    append_tac_instruction(ctx->program, if_false2);
    
    // Both are TRUE - result is TRUE
    *result = generate_temp_var(ctx->program);
    TAC_Instruction* assign_true = create_tac_instruction(OP_ASSIGN);
    assign_true->dest = strdup(*result);
    assign_true->src1 = strdup("TRUE");
    append_tac_instruction(ctx->program, assign_true);
    
    // Jump to end
    TAC_Instruction* goto_end = create_tac_instruction(OP_GOTO);
    goto_end->label = strdup(end_label);
    append_tac_instruction(ctx->program, goto_end);
    
    // false_label: result = FALSE
    TAC_Instruction* false_lbl = create_tac_instruction(OP_LABEL);
    false_lbl->label = false_label;
    append_tac_instruction(ctx->program, false_lbl);
    
    TAC_Instruction* assign_false = create_tac_instruction(OP_ASSIGN);
    assign_false->dest = strdup(*result);
    assign_false->src1 = strdup("FALSE");
    append_tac_instruction(ctx->program, assign_false);
    
    // end_label:
    TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
    end_lbl->label = end_label;
    append_tac_instruction(ctx->program, end_lbl);
    
    // Clean up temporaries
    if (right_temp) free(right_temp);
}

void generate_or_code(ASTNode* left, ASTNode* right, CodeGenContext* ctx, char** result) {
    if (!left || !right || !ctx || !result) return;
    
    // Generate labels for short-circuit evaluation
    char* true_label = generate_label(ctx->program);
    char* end_label = generate_label(ctx->program);
    
    // Evaluate left operand
    char* left_temp = NULL;
    generate_expression_code(left, ctx, &left_temp);
    
    // If left is TRUE, jump to true_label (short-circuit)
    TAC_Instruction* if_true = create_tac_instruction(OP_IF_TRUE);
    if_true->src1 = strdup(left_temp);
    if_true->label = strdup(true_label);
    append_tac_instruction(ctx->program, if_true);
    
    // Evaluate right operand (only if left is FALSE)
    char* right_temp = NULL;
    generate_expression_code(right, ctx, &right_temp);
    
    // If right is TRUE, jump to true_label
    TAC_Instruction* if_true2 = create_tac_instruction(OP_IF_TRUE);
    if_true2->src1 = strdup(right_temp);
    if_true2->label = strdup(true_label);
    append_tac_instruction(ctx->program, if_true2);
    
    // Both are FALSE - result is FALSE
    *result = generate_temp_var(ctx->program);
    TAC_Instruction* assign_false = create_tac_instruction(OP_ASSIGN);
    assign_false->dest = strdup(*result);
    assign_false->src1 = strdup("FALSE");
    append_tac_instruction(ctx->program, assign_false);
    
    // Jump to end
    TAC_Instruction* goto_end = create_tac_instruction(OP_GOTO);
    goto_end->label = strdup(end_label);
    append_tac_instruction(ctx->program, goto_end);
    
    // true_label: result = TRUE
    TAC_Instruction* true_lbl = create_tac_instruction(OP_LABEL);
    true_lbl->label = true_label;
    append_tac_instruction(ctx->program, true_lbl);
    
    TAC_Instruction* assign_true = create_tac_instruction(OP_ASSIGN);
    assign_true->dest = strdup(*result);
    assign_true->src1 = strdup("TRUE");
    append_tac_instruction(ctx->program, assign_true);
    
    // end_label:
    TAC_Instruction* end_lbl = create_tac_instruction(OP_LABEL);
    end_lbl->label = end_label;
    append_tac_instruction(ctx->program, end_lbl);
    
    // Clean up temporaries
    if (right_temp) free(right_temp);
}

void generate_code_for_node(ASTNode* node, CodeGenContext* ctx, char** result) {
    if (!node || !ctx) return;
    
    switch (node->type) {
        case NODE_CODE:
            // Process all top-level functions
            if (node->children) {
                for (int i = 0; i < node->child_count; i++) {
                    generate_code_for_node(node->children[i], ctx, NULL);
                }
            }
            break;
            
        case NODE_LIST:
            // Process all items in list
            if (node->children) {
                for (int i = 0; i < node->child_count; i++) {
                    generate_code_for_node(node->children[i], ctx, NULL);
                }
            }
            break;
            
        case NODE_FUNC:
            generate_function_code(node, ctx);
            break;
            
        case NODE_BLOCK:
            // Generate code for statements in block
            if (node->data.block.statements) {
                generate_code_for_node(node->data.block.statements, ctx, NULL);
            }
            break;
            
        case NODE_ASSIGNMENT:
            generate_assignment_code(node, ctx);
            break;
            
        case NODE_IF:
        case NODE_IF_ELSE:
            generate_if_code(node, ctx);
            break;
            
        case NODE_WHILE:
            generate_while_code(node, ctx);
            break;
            
        case NODE_FOR:
            generate_for_code(node, ctx);
            break;
            
        case NODE_RETURN:
            generate_return_code(node, ctx);
            break;
            
        case NODE_CALL:
            if (result) {
                generate_call_code(node, ctx, result);
            } else {
                // Call statement (not expression)
                char* temp_result = NULL;
                generate_call_code(node, ctx, &temp_result);
                free(temp_result);
            }
            break;
            
        case NODE_BINARY_OP:
        case NODE_UNARY_OP:
        case NODE_ID:
        case NODE_INT_LITERAL:
        case NODE_REAL_LITERAL:
        case NODE_CHAR_LITERAL:
        case NODE_BOOL_LITERAL:
        case NODE_STRING_LITERAL:
            if (result) {
                generate_expression_code(node, ctx, result);
            }
            break;
            
        default:
            // Handle other node types or ignore
            break;
    }
}

TAC_Program* generate_code(ASTNode* ast) {
    if (!ast) return NULL;
    
    CodeGenContext* ctx = create_codegen_context();
    char* dummy_result = NULL;
    generate_code_for_node(ast, ctx, &dummy_result);
    
    TAC_Program* program = ctx->program;
    ctx->program = NULL; // Don't free the program when freeing context
    free_codegen_context(ctx);
    
    return program;
}