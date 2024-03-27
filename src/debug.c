#include <stdio.h>
#include <malloc.h>
#include "debug.h"
#include "opcodes.h"

static int printInstruction(const char* name, int offset);
static void printLexeme(const char* tokenName, LexerState* ls);
static char* operatorName(enum TokenType type);
static int dasm_instr(Bytecode* bc, int idx);

void debug_printToken(LexerState* ls) {
    switch (ls->current.type) {
        case TOK_OP_EQ:
            printLexeme("TOK_OP_EQ", ls);
            break;
        case TOK_OP_NE:
            printLexeme("TOK_OP_NE", ls);
            break;
        case TOK_ERROR:
            printLexeme("TOK_ERROR", ls);
            break;
        case TOK_END:
            printLexeme("TOK_END", ls);
            break;
        case TOK_KW_FN:
            printLexeme("TOK_KW_FN", ls);
            break;
        case TOK_LPAREN:
            printLexeme("TOK_LPAREN", ls);
            break;
        case TOK_RPAREN:
            printLexeme("TOK_RPAREN", ls);
            break;
        case TOK_LBRACKET:
            printLexeme("TOK_LBRACKET", ls);
            break;
        case TOK_RBRACKET:
            printLexeme("TOK_RBRACKET", ls);
            break;
        case TOK_IDENT:
            printLexeme("TOK_IDENT", ls);
            break;
        case TOK_ARROW:
            printLexeme("TOK_ARROW", ls);
            break;
        case TOK_SEMI:
            printLexeme("TOK_SEMI", ls);
            break;
        case TOK_STRING:
            printLexeme("TOK_STRING", ls);
            break;
        case TOK_ASSIGN:
            printLexeme("TOK_ASSIGN", ls);
            break;
        case TOK_COLON:
            printLexeme("TOK_COLON", ls);
            break;
        case TOK_COMMA:
            printLexeme("TOK_COMMA", ls);
            break;
        case TOK_TILDE:
            printLexeme("TOK_TILDE", ls);
            break;
        case TOK_PLUS:
            printLexeme("TOK_PLUS", ls);
            break;
        case TOK_MINUS:
            printLexeme("TOK_MINUS", ls);
            break;
        case TOK_MULT:
            printLexeme("TOK_MULT", ls);
            break;
        case TOK_DIV:
            printLexeme("TOK_DIV", ls);
            break;
        case TOK_NUMBER:
            printLexeme("TOK_NUMBER", ls);
            break;
        case TOK_MULT_ASSIGN:
            printLexeme("TOK_MULT_ASSIGN", ls);
            break;
        case TOK_PLUS_ASSIGN:
            printLexeme("TOK_PLUS_ASSIGN", ls);
            break;
        case TOK_MINUS_ASSIGN:
            printLexeme("TOK_MINUS_ASSIGN", ls);
            break;
        case TOK_DIV_ASSIGN:
            printLexeme("TOK_DIV_ASSIGN", ls);
            break;
        case TOK_KW_FLOAT:
            printLexeme("TOK_KW_FLOAT", ls);
            break;
        case TOK_KW_INT:
            printLexeme("TOK_KW_INT", ls);
            break;
        case TOK_KW_LET:
            printLexeme("TOK_KW_LET", ls);
            break;
        case TOK_KW_PUB:
            printLexeme("TOK_KW_PUB", ls);
            break;
        case TOK_KW_RETURN:
            printLexeme("TOK_KW_RETURN", ls);
            break;
        case TOK_KW_SELF:
            printLexeme("TOK_KW_SELF", ls);
            break;
        case TOK_KW_STRING:
            printLexeme("TOK_KW_STRING", ls);
            break;
        case TOK_KW_STRUCT:
            printLexeme("TOK_KW_STRUCT", ls);
            break;
        case TOK_KW_VOID:
            printLexeme("TOK_KW_VOID", ls);
            break;
        case TOK_KW_FALSE:
            printLexeme("TOK_KW_FALSE", ls);
            break;
        case TOK_KW_TRUE:
            printLexeme("TOK_KW_TRUE", ls);
            break;
        case TOK_OP_LT:
            printLexeme("TOK_OP_LT", ls);
            break;
        case TOK_OP_LE:
            printLexeme("TOK_OP_LE", ls);
            break;
        case TOK_OP_GT:
            printLexeme("TOK_OP_GT", ls);
            break;
        case TOK_OP_GE:
            printLexeme("TOK_OP_GE", ls);
            break;
        case TOK_KW_BOOL:
            printLexeme("TOK_KW_BOOL", ls);
            break;
        case TOK_OP_NOT:
            printLexeme("TOK_OP_NOT", ls);
            break;
        default:
            printf("[UNKNOWN TOKEN]\n");
    }
}

