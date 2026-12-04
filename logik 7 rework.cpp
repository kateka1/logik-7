#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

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

// Задание 1.2: Рекурсивный обход в глубину (матрица смежности)
void DFS_matrix(int v, int** G, int* NUM, int n) {
    NUM[v] = 1;
    printf("%d ", v + 1);

    for (int i = 0; i < n; i++) {
        if (G[v][i] == 1 && NUM[i] == 0) {
            DFS_matrix(i, G, NUM, n);
        }
    }
}

// Задание 1.3*: Рекурсивный обход в глубину (списки смежности)
void DFS_list(int v, Node** adjList, int* NUM) {
    NUM[v] = 1;
    printf("%d ", v + 1);

    Node* temp = adjList[v];
    while (temp != NULL) {
        int nextV = temp->vertex;
        if (NUM[nextV] == 0) {
            DFS_list(nextV, adjList, NUM);
        }
        temp = temp->next;
    }
}

// Задание 2*: Нерекурсивный обход в глубину (матрица смежности, через стек)
void DFS_matrix_iterative(int startV, int** G, int* NUM, int n) {
    stack_push(startV);

    while (stack_head != NULL) {
        int v = stack_pop();

        if (NUM[v] == 0) {
            NUM[v] = 1;
            printf("%d ", v + 1);

            // Кладём смежные вершины в стек в обратном порядке,
            // чтобы сначала извлекались вершины с меньшими номерами
            for (int i = n - 1; i >= 0; i--) {
                if (G[v][i] == 1 && NUM[i] == 0) {
                    stack_push(i);
                }
            }
        }
    }
}

// Нерекурсивный обход в глубину (списки смежности, через стек)
void DFS_list_iterative(int startV, Node** adjList, int* NUM, int n) {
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
            printf("%d ", v + 1);

            // Собираем непосещённых соседей из списка смежности
            int count = 0;
            Node* curr = adjList[v];
            while (curr != NULL) {
                if (NUM[curr->vertex] == 0) {
                    tempArr[count++] = curr->vertex;
                }
                curr = curr->next;
            }

            // Кладём в стек в обратном порядке для совпадения с рекурсивным обходом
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

    // --- Задание 1.1: Генерация и вывод матрицы смежности ---
    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        G[i][i] = 0; // Без петель
        for (int j = i + 1; j < n; j++) {
            G[i][j] = rand() % 2;
            G[j][i] = G[i][j]; // Граф неориентированный -> матрица симметрична
        }
    }

    printf("\nМатрица смежности графа G:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", G[i][j]);
        }
        printf("\n");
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

    int* NUM = (int*)malloc(n * sizeof(int));

    // --- Задание 1.2: Рекурсивный DFS по матрице ---
    resetVisited(NUM, n);
    printf("\nОбход в глубину (матрица, рекурсия):       ");
    DFS_matrix(start, G, NUM, n);
    for (int i = 0; i < n; i++) {
        if (NUM[i] == 0) {
            DFS_matrix(i, G, NUM, n);
        }
    }
    printf("\n");

    // --- Задание 1.3*: Рекурсивный DFS по спискам смежности ---
    resetVisited(NUM, n);
    printf("Обход в глубину (списки, рекурсия):        ");
    DFS_list(start, adjList, NUM);
    for (int i = 0; i < n; i++) {
        if (NUM[i] == 0) {
            DFS_list(i, adjList, NUM);
        }
    }
    printf("\n");

    // --- Задание 2*: Нерекурсивный DFS по матрице ---
    resetVisited(NUM, n);
    printf("Обход в глубину (матрица, без рекурсии):   ");
    DFS_matrix_iterative(start, G, NUM, n);
    for (int i = 0; i < n; i++) {
        if (NUM[i] == 0) {
            DFS_matrix_iterative(i, G, NUM, n);
        }
    }
    printf("\n");

    // --- Нерекурсивный DFS по спискам смежности ---
    resetVisited(NUM, n);
    printf("Обход в глубину (списки, без рекурсии):    ");
    DFS_list_iterative(start, adjList, NUM, n);
    for (int i = 0; i < n; i++) {
        if (NUM[i] == 0) {
            DFS_list_iterative(i, adjList, NUM, n);
        }
    }
    printf("\n");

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