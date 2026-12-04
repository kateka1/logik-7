#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

/* --- СТРУКТУРА ДЛЯ СПИСКА СМЕЖНОСТИ --- */
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

/* --- САМОДЕЛЬНЫЙ СТЕК НА ОДНОСВЯЗНОМ СПИСКЕ (КАК В ЛАБЕ №3) --- */
struct stack_node {
    int inf;                    // номер вершины
    struct stack_node* next;    // ссылка на следующий элемент
};

struct stack_node* stack_head = NULL;

// Добавление в вершину стека (Push)
void stack_push(int v) {
    struct stack_node* p = (struct stack_node*)malloc(sizeof(struct stack_node));
    if (p == NULL) {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }
    p->inf = v;
    p->next = stack_head;
    stack_head = p;
}

// Извлечение из вершины стека (Pop)
int stack_pop(void) {
    if (stack_head == NULL) {
        return -1;
    }
    struct stack_node* temp = stack_head;
    int v = temp->inf;
    stack_head = stack_head->next;
    free(temp);
    return v;
}

/* --- ФУНКЦИИ ДЛЯ РАБОТЫ С ГРАФОМ --- */

// Добавление вершины в начало списка смежности
Node* addNode(Node* head, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }
    newNode->vertex = v;
    newNode->next = head;
    return newNode;
}

// 1. Рекурсивный обход в глубину (матрица смежности)
void DFS_matrix(int v, int** G, int* NUM, int n, int showPrint) {
    NUM[v] = 1;
    if (showPrint) printf("%d ", v + 1);

    for (int i = 0; i < n; i++) {
        if (G[v][i] == 1 && NUM[i] == 0) {
            DFS_matrix(i, G, NUM, n, showPrint);
        }
    }
}

// 2. Рекурсивный обход в глубину (списки смежности)
void DFS_list(int v, Node** adjList, int* NUM, int showPrint) {
    NUM[v] = 1;
    if (showPrint) printf("%d ", v + 1);

    Node* temp = adjList[v];
    while (temp != NULL) {
        int nextV = temp->vertex;
        if (NUM[nextV] == 0) {
            DFS_list(nextV, adjList, NUM, showPrint);
        }
        temp = temp->next;
    }
}

// 3. Нерекурсивный обход в глубину (матрица смежности, через стек)
void DFS_matrix_iterative(int startV, int** G, int* NUM, int n, int showPrint) {
    stack_push(startV);

    while (stack_head != NULL) {
        int v = stack_pop();

        if (NUM[v] == 0) {
            NUM[v] = 1;
            if (showPrint) printf("%d ", v + 1);

            for (int i = n - 1; i >= 0; i--) {
                if (G[v][i] == 1 && NUM[i] == 0) {
                    stack_push(i);
                }
            }
        }
    }
}

// 4. Нерекурсивный обход в глубину (списки смежности, через стек)
void DFS_list_iterative(int startV, Node** adjList, int* NUM, int n, int showPrint) {
    int* tempArr = (int*)malloc(n * sizeof(int));
    if (tempArr == NULL) {
        printf("Ошибка при распределении памяти\n");
        exit(1);
    }

    stack_push(startV);

    while (stack_head != NULL) {
        int v = stack_pop();

        if (NUM[v] == 0) {
            NUM[v] = 1;
            if (showPrint) printf("%d ", v + 1);

            int count = 0;
            Node* curr = adjList[v];
            while (curr != NULL) {
                if (NUM[curr->vertex] == 0) {
                    tempArr[count++] = curr->vertex;
                }
                curr = curr->next;
            }

            for (int i = count - 1; i >= 0; i--) {
                stack_push(tempArr[i]);
            }
        }
    }

    free(tempArr);
}

