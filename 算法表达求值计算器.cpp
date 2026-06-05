#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_STACK_SIZE 100    // 栈最大容量
#define MAX_EXPR_LENGTH 1000  // 表达式最大长度

// 运算符栈结构
typedef struct {
    char data[MAX_STACK_SIZE];
    int top;  // 栈顶指针(-1为空)
} OpStack;

// 运算数栈结构(存整数)
typedef struct {
    int data[MAX_STACK_SIZE];
    int top;  // 栈顶指针(-1为空)
} NumStack;

// 初始化运算符栈
void initOpStack(OpStack* stack) {
    stack->top = -1;
}

// 初始化运算数栈
void initNumStack(NumStack* stack) {
    stack->top = -1;
}

// 运算符入栈
int pushOp(OpStack* stack, char op) {
    if (stack->top >= MAX_STACK_SIZE - 1) {
        printf("运算符栈溢出！\n");
        return 0;
    }
    stack->data[++stack->top] = op;
    return 1;
}

// 运算数入栈
int pushNum(NumStack* stack, int num) {
    if (stack->top >= MAX_STACK_SIZE - 1) {
        printf("运算数栈溢出！\n");
        return 0;
    }
    stack->data[++stack->top] = num;
    return 1;
}

// 运算符出栈
char popOp(OpStack* stack) {
    if (stack->top == -1) {
        printf("运算符栈为空！\n");
        return '\0';
    }
    return stack->data[stack->top--];
}

// 运算数出栈
int popNum(NumStack* stack) {
    if (stack->top == -1) {
        printf("运算数栈为空！\n");
        return 0;
    }
    return stack->data[stack->top--];
}

// 获取栈顶运算符(不弹出)
char getTopOp(OpStack* stack) {
    return (stack->top == -1) ? '\0' : stack->data[stack->top];
}

// 运算符优先级比较:1(θ1>θ2),0(相等),-1(θ1<θ2)
int precedence(char theta1, char theta2) {
    if (theta1 == '(') {
        return (theta2 == ')') ? 0 : -1;
    }
    if (theta2 == '(') return -1;
    if (theta2 == ')') return 1;

    int p1 = (theta1 == '+' || theta1 == '-') ? 1 :
        (theta1 == '*' || theta1 == '/') ? 2 : 0;
    int p2 = (theta2 == '+' || theta2 == '-') ? 1 :
        (theta2 == '*' || theta2 == '/') ? 2 : 0;

    return (p1 > p2) ? 1 : (p1 == p2) ? 0 : -1;
}

// 执行一次运算:弹出两个数和一个运算符,结果入栈
int calculate(NumStack* numStack, OpStack* opStack) {
    if (numStack->top < 1 || opStack->top < 0) {
        printf("运算失败:栈元素不足！\n");
        return 0;
    }

    int b = popNum(numStack);
    int a = popNum(numStack);
    char op = popOp(opStack);
    int result;

    switch (op) {
    case '+': result = a + b; break;
    case '-': result = a - b; break;
    case '*': result = a * b; break;
    case '/':
        if (b == 0) {
            printf("错误:除数为零！\n");
            return 0;
        }
        result = a / b;
        break;
    default:
        printf("错误:无效运算符 %c！\n", op);
        return 0;
    }

    pushNum(numStack, result);
    return 1;
}

// 打印栈状态和当前操作
void printStacks(OpStack* opStack, NumStack* numStack, char currentChar, const char* operation) {
    printf("运算符栈：");
    for (int i = 0; i <= opStack->top; i++) printf("%c ", opStack->data[i]);
    printf(" | 运算数栈：");
    for (int i = 0; i <= numStack->top; i++) printf("%d ", numStack->data[i]);
    printf(" | 当前字符：%c | 操作：%s\n", currentChar, operation);
}

// 表达式求值主函数
int evaluateExpression(const char* expr) {
    OpStack opStack;
    NumStack numStack;
    initOpStack(&opStack);
    initNumStack(&numStack);
    pushOp(&opStack, '#');  // 栈底结束符

    int i = 0;
    int len = strlen(expr);
    char currentChar;

    while (i <= len) {
        currentChar = (i < len) ? expr[i] : '#';  // 末尾补结束符

        if (isdigit(currentChar)) {  // 处理数字
            int num = 0;
            while (i < len && isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            pushNum(&numStack, num);
            printStacks(&opStack, &numStack, currentChar, "数字入栈");
        }
        else {  // 处理运算符/特殊字符
            char topOp = getTopOp(&opStack);
            int cmp = precedence(topOp, currentChar);

            if (cmp < 0) {  // 栈顶优先级低,当前运算符入栈
                pushOp(&opStack, currentChar);
                printStacks(&opStack, &numStack, currentChar, "运算符入栈");
                i++;
            }
            else if (cmp == 0) {  // 优先级相等
                if (topOp == '(' && currentChar == ')') {  // 括号匹配
                    popOp(&opStack);
                    printStacks(&opStack, &numStack, currentChar, "匹配括号,弹出'('");
                    i++;
                }
                else if (topOp == '#' && currentChar == '#') {  // 表达式结束
                    printStacks(&opStack, &numStack, currentChar, "表达式结束");
                    break;
                }
                else {  // 相同优先级运算符,左结合计算
                    if (!calculate(&numStack, &opStack)) return 0;
                    printStacks(&opStack, &numStack, currentChar, "相同优先级,计算栈顶");
                }
            }
            else {  // 栈顶优先级高,先计算
                if (!calculate(&numStack, &opStack)) return 0;
                printStacks(&opStack, &numStack, currentChar, "计算并压回结果");
            }
        }
    }

    if (numStack.top != 0) {
        printf("错误:表达式格式无效！\n");
        return 0;
    }
    return numStack.data[0];
}

// 主函数(交互界面)
int main() {
    char expr[MAX_EXPR_LENGTH];
    int result;

    printf("==================== 算术表达式计算器 ====================\n");
    printf("支持: + - * / (整数运算), 输入'q'退出\n");

    while (1) {
        printf("\n请输入表达式: ");
        fgets(expr, MAX_EXPR_LENGTH, stdin);
        expr[strcspn(expr, "\n")] = '\0';  // 去除换行符

        if (expr[0] == 'q' || expr[0] == 'Q') {
            printf("程序退出！\n");
            break;
        }

        if (strlen(expr) == 0) {
            printf("表达式不能为空！\n");
            continue;
        }

        printf("\n---------------------- 运算过程 ----------------------\n");
        result = evaluateExpression(expr);
        printf("------------------------------------------------------\n");
        printf("表达式 %s 的结果为: %d\n", expr, result);
    }

    return 0;
}