static void printAst(AST* ast) {
    switch (ast->type) {
        case AST_TOPLEVEL_STMT_LIST: {
            int count = ast->data.AST_TOPLEVEL_STMT_LIST.statements->count;
            for (int i = 0; i < count; ++i) {
                printAst(ast->data.AST_TOPLEVEL_STMT_LIST.statements->nodes[i]);
            }
            break;
        }
        case AST_FN_DEFINITION:
            printf("(fn %s () ", ast->data.AST_FN_DEFINITION.name);
            printAst(ast->data.AST_FN_DEFINITION.body);
            printf(")");
            break;
        case AST_BODY: {
            int count = ast->data.AST_BODY.decls->count;
            for (int i = 0; i < count; ++i) {
                printAst(ast->data.AST_BODY.decls->nodes[i]);
            }
            break;
        }
        case AST_VAR_DECL: {
            printf("(decl %s ", ast->data.AST_VAR_DECL.name);
            printAst(ast->data.AST_VAR_DECL.initial);
            printf(")");

            break;
        }
        case AST_LIT_FLOAT:
            printf("%f", ast->data.AST_LIT_FLOAT.value);
            break;
        case AST_LIT_INTEGER:
            printf("%d", ast->data.AST_LIT_INTEGER.value);
            break;
        case AST_LIT_STR:
            printf("\"%s\"", ast->data.AST_LIT_STR.value);
        case AST_LIT_BOOL:
            printf("%s", ast->data.AST_LIT_BOOL.value ? "true" : "false");
            break;
        case AST_BINARY_EXPR:
            printf("(%s ", operatorName(ast->data.AST_BINARY_EXPR.op));
            printAst(ast->data.AST_BINARY_EXPR.lh);
            printf(" ");
            printAst(ast->data.AST_BINARY_EXPR.rh);
            printf(")");
            break;
        case AST_UNARY_EXPR:
            printf("(%s ", operatorName(ast->data.AST_UNARY_EXPR.op));
            printAst(ast->data.AST_UNARY_EXPR.expr);
            printf(")");
            break;
        case AST_FUNCTION_CALL:
            printf("(call ");
            printAst(ast->data.AST_FUNCTION_CALL.callNode);
            printf("(");

            for (int i = 0; i < ast->data.AST_FUNCTION_CALL.args->count; ++i) {
                printAst(ast->data.AST_FUNCTION_CALL.args->nodes[i]);
            }

            printf("))");
            break;
        case AST_VAR_EXPR:
            printf("%s", ast->data.AST_VAR_EXPR.name);
            break;
        default:
            printf("[UNKNOWN AST NODE]");
    }
}

void debug_printAst(AST* ast) {
    if (!ast) { return; }
    printf("AST: ");
    printAst(ast);
    printf("\n");
}

static char* operatorName(enum TokenType type) {
    switch (type) {
        case TOK_OP_NE:
            return "!=";
        case TOK_OP_EQ:
            return "==";
        case TOK_OP_GE:
            return ">=";
        case TOK_OP_LT:
            return "<";
        case TOK_OP_GT:
            return ">";
        case TOK_OP_LE:
            return "<";
        case TOK_PLUS:
            return "+";
        case TOK_MINUS:
            return "-";
        case TOK_MULT:
            return "*";
        case TOK_DIV:
            return "/";
        case TOK_OP_NOT:
            return "!";
        default:
            return "[UNKNOWN OP]";
    }
}

static void printLexeme(const char* tokenName, LexerState* ls) {
    Lexeme* lexContent = &ls->current.lex;
    size_t size = lexContent->length + 1;
    char* lex = malloc(size);
    memset(lex, 0, size);
    strncpy(lex, ls->source + lexContent->start, lexContent->length);
    printf("%s [ \"%s\", [%zu:%zu] ]\n", tokenName, lex, lexContent->line+1, lexContent->col+1);
    free(lex);
}

static int printInstruction(const char* name, int offset) {
    printf("%s\n", name);
    return offset + 1;
}

static int dasm_instr(Bytecode* bc, int idx) {
    printf("%04d ", idx);

    uint8_t instruction = bc->ops[idx];
    switch (instruction) {
        case OPCODE_HALT:
            return printInstruction("OPCODE_HALT", idx);
        default:
            printf("Unknown opcode %d\n", instruction);
            return idx + 1;
    }
}

void debug_dasm(Bytecode* bc) {
    for (int i = 0; i < bc->count;) {
        i = dasm_instr(bc, i);
    }
}