#include <stdio.h>
#include <stdlib.h>
#include <math.h>


typedef struct PolyNode {
    int coef;   // 系数
    int exp;    // 指数
    struct PolyNode *next; // 指针
} PolyNode, *Polynomial;


//创建新节点
PolyNode* createNode(int coef, int exp) {
    PolyNode *node = (PolyNode*)malloc(sizeof(PolyNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    node->coef = coef;
    node->exp = exp;
    node->next = NULL;
    return node;
}

// 计算多项式项数（用于输出）
int getPolyLength(Polynomial poly) {
    int len = 0;
    while (poly != NULL) {
        len++;
        poly = poly->next;
    }
    return len;
}

//核心功能 
// 1. 输入并建立多项式（按指数降序存储，自动合并同类项）
void createPoly(Polynomial *head) {
    *head = NULL;
    int coef, exp;
    char flag = 'y'; // 初始化为继续输入

    printf("请按「系数 指数」格式输入多项式项（输入系数为0时直接结束 或者 手动选择结束）：\n");
    while (flag == 'y' || flag == 'Y') {
        printf("输入项（系数 指数）：");
        scanf("%d %d", &coef, &exp);
        
        // 系数为0时直接终止输入
        if (coef == 0) break;

        PolyNode *newNode = createNode(coef, exp);
        PolyNode *p = *head;
        PolyNode *prev = NULL;

        // 查找插入位置并合并同类项（
        while (p != NULL) {
            if (p->exp == exp) {
                p->coef += coef;
                if (p->coef == 0) {
                    if (prev == NULL) {
                        *head = p->next;
                    } else {
                        prev->next = p->next;
                    }
                    free(p);
                }
                free(newNode);
                goto nextInput;
            } else if (p->exp < exp) {
                break;
            }
            prev = p;
            p = p->next;
        }

        // 插入新节点（
        newNode->next = p;
        if (prev == NULL) {
            *head = newNode;
        } else {
            prev->next = newNode;
        }

nextInput:
        // 询问是否继续输入（若选择"n"则终止循环）
        printf("是否继续输入项？(y/n)：");
        getchar();
        scanf("%c", &flag);
    }

    // 空式子处理
    if (*head == NULL) {
        *head = createNode(0, 0);
    }
    printf("多项式建立完成！\n\n");
}
// 2. 输出多项式（格式：项数 系数1 指数1 系数2 指数2 ...）
void printPoly(Polynomial poly) {
    if (poly == NULL) {
        printf("多项式为空！\n");
        return;
    }

    int len = getPolyLength(poly);
    printf("多项式（项数+系数+指数）：%d ", len);

    PolyNode *p = poly;
    while (p != NULL) {
        // 跳过系数为0的项（空多项式的占位项除外）
        if (p->coef != 0 || (len == 1 && p->coef == 0)) {
            printf("%d %d ", p->coef, p->exp);
        }
        p = p->next;
    }
    printf("\n");

    // 额外输出人类可读格式
    printf("可读格式：");
    p = poly;
    int isFirst = 1; // 标记是否为第一项（避免开头的+号）
    while (p != NULL) {
        if (p->coef == 0) {
            p = p->next;
            continue;
        }

        // 处理符号
        if (isFirst) {
            if (p->coef < 0) printf("-");
        } else {
            if (p->coef > 0) printf("+");
            else printf("-");
        }
        // 处理系数（系数为1或-1时，x的项省略系数）
        int absCoef = abs(p->coef);
        if (absCoef != 1 || p->exp == 0) {
            printf("%d", absCoef);
        }
        // 处理指数
        if (p->exp > 0) {
            printf("x");
            if (p->exp > 1) {
                printf("^%d", p->exp);
            }
        }

        isFirst = 0;
        p = p->next;
    }
    // 空多项式处理
    if (isFirst) printf("0");
    printf("\n\n");
}

// 3. 多项式相加（返回 C = A + B）
Polynomial addPoly(Polynomial A, Polynomial B) {
    Polynomial C = NULL; // 结果多项式头指针
    PolyNode *pA = A, *pB = B, *pC = NULL; // 遍历指针

    while (pA != NULL && pB != NULL) {
        if (pA->exp == pB->exp) { // 同类项：系数相加
            int sumCoef = pA->coef + pB->coef;
            if (sumCoef != 0) { // 系数不为0则添加到结果
                PolyNode *newNode = createNode(sumCoef, pA->exp);
                if (C == NULL) { // 结果多项式为空
                    C = newNode;
                    pC = C;
                } else {
                    pC->next = newNode;
                    pC = pC->next;
                }
            }
            // 移动指针
            pA = pA->next;
            pB = pB->next;
        } else if (pA->exp > pB->exp) { // A的项指数更大，加入结果
            PolyNode *newNode = createNode(pA->coef, pA->exp);
            if (C == NULL) {
                C = newNode;
                pC = C;
            } else {
                pC->next = newNode;
                pC = pC->next;
            }
            pA = pA->next;
        } else { // B的项指数更大，加入结果
            PolyNode *newNode = createNode(pB->coef, pB->exp);
            if (C == NULL) {
                C = newNode;
                pC = C;
            } else {
                pC->next = newNode;
                pC = pC->next;
            }
            pB = pB->next;
        }
    }

    // 处理A的剩余项
    while (pA != NULL) {
        PolyNode *newNode = createNode(pA->coef, pA->exp);
        if (C == NULL) {
            C = newNode;
            pC = C;
        } else {
            pC->next = newNode;
            pC = pC->next;
        }
        pA = pA->next;
    }

    // 处理B的剩余项
    while (pB != NULL) {
        PolyNode *newNode = createNode(pB->coef, pB->exp);
        if (C == NULL) {
            C = newNode;
            pC = C;
        } else {
            pC->next = newNode;
            pC = pC->next;
        }
        pB = pB->next;
    }

    // 空结果处理
    if (C == NULL) {
        C = createNode(0, 0);
    }
    return C;
}

// 4. 多项式相减（返回 C = A - B，本质是 A + (-B)）
Polynomial subPoly(Polynomial A, Polynomial B) {
    // 先创建 B 的负多项式（所有系数取反）
    Polynomial negB = NULL;
    PolyNode *pB = B, *pNegB = NULL;

    while (pB != NULL) {
        PolyNode *newNode = createNode(-pB->coef, pB->exp);
        if (negB == NULL) {
            negB = newNode;
            pNegB = negB;
        } else {
            pNegB->next = newNode;
            pNegB = pNegB->next;
        }
        pB = pB->next;
    }

    // 调用加法函数计算 A + (-B)
    Polynomial C = addPoly(A, negB);

    // 释放负多项式内存
    PolyNode *temp = negB;
    while (temp != NULL) {
        negB = negB->next;
        free(temp);
        temp = negB;
    }

    return C;
}

// 5. 多项式相乘（返回 C = A * B）
Polynomial mulPoly(Polynomial A, Polynomial B) {
    if (A == NULL || B == NULL) { // 空多项式相乘
        return createNode(0, 0);
    }

    Polynomial C = NULL; // 结果多项式
    PolyNode *pA = A;

    // 遍历A的每一项，与B的每一项相乘
    while (pA != NULL) {
        if (pA->coef == 0) { // 跳过系数为0的项
            pA = pA->next;
            continue;
        }

        PolyNode *pB = B;
        Polynomial temp = NULL; // 存储当前A项与B所有项的乘积
        PolyNode *pTemp = NULL;

        while (pB != NULL) {
            if (pB->coef == 0) { // 跳过系数为0的项
                pB = pB->next;
                continue;
            }

            // 计算乘积项：系数=A系数*B系数，指数=A指数+B指数
            int mulCoef = pA->coef * pB->coef;
            int mulExp = pA->exp + pB->exp;
            PolyNode *newNode = createNode(mulCoef, mulExp);

            // 将乘积项加入temp（按指数降序，合并同类项）
            PolyNode *p = temp;
            PolyNode *prev = NULL;
            while (p != NULL) {
                if (p->exp == mulExp) { // 同类项合并
                    p->coef += mulCoef;
                    if (p->coef == 0) { // 合并后系数为0则删除
                        if (prev == NULL) {
                            temp = p->next;
                        } else {
                            prev->next = p->next;
                        }
                        free(p);
                    }
                    free(newNode);
                    goto nextMul;
                } else if (p->exp < mulExp) {
                    break;
                }
                prev = p;
                p = p->next;
            }

            // 插入新节点
            newNode->next = p;
            if (prev == NULL) {
                temp = newNode;
            } else {
                prev->next = newNode;
            }

nextMul:
            pB = pB->next;
        }

        // 将temp合并到结果C中（调用加法）
        Polynomial tempC = C;
        C = addPoly(C, temp);

        // 释放temp内存
        while (temp != NULL) {
            pTemp = temp;
            temp = temp->next;
            free(pTemp);
        }

        // 释放tempC内存（原C的旧数据）
        if (tempC != NULL) {
            while (tempC != NULL) {
                PolyNode *t = tempC;
                tempC = tempC->next;
                free(t);
            }
        }

        pA = pA->next;
    }

    // 空结果处理
    if (C == NULL) {
        C = createNode(0, 0);
    }
    return C;
}

// 6. 计算多项式在x处的值
double calcPolyValue(Polynomial poly, double x) {
    double result = 0.0;
    PolyNode *p = poly;

    while (p != NULL) {
        if (p->coef == 0) {
            p = p->next;
            continue;
        }
        // 计算：系数 * (x^指数)，累加至结果
        result += p->coef * pow(x, p->exp);
        p = p->next;
    }

    return result;
}

// 7. 求多项式的导函数
Polynomial diffPoly(Polynomial poly) {
    Polynomial diff = NULL; // 导函数多项式
    PolyNode *p = poly, *pDiff = NULL;

    while (p != NULL) {
        if (p->coef == 0) { // 跳过系数为0的项
            p = p->next;
            continue;
        }

        // 求导公式：(a*x^n)' = a*n*x^(n-1)
        if (p->exp == 0) { // 常数项导数为0，跳过
            p = p->next;
            continue;
        }

        int diffCoef = p->coef * p->exp;
        int diffExp = p->exp - 1;
        PolyNode *newNode = createNode(diffCoef, diffExp);

        // 加入导函数多项式（按指数降序，无需合并同类项，原多项式已降序且无同类项）
        if (diff == NULL) {
            diff = newNode;
            pDiff = diff;
        } else {
            pDiff->next = newNode;
            pDiff = pDiff->next;
        }

        p = p->next;
    }

    // 空导数处理（如原多项式是常数项）
    if (diff == NULL) {
        diff = createNode(0, 0);
    }
    return diff;
}

// 8. 释放多项式内存（避免内存泄漏）
void freePoly(Polynomial *poly) {
    PolyNode *temp;
    while (*poly != NULL) {
        temp = *poly;
        *poly = (*poly)->next;
        free(temp);
    }
    *poly = NULL;
}

//界面主函数 
int main() {
    Polynomial A = NULL, B = NULL, C = NULL;
    int choice;

    printf("==================== 一元稀疏多项式计算器 ====================\n");
    while (1) {
        printf("请选择功能：\n");
        printf("1. 建立多项式 A\n");
        printf("2. 建立多项式 B\n");
        printf("3. 输出多项式 A / B\n");
        printf("4. 计算 A + B\n");
        printf("5. 计算 A - B\n");
        printf("6. 计算 A * B\n");
        printf("7. 计算多项式在指定x处的值\n");
        printf("8. 求多项式的导函数\n");
        printf("9. 退出程序\n");
        printf("请输入选择（1~9）：");
        scanf("%d", &choice);
        printf("------------------------------------------------------------\n");

        switch (choice) {
            case 1: // 建立多项式A
                freePoly(&A); // 先释放旧数据
                createPoly(&A);
                break;

            case 2: // 建立多项式B
                freePoly(&B); // 先释放旧数据
                createPoly(&B);
                break;

            case 3: // 输出A/B
                printf("【多项式 A】\n");
                printPoly(A);
                printf("【多项式 B】\n");
                printPoly(B);
                break;

            case 4: // A + B
                if (A == NULL || B == NULL) {
                    printf("请先建立多项式 A 和 B！\n\n");
                    break;
                }
                freePoly(&C); // 释放旧结果
                C = addPoly(A, B);
                printf("A + B 的结果：\n");
                printPoly(C);
                break;

            case 5: // A - B
                if (A == NULL || B == NULL) {
                    printf("请先建立多项式 A 和 B！\n\n");
                    break;
                }
                freePoly(&C);
                C = subPoly(A, B);
                printf("A - B 的结果：\n");
                printPoly(C);
                break;

            case 6: // A * B
                if (A == NULL || B == NULL) {
                    printf("请先建立多项式 A 和 B！\n\n");
                    break;
                }
                freePoly(&C);
                C = mulPoly(A, B);
                printf("A * B 的结果：\n");
                printPoly(C);
                break;

            case 7: // 计算点值
                int polyChoice;
                double x, value;
                printf("请选择要计算的多项式：1. A  2. B  3. 上次运算结果 C\n");
                printf("输入选择（1-3）：");
                scanf("%d", &polyChoice);

                printf("请输入 x 的值（可输入小数）：");
                scanf("%lf", &x);

                switch (polyChoice) {
                    case 1:
                        if (A == NULL) { printf("多项式 A 未建立！\n\n"); break; }
                        value = calcPolyValue(A, x);
                        printf("多项式 A 在 x=%.2f 处的值为：%.2f\n\n", x, value);
                        break;
                    case 2:
                        if (B == NULL) { printf("多项式 B 未建立！\n\n"); break; }
                        value = calcPolyValue(B, x);
                        printf("多项式 B 在 x=%.2f 处的值为：%.2f\n\n", x, value);
                        break;
                    case 3:
                        if (C == NULL) { printf("无上次运算结果！\n\n"); break; }
                        value = calcPolyValue(C, x);
                        printf("多项式 C 在 x=%.2f 处的值为：%.2f\n\n", x, value);
                        break;
                    default:
                        printf("输入错误！\n\n");
                }
                break;

            case 8: // 求导函数
                int diffChoice;
                Polynomial diff;
                printf("请选择要求导的多项式：1. A  2. B  3. 上次运算结果 C\n");
                printf("输入选择（1-3）：");
                scanf("%d", &diffChoice);

                switch (diffChoice) {
                    case 1:
                        if (A == NULL) { printf("多项式 A 未建立！\n\n"); break; }
                        diff = diffPoly(A);
                        printf("多项式 A 的导函数：\n");
                        printPoly(diff);
                        freePoly(&diff);
                        break;
                    case 2:
                        if (B == NULL) { printf("多项式 B 未建立！\n\n"); break; }
                        diff = diffPoly(B);
                        printf("多项式 B 的导函数：\n");
                        printPoly(diff);
                        freePoly(&diff);
                        break;
                    case 3:
                        if (C == NULL) { printf("无上次运算结果！\n\n"); break; }
                        diff = diffPoly(C);
                        printf("多项式 C 的导函数：\n");
                        printPoly(diff);
                        freePoly(&diff);
                        break;
                    default:
                        printf("输入错误！\n\n");
                }
                break;

            case 9: // 退出程序
                freePoly(&A);
                freePoly(&B);
                freePoly(&C);
                printf("程序已退出！\n");
                return 0;

            default:
                printf("输入错误，请重新选择（1~9）！\n\n");
        }
    }
}
