#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"

typedef struct {
    int WIDTH;
    int HEIGHT;
    double X_LEFT;
    double X_RIGHT;
    double Y_LOW;
    double Y_HIGH;
} GraphParams;

int input_expression(char* str);
int is_allowed_char(char c);
int read_rest_line(void);
int read_token(char* str, int* i);
int read_function_s(char* str, int* i);
int read_function_c(char* str, int* i);
int read_function_t(char* str, int* i);
int read_function_l(char* str, int* i);
int validate_expression(const char* input);
int validate_parentheses(const char* input);
int validate_operators(const char* input);
char* insert_implicit_multiplication(const char* input);
int is_function(const char* str, int pos, char* name);
int precedence(char op);
int is_operator(char c);
char* convert_to_rpn(const char* input);
int process_number(const char* input, int* i, char* output, int* res_i, int* unary_minus);
int process_variable(const char* input, int* i, char* output, int* res_i, int* unary_minus);
int process_function(const char* input, const int* i, stack* st);
int process_left_paren(stack* st);
int process_right_paren(stack* st, char* output, int* res_i, int* unary_minus);
int process_operator(const char* input, int* i, stack* st, char* output, int* res_i);
double calculate_rpn(const char* rpn, double x);
int process_rpn_token(const char* token, double_stack* stack, double x);
void create_graph_field(const char* rpn, GraphParams params, int** field);
void print_graph_field(int** field, GraphParams params);
void display_error_message(int error_code);
int allocate_field(int*** field, GraphParams params);
void free_field(int** field, GraphParams params);

int main() {
    GraphParams params = {80, 25, 0, 4 * 3.14159265358979323846, -1, 1};
    char* inp = malloc(512 * sizeof(char));
    int** field = NULL;
    int error_code = 0;
    const char* rpn_expression = NULL;

    if (inp == NULL) {
        return 1;
    }

    printf("\033[2J\033[H");
    printf("Input expression\n");

    do {
        error_code = input_expression(inp);
        if (error_code == 0) {
            error_code = validate_expression(inp);
        }

        if (error_code != 0) {
            display_error_message(error_code);
            while (getchar() != '\n');
            printf("\033[2J\033[H");
            printf("Input expression\n");
        }
    } while (error_code != 0);

    rpn_expression = convert_to_rpn(insert_implicit_multiplication(inp));

    if (allocate_field(&field, params) == 0) {
        create_graph_field(rpn_expression, params, field);
        print_graph_field(field, params);
        free_field(field, params);
    }

    free(inp);
    return 0;
}

int input_expression(char* str) {
    int i = 0;
    int result = 0;
    char current_char = getchar();

    if (current_char == '\n') {
        return 4;
    }

    while (current_char != '\n' && result == 0) {
        if (!is_allowed_char(current_char)) {
            if (current_char >= 'A' && current_char <= 'Z') {
                result = 2;
            } else {
                printf("%c", current_char);
                result = 1;
            }
        }

        if (current_char != ' ') {
            str[i++] = current_char;
            ungetc(current_char, stdin);
            result = read_token(str, &i);
        }

        if (result == 0) {
            current_char = getchar();
        }
    }

    if (current_char != '\n') {
        read_rest_line();
    }

    str[i] = '\0';
    return result;
}

int is_allowed_char(char c) {
    return (c >= '0' && c <= '9') || c == 'x' || c == '+' || c == '-' || c == '*' || c == '/' || c == '(' ||
           c == ')' || c == ' ' || c == 's' || c == 'i' || c == 'n' || c == 'l' || c == 'c' || c == 'o' ||
           c == 't' || c == 'g' || c == 'a' || c == 'q' || c == 'r';
}

int read_rest_line(void) {
    char a;
    do {
        a = getchar();
    } while (a != '\n');
    return 0;
}

int read_token(char* str, int* i) {
    char current_char = getchar();
    int result = 0;

    if (current_char == 's') {
        result = read_function_s(str, i);
    } else if (current_char == 'c') {
        result = read_function_c(str, i);
    } else if (current_char == 't') {
        result = read_function_t(str, i);
    } else if (current_char == 'l') {
        result = read_function_l(str, i);
    } else if ('a' <= current_char && current_char <= 'z' && current_char != 'x') {
        result = 3;
    }

    return result;
}

int read_function_s(char* str, int* i) {
    char second_char = getchar();
    int result = 3;

    if (second_char == 'i') {
        char third_char = getchar();
        if (third_char == 'n') {
            str[(*i)++] = 'i';
            str[(*i)++] = 'n';
            result = 0;
        }
    } else if (second_char == 'q') {
        char third_char = getchar();
        if (third_char == 'r') {
            char fourth_char = getchar();
            if (fourth_char == 't') {
                str[(*i)++] = 'q';
                str[(*i)++] = 'r';
                str[(*i)++] = 't';
                result = 0;
            }
        }
    }

    return result;
}

