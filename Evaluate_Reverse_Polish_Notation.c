// https://leetcode.com/problems/evaluate-reverse-polish-notation
// The whole algorithm(infix to postfix) is presented in class.

int evalRPN(char** tokens, int tokensSize) {
    int n = tokensSize;
    int top = 0;
    int *stack = malloc(n * sizeof(int));

    for(int i = 0; i < n; i++) {
        char *token = tokens[i];

        // If the token is an operator, pop two operands and evaluate.
        if(strcmp(token, "+") == 0) {
            stack[top-2] += stack[top-1];
            top--;
        }
        else if(strcmp(token, "-") == 0) {
            stack[top-2] -= stack[top-1];
            top--;
        }
        else if(strcmp(token, "*") == 0) {
            stack[top-2] *= stack[top-1];
            top--;
        }
        else if(strcmp(token, "/") == 0) {
            stack[top-2] /= stack[top-1];
            top--;
        }
        // Otherwise, convert the token into an integer and push it.
        else {
            stack[top++] = atoi(token);
        }
    }

    int ans = stack[0];
    free(stack);

    return ans;
}