// Обнуление массива посещённых вершин
void resetVisited(int* NUM, int n) {
    for (int i = 0; i < n; i++) {
        NUM[i] = 0;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int n, start;
    printf("Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка: введите положительное число.\n");
        return 1;
    }

    printf("Введите начальную вершину для обхода (от 1 до %d): ", n);
    if (scanf("%d", &start) != 1 || start < 1 || start > n) {
        printf("Некорректный номер вершины, обход начнётся с 1.\n");
        start = 1;
    }
    start--; // Переводим в индекс с 0

    // --- Генерация матрицы смежности ---
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        G[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            G[i][j] = rand() % 2;
            G[j][i] = G[i][j];
        }
    }

    // --- Построение списков смежности из матрицы G ---
    Node** adjList = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) {
        adjList[i] = NULL;
        for (int j = n - 1; j >= 0; j--) {
            if (G[i][j] == 1) {
                adjList[i] = addNode(adjList[i], j);
            }
        }
    }

    int* NUM = (int*)malloc(n * sizeof(int));

    // Печатаем граф и порядок вершин только если граф небольшой (до 20 вершин)
    if (n <= 20) {
        printf("\nМатрица смежности графа G:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%d ", G[i][j]);
            }
            printf("\n");
        }

        printf("\nСписки смежности графа G:\n");
        for (int i = 0; i < n; i++) {
            printf("%d: ", i + 1);
            Node* temp = adjList[i];
            while (temp != NULL) {
                printf("%d ", temp->vertex + 1);
                temp = temp->next;
            }
            printf("\n");
        }

        resetVisited(NUM, n);
        printf("\nОбход в глубину (матрица, рекурсия):       ");
        DFS_matrix(start, G, NUM, n, 1);
        for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_matrix(i, G, NUM, n, 1);
        printf("\n");

        resetVisited(NUM, n);
        printf("Обход в глубину (списки, рекурсия):        ");
        DFS_list(start, adjList, NUM, 1);
        for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_list(i, adjList, NUM, 1);
        printf("\n");

        resetVisited(NUM, n);
        printf("Обход в глубину (матрица, без рекурсии):   ");
        DFS_matrix_iterative(start, G, NUM, n, 1);
        for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_matrix_iterative(i, G, NUM, n, 1);
        printf("\n");

        resetVisited(NUM, n);
        printf("Обход в глубину (списки, без рекурсии):    ");
        DFS_list_iterative(start, adjList, NUM, n, 1);
        for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_list_iterative(i, adjList, NUM, n, 1);
        printf("\n");
    }
    else {
        printf("\nГраф большой (%d вершин), вывод матрицы и порядка вершин пропущен.\n", n);
    }

    // --- ЗАМЕРЫ ВРЕМЕНИ ПРОХОЖДЕНИЯ (БЕЗ ВЫВОДА В КОНСОЛЬ) ---
    LARGE_INTEGER freq, t1, t2;
    QueryPerformanceFrequency(&freq);
    double time_mat_rec, time_list_rec, time_mat_iter, time_list_iter;

    // 1. Матрица (рекурсия)
    resetVisited(NUM, n);
    QueryPerformanceCounter(&t1);
    DFS_matrix(start, G, NUM, n, 0);
    for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_matrix(i, G, NUM, n, 0);
    QueryPerformanceCounter(&t2);
    time_mat_rec = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / freq.QuadPart;

    // 2. Списки смежности (рекурсия)
    resetVisited(NUM, n);
    QueryPerformanceCounter(&t1);
    DFS_list(start, adjList, NUM, 0);
    for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_list(i, adjList, NUM, 0);
    QueryPerformanceCounter(&t2);
    time_list_rec = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / freq.QuadPart;

    // 3. Матрица (без рекурсии, стек)
    resetVisited(NUM, n);
    QueryPerformanceCounter(&t1);
    DFS_matrix_iterative(start, G, NUM, n, 0);
    for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_matrix_iterative(i, G, NUM, n, 0);
    QueryPerformanceCounter(&t2);
    time_mat_iter = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / freq.QuadPart;

    // 4. Списки смежности (без рекурсии, стек)
    resetVisited(NUM, n);
    QueryPerformanceCounter(&t1);
    DFS_list_iterative(start, adjList, NUM, n, 0);
    for (int i = 0; i < n; i++) if (NUM[i] == 0) DFS_list_iterative(i, adjList, NUM, n, 0);
    QueryPerformanceCounter(&t2);
    time_list_iter = (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / freq.QuadPart;

    printf("\n=========== ВРЕМЯ ОБХОДА ГРАФА (%d вершин) ===========\n", n);
    printf("1. Матрица смежности (рекурсия):       %.4f мс\n", time_mat_rec);
    printf("2. Списки смежности (рекурсия):        %.4f мс\n", time_list_rec);
    printf("3. Матрица смежности (без рекурсии):   %.4f мс\n", time_mat_iter);
    printf("4. Списки смежности (без рекурсии):    %.4f мс\n", time_list_iter);
    printf("======================================================\n");

    // --- Освобождение памяти ---
    for (int i = 0; i < n; i++) {
        free(G[i]);
        Node* temp = adjList[i];
        while (temp != NULL) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(G);
    free(adjList);
    free(NUM);

    return 0;
}