int read_function_c(char* str, int* i) {
    char second_char = getchar();
    int result = 3;

    if (second_char == 'o') {
        char third_char = getchar();
        if (third_char == 's') {
            str[(*i)++] = 'o';
            str[(*i)++] = 's';
            result = 0;
        }
    } else if (second_char == 't') {
        char third_char = getchar();
        if (third_char == 'g') {
            str[(*i)++] = 't';
            str[(*i)++] = 'g';
            result = 0;
        }
    }

    return result;
}

int read_function_t(char* str, int* i) {
    char second_char = getchar();
    int result = 3;

    if (second_char == 'a') {
        char third_char = getchar();
        if (third_char == 'n') {
            str[(*i)++] = 'a';
            str[(*i)++] = 'n';
            result = 0;
        }
    }

    return result;
}

int read_function_l(char* str, int* i) {
    char second_char = getchar();
    int result = 3;

    if (second_char == 'n') {
        str[(*i)++] = 'n';
        result = 0;
    }

    return result;
}

int validate_expression(const char* input) {
    int result = validate_parentheses(input);
    if (result == 0) {
        result = validate_operators(input);
    }
    return result;
}

int validate_parentheses(const char* input) {
    int i = 0;
    int balance = 0;

    while (input[i] != '\0') {
        if (input[i] == '(') {
            balance++;
        } else if (input[i] == ')') {
            balance--;
            if (balance < 0) {
                return 3;
            }
        }
        i++;
    }

    return (balance != 0) ? 3 : 0;
}

int validate_operators(const char* input) {
    int i = 0;
    int last_type = 0;  // 0=начало, 1=операнд, 2=оператор, 3=откр.скобка, 4=закр.скобка
    char func_buf[10];

    while (input[i] != '\0') {
        if (input[i] == ' ') {
            i++;
            continue;
        }

        if (input[i] == '(') {
            last_type = 3;
        } else if (input[i] == ')') {
            last_type = 4;
        } else if (is_operator(input[i])) {
            if (input[i] == '-' && (last_type == 0 || last_type == 3)) {
                // унарный минус допустим
            } else if (last_type == 2 || last_type == 0 || last_type == 3) {
                return 3;
            }
            last_type = 2;
        } else if ((input[i] >= '0' && input[i] <= '9') || input[i] == 'x') {
            if (last_type == 1 || last_type == 4) {
                return 3;
            }
            while ((input[i] >= '0' && input[i] <= '9') || input[i] == '.' || input[i] == 'x') {
                i++;
            }
            last_type = 1;
            continue;
        } else {
            int len = is_function(input, i, func_buf);
            if (len > 0) {
                if (last_type == 1 || last_type == 4) {
                    return 3;
                }
                i += len;
                if (input[i] != '(') {
                    return 3;
                }
                continue;
            } else {
                return 3;
            }
        }
        i++;
    }

    return (last_type == 2) ? 3 : 0;
}

char* insert_implicit_multiplication(const char* input) {
    static char output[512];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < 510; i++) {
        output[j++] = input[i];
        char curr = input[i];
        char next = input[i + 1];

        int curr_is_operand = (curr == 'x') || (curr >= '0' && curr <= '9') || (curr == ')');
        int next_starts_func = 0;

        if (next >= 'a' && next <= 'z') {
            const char* funcs[] = {"sin", "cos", "tan", "ctg", "ln", "sqrt"};
            for (int f = 0; f < 6; f++) {
                int len = strlen(funcs[f]);
                if (strncmp(&input[i + 1], funcs[f], len) == 0) {
                    next_starts_func = 1;
                    break;
                }
            }
        }

        int next_is_operand = (next == 'x') || (next == '(') || next_starts_func;

        if (curr_is_operand && next_is_operand && j < 510) {
            output[j++] = '*';
        }
    }

    output[j] = '\0';
    return output;
}

int is_function(const char* str, int pos, char* name) {
    const char* FUNCTIONS[] = {"sin", "cos", "tan", "ctg", "ln", "sqrt"};

    for (int i = 0; i < 6; ++i) {
        int len = strlen(FUNCTIONS[i]);
        if (strncmp(&str[pos], FUNCTIONS[i], len) == 0) {
            strcpy(name, FUNCTIONS[i]);
            return len;
        }
    }

    return 0;
}

int precedence(char op) {
    if (op == '+' || op == '-') {
        return 1;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    return 0;
}

int is_operator(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }

char* convert_to_rpn(const char* input) {
    static char output[512];
    int res_i = 0;
    stack stack_obj;
    init(&stack_obj);
    int i = 0;
    int unary_minus = 0;

    while (input[i] != '\0') {
        if (input[i] == ' ') {
            i++;
        } else if (input[i] == '-' && (i == 0 || input[i - 1] == '(' || is_operator(input[i - 1]))) {
            unary_minus = 1;
            i++;
        } else if ((input[i] >= '0' && input[i] <= '9') || input[i] == '.') {
            process_number(input, &i, output, &res_i, &unary_minus);
        } else if (input[i] == 'x') {
            process_variable(input, &i, output, &res_i, &unary_minus);
        } else {
            char func_buf[10];
            int func_len = is_function(input, i, func_buf);
            if (func_len > 0) {
                process_function(input, &i, &stack_obj);
                i += func_len;
            } else if (input[i] == '(') {
                process_left_paren(&stack_obj);
                i++;
            } else if (input[i] == ')') {
                process_right_paren(&stack_obj, output, &res_i, &unary_minus);
                i++;
            } else if (is_operator(input[i])) {
                process_operator(input, &i, &stack_obj, output, &res_i);
            } else {
                i++;
            }
        }
    }

    while (stack_obj.last) {
        const char* op = stack_obj.last->data;
        for (int j = 0; op[j] != '\0'; j++) {
            output[res_i++] = op[j];
        }
        output[res_i++] = ' ';
        pop(&stack_obj);
    }

    output[res_i] = '\0';
    destroy(&stack_obj);
    return output;
}

int process_number(const char* input, int* i, char* output, int* res_i, int* unary_minus) {
    while ((input[*i] >= '0' && input[*i] <= '9') || input[*i] == '.') {
        output[(*res_i)++] = input[(*i)++];
    }
    output[(*res_i)++] = ' ';

    if (*unary_minus) {
        const char* neg = "neg ";
        for (int j = 0; neg[j] != '\0'; j++) {
            output[(*res_i)++] = neg[j];
        }
        *unary_minus = 0;
    }

    return 0;
}

int process_variable(const char* input, int* i, char* output, int* res_i, int* unary_minus) {
    output[(*res_i)++] = input[(*i)++];
    output[(*res_i)++] = ' ';

    if (*unary_minus) {
        const char* neg = "neg ";
        for (int j = 0; neg[j] != '\0'; j++) {
            output[(*res_i)++] = neg[j];
        }
        *unary_minus = 0;
    }

    return 0;
}

int process_function(const char* input, const int* i, stack* st) {
    char func_buf[10];
    int func_len = is_function(input, *i, func_buf);

    if (func_len > 0) {
        char* func_name = malloc(strlen(func_buf) + 1);
        if (func_name != NULL) {
            strcpy(func_name, func_buf);
            push(st, func_name);
        }
    }

    return 0;
}

int process_left_paren(stack* st) {
    char* lp = malloc(2);
    if (lp != NULL) {
        lp[0] = '(';
        lp[1] = '\0';
        push(st, lp);
    }
    return 0;
}

int process_right_paren(stack* st, char* output, int* res_i, int* unary_minus) {
    while (st->last && strcmp(st->last->data, "(") != 0) {
        const char* op = st->last->data;
        for (int j = 0; op[j] != '\0'; j++) {
            output[(*res_i)++] = op[j];
        }
        output[(*res_i)++] = ' ';
        pop(st);
    }

    if (st->last && strcmp(st->last->data, "(") == 0) {
        pop(st);
    }

    if (st->last && 'a' <= st->last->data[0] && st->last->data[0] <= 'z') {
        const char* fn = st->last->data;
        for (int j = 0; fn[j] != '\0'; j++) {
            output[(*res_i)++] = fn[j];
        }
        output[(*res_i)++] = ' ';
        pop(st);

        if (*unary_minus) {
            const char* neg = "neg ";
            for (int j = 0; neg[j] != '\0'; j++) {
                output[(*res_i)++] = neg[j];
            }
            *unary_minus = 0;
        }
    }

    return 0;
}

int process_operator(const char* input, int* i, stack* st, char* output, int* res_i) {
    char* op = malloc(2);
    if (op == NULL) {
        return 1;
    }

    op[0] = input[*i];
    op[1] = '\0';

    while (st->last && is_operator(st->last->data[0]) &&
           precedence(st->last->data[0]) >= precedence(input[*i])) {
        const char* sop = st->last->data;
        output[(*res_i)++] = sop[0];
        output[(*res_i)++] = ' ';
        pop(st);
    }

    push(st, op);
    (*i)++;
    return 0;
}

double calculate_rpn(const char* rpn, double x) {
    double_stack stack_obj;
    init_double_stack(&stack_obj);
    char token[32];
    int i = 0;

    while (rpn[i] != '\0') {
        if (rpn[i] == ' ') {
            i++;
        } else {
            int t = 0;
            while (rpn[i] != ' ' && rpn[i] != '\0') {
                token[t++] = rpn[i++];
            }
            token[t] = '\0';
            process_rpn_token(token, &stack_obj, x);
        }
    }

    double result = pop_double(&stack_obj);
    destroy_double_stack(&stack_obj);
    return result;
}

int process_rpn_token(const char* token, double_stack* stack, double x) {
    if (('0' <= token[0] && token[0] <= '9') || (token[0] == '-' && ('0' <= token[1] && token[1] <= '9'))) {
        double val = atof(token);
        push_double(stack, val);
    } else if (strcmp(token, "x") == 0) {
        push_double(stack, x);
    } else if (strlen(token) == 1 && strchr("+-*/", token[0])) {
        double b = pop_double(stack);
        double a = pop_double(stack);
        switch (token[0]) {
            case '+':
                push_double(stack, a + b);
                break;
            case '-':
                push_double(stack, a - b);
                break;
            case '*':
                push_double(stack, a * b);
                break;
            case '/':
                push_double(stack, a / b);
                break;
        }
    } else if (strcmp(token, "sin") == 0) {
        double arg = pop_double(stack);
        push_double(stack, sin(arg));
    } else if (strcmp(token, "cos") == 0) {
        double arg = pop_double(stack);
        push_double(stack, cos(arg));
    } else if (strcmp(token, "tan") == 0) {
        double arg = pop_double(stack);
        push_double(stack, tan(arg));
    } else if (strcmp(token, "ctg") == 0) {
        double arg = pop_double(stack);
        push_double(stack, 1.0 / tan(arg));
    } else if (strcmp(token, "ln") == 0) {
        double arg = pop_double(stack);
        push_double(stack, log(arg));
    } else if (strcmp(token, "sqrt") == 0) {
        double arg = pop_double(stack);
        push_double(stack, sqrt(arg));
    } else if (strcmp(token, "neg") == 0) {
        double arg = pop_double(stack);
        push_double(stack, -arg);
    }

    return 0;
}

void create_graph_field(const char* rpn, GraphParams params, int** field) {
    double step = (params.X_RIGHT - params.X_LEFT) / (params.WIDTH - 1);
    double y_step = (params.Y_HIGH - params.Y_LOW) / (params.HEIGHT - 1);
    int column = 0;

    for (int i = 0; i < params.HEIGHT; i++) {
        for (int j = 0; j < params.WIDTH; j++) {
            field[i][j] = 0;
        }
    }

    for (double x = params.X_LEFT; x <= params.X_RIGHT; x += step) {
        double val_y = calculate_rpn(rpn, x);
        if (params.Y_LOW <= val_y && val_y <= params.Y_HIGH) {
            int row = (int)((val_y - params.Y_LOW) / y_step);
            if (row >= 0 && row < params.HEIGHT && column >= 0 && column < params.WIDTH) {
                field[row][column] = 1;
            }
        }
        column++;
    }
}

void print_graph_field(int** field, GraphParams params) {
    printf("\033[2J\033[H");
    for (int i = 0; i < params.HEIGHT; i++) {
        for (int j = 0; j < params.WIDTH; j++) {
            if (field[i][j] == 0) {
                putchar('.');
            } else {
                putchar('*');
            }
        }
        putchar('\n');
    }
}

void display_error_message(int error_code) {
    if (error_code == 1) {
        printf("Invalid symbol");
    } else if (error_code == 2) {
        printf("Use only lowercase letters");
    } else if (error_code == 3) {
        printf("Incorrect input of function");
    } else if (error_code == 4) {
        printf("Empty input");
    }
}

int allocate_field(int*** field, GraphParams params) {
    *field = malloc(params.HEIGHT * sizeof(int*));
    if (*field == NULL) {
        return 1;
    }

    for (int i = 0; i < params.HEIGHT; i++) {
        (*field)[i] = malloc(params.WIDTH * sizeof(int));
        if ((*field)[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free((*field)[j]);
            }
            free(*field);
            return 1;
        }
    }

    return 0;
}

void free_field(int** field, GraphParams params) {
    for (int i = 0; i < params.HEIGHT; i++) {
        free(field[i]);
    }
    free(field);
}