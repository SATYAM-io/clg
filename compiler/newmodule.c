#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

char input[100];
int pos = 0;

// Function declarations
int E();
int T();
int F();

// Utility: error handler
void error() {
    printf("Invalid expression!\n");
    exit(1);
}

// F -> (E) | number
int F() {
    int value = 0;

    // Case: (E)
    if (input[pos] == '(') {
        pos++;  // skip '('
        value = E();

        if (input[pos] == ')') {
            pos++;  // skip ')'
        } else {
            error();  // missing ')'
        }
    }
    // Case: number (multi-digit)
    else if (isdigit(input[pos])) {
        while (isdigit(input[pos])) {
            value = value * 10 + (input[pos] - '0');
            pos++;
        }
    }
    else {
        error();
    }

    return value;
}

// T -> F (* F)*
int T() {
    int value = F();

    while (input[pos] == '*') {
        pos++;  // skip '*'
        value = value * F();
    }

    return value;
}

// E -> T (+ T)*
int E() {
    int value = T();

    while (input[pos] == '+') {
        pos++;  // skip '+'
        value = value + T();
    }

    return value;
}

int main() {
    printf("Enter expr (e.g., 2*3+4): ");
    scanf("%s", input);

    int result = E();

    // Ensure full input is consumed
    if (input[pos] != '\0') {
        error();
    }

    printf("Result: %d\n", result);

    return 0;
}