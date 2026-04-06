#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODE 100
#define MAX 40

typedef struct _node {
    int vertex;
    struct _node *next;
}node;

node *GL[MAX_NODE];

int check[MAX_NODE];

int stack[MAX];
int top;    // index for the top of the stack

/* Function Prototypes */
void visit(int i);
void init_stack();
int is_stack_empty();
int push(int t);
int pop();
void DFS_recur_list(node *a[], int V, int i);
void DFS_adjlist(node *a[], int V);
void nrDFS_adjlist(node *a[], int V);

/* Main Function */
int main(void) {
    int V, E;



    return 0;
}

/* Function Impelmentations */
void visit(int i) {
    pop();
    printf("%d\n", i);
}

void init_stack() {
    printf("Stack Initialized!!!\n");
    top = -1;
}

int is_stack_empty() {
    if (top == -1)
        return 1;
    else
        return 0;
    // return (top < 0);
    // -> �̷��Ե� ���� ����
}

int push(int t) {
    // Stack Overflow
    if (top >= MAX - 1) {
        printf("Stack Overflow!!!\n");
        return -1;
    }

    stack[++top] = t;
    //return t;
}

int pop() {
    // Stack Underflow
    if (top < 0) {
        printf("Stack Underflow!!!\n");
        return -1;
    }

    return stack[top--];
}

void DFS_recur_list(node *a[], int V, int i) {
    node *t;
    check[i] = 1;
    visit(i);
    for (t = a[i]; t != NULL; t = t->next) {
        if (check[t->vertex] == 0)
            DFS_recur_list(a, V, t->vertex);
    }
}

void DFS_adjlist(node *a[], int V) {
    int i;
    for (i = 0; i < V; i++) check[i] = 0;
    for (i = 0; i < V; i++)
        if (check[i] == 0) DFS_recur_list(a, V, i);
}

void nrDFS_adjlist(node *a[], int V) {
    int i;
    node *t;

    init_stack();
    for (i = 0; i < V; i++) check[i] = 0;

    for (i = 0; i < V; i++) {
        if (check[i] == 0) {
            push(i);
            check[i] = 1;

            while (!is_stack_empty()) {
                i = pop();
                visit(i);

                for (t = a[i]; t != NULL; t = t->next) {
                    if (check[t->vertex] == 0) {
                        push(t->vertex);
                        check[t->vertex] = 1;
                    }
                }
            }
        }
    }
}