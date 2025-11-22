#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char expr[MAX], postfix[MAX], tempVar = 'Z';
int top = -1;
char stack[MAX];

// Operator precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Stack push
void push(char c) {
    stack[++top] = c;
}

// Stack pop
char pop() {
    return (top == -1) ? '\0' : stack[top--];
}

// Convert infix to postfix using Shunting Yard
void infixToPostfix(char *infix, char *postfix) {
    int k = 0;
    for (int i = 0; infix[i]; i++) {
        char c = infix[i];
        if (isalnum(c)) {  // operand
            postfix[k++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(')
                postfix[k++] = pop();
            pop(); // remove '('
        } else { // operator
            while (top != -1 && precedence(stack[top]) >= precedence(c))
                postfix[k++] = pop();
            push(c);
        }
    }
    while (top != -1)
        postfix[k++] = pop();
    postfix[k] = '\0';
}

// Generate three-address code from postfix
void generateTAC(char *postfix, char lhs) {
    char tempStack[MAX];
    int tempTop = -1;

    for (int i = 0; postfix[i]; i++) {
        char c = postfix[i];
        if (isalnum(c)) {
            tempStack[++tempTop] = c;
        } else { // operator
            char op2 = tempStack[tempTop--];
            char op1 = tempStack[tempTop--];
            char res = tempVar--; // generate temporary variable
            printf("%c := %c %c %c\n", res, op1, c, op2);
            tempStack[++tempTop] = res;
        }
    }

    // Final assignment
    printf("%c := %c\n", lhs, tempStack[tempTop]);
}

int main() {
    printf("INTERMEDIATE CODE GENERATION\n\n");
    printf("Enter the Expression (e.g., w=a*(b+c)/d): ");
    scanf("%s", expr);

    // Extract LHS variable
    char lhs = expr[0];
    char rhs[MAX];
    strcpy(rhs, expr + 2); // skip "w="

    // Convert RHS to postfix
    infixToPostfix(rhs, postfix);

    printf("\nPostfix Expression: %s\n", postfix);
    printf("\nThe intermediate code:\n");

    // Generate Three Address Code
    generateTAC(postfix, lhs);

    return 0;
}