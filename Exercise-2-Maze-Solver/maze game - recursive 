#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 20

char maze[MAX][MAX];
int visited[MAX][MAX];
int rows, cols;
int startX, startY;
int display = 0;
int moves = 0;
int backtracks = 0;
int pathX[MAX * MAX];
int pathY[MAX * MAX];
int length = 0;
clock_t begin;

void resetVisited(void) {
    int i, j;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            visited[i][j] = 0;
}

void readSize(void) {
    printf("Number of rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows < 1 || rows > MAX || cols < 1 || cols > MAX) {
        printf("Wrong size\n");
        exit(1);
    }
}

void readCells(void) {
    int i, j;
    printf("Enter the maze (S, E, 0, 1):\n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (scanf(" %c", &maze[i][j]) != 1 || strchr("SE01", maze[i][j]) == NULL) {
                printf("Wrong cell\n");
                exit(1);
            }
        }
    }
}

int countCells(char c) {
    int i, j, count = 0;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            if (maze[i][j] == c)
                count++;
    return count;
}

void findStart(void) {
    int i, j;
    if (countCells('S') != 1 || countCells('E') != 1) {
        printf("The maze needs one S and one E\n");
        exit(1);
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (maze[i][j] == 'S') {
                startX = i;
                startY = j;
            }
        }
    }
}

void readMaze(void) {
    readSize();
    readCells();
    findStart();
}

void loadExample(void) {
    int i, j;
    char example[4][5] = {"S010", "1010", "0000", "111E"};
    rows = 4;
    cols = 4;
    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            maze[i][j] = example[i][j];
    findStart();
}

void drawBorder(void) {
    int j;
    printf("+");
    for (j = 0; j < cols; j++)
        printf("---+");
    printf("\n");
}

void drawCell(char c) {
    if (c == '1')
        printf("###|");
    else if (c == '0')
        printf("   |");
    else
        printf(" %c |", c);
}

void showMaze(void) {
    int i, j;
    printf("\n");
    drawBorder();
    for (i = 0; i < rows; i++) {
        printf("|");
        for (j = 0; j < cols; j++)
            drawCell(maze[i][j]);
        printf("\n");
        drawBorder();
    }
}

void addToPath(int x, int y) {
    pathX[length] = x;
    pathY[length] = y;
    length++;
}

void removeFromPath(void) {
    length--;
}

void printPath(void) {
    int i;
    printf("Path: ");
    for (i = 0; i < length; i++)
        printf("(%d,%d) -> ", pathX[i], pathY[i]);
    printf("Exit\n");
    printf("Path length: %d\n", length);
}

void printStatistics(void) {
    printf("Moves: %d\n", moves);
    printf("Backtracks: %d\n", backtracks);
}

int isValid(int x, int y) {
    if (x < 0 || x >= rows || y < 0 || y >= cols)
        return 0;
    if (maze[x][y] == '1' || visited[x][y] == 1)
        return 0;
    return 1;
}

int solve(int x, int y) {
    if (!isValid(x, y))
        return 0;
    if (maze[x][y] == 'E')
        return 1;

    visited[x][y] = 1;
    if (maze[x][y] == '0')
        maze[x][y] = '*';

    addToPath(x, y);
    moves++;
    printf("Move %d: cell (%d, %d)\n", moves, x, y);
    if (display)
        showMaze();

    if (solve(x - 1, y)) return 1;
    if (solve(x + 1, y)) return 1;
    if (solve(x, y - 1)) return 1;
    if (solve(x, y + 1)) return 1;

    if (maze[x][y] == '*')
        maze[x][y] = '0';
    removeFromPath();
    backtracks++;
    printf("Backtrack from (%d, %d)\n", x, y);
    if (display)
        showMaze();
    return 0;
}

void startSolving(void) {
    resetVisited();
    moves = 0;
    backtracks = 0;
    length = 0;
    showMaze();
    if (solve(startX, startY)) {
        printf("\nPath found:\n");
        showMaze();
        printPath();
    } else {
        printf("\nNo path found\n");
    }
    printStatistics();
}

void solveUserMaze(void) {
    readMaze();
    startSolving();
}

void solveExample(void) {
    loadExample();
    startSolving();
}

void checkTime(void) {
    double t = (double)(clock() - begin) / CLOCKS_PER_SEC;
    if (t > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(1);
    }
}

int search(int x, int y) {
    if (!isValid(x, y))
        return 0;
    if (maze[x][y] == 'E')
        return 1;
    visited[x][y] = 1;
    return search(x - 1, y) || search(x + 1, y) ||
           search(x, y - 1) || search(x, y + 1);
}

void createMaze(int n) {
    int i, j;
    rows = n;
    cols = n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i % 2 == 1 && i < n - 1)
                maze[i][j] = '1';
            else
                maze[i][j] = '0';
        }
        if (i % 4 == 1)
            maze[i][n - 1] = '0';
        if (i % 4 == 3)
            maze[i][0] = '0';
    }
    maze[0][0] = 'S';
    maze[n - 1][n - 1] = 'E';
}

void performance(void) {
    int n, i, found;
    clock_t start;
    double time;

    begin = clock();
    printf("\nSize\tPath\tTime (seconds)\n");
    for (n = 3; n <= 11; n++) {
        createMaze(n);
        start = clock();
        for (i = 0; i < 10000; i++) {
            resetVisited();
            found = search(0, 0);
            checkTime();
        }
        time = (double)(clock() - start) / CLOCKS_PER_SEC / 10000;
        printf("%dx%d\t%s\t%.9f\n", n, n, found ? "yes" : "no", time);
    }
}

void toggleDisplay(void) {
    display = !display;
}

void printMenu(void) {
    printf("\n===== MAZE SOLVER =====\n");
    printf("1. Solve a maze\n");
    printf("2. Solve the example maze\n");
    printf("3. Display ON/OFF (%s)\n", display ? "ON" : "OFF");
    printf("4. Execution time\n");
    printf("0. Exit\n");
    printf("Choice: ");
}

void doChoice(int choice) {
    switch (choice) {
        case 1: solveUserMaze(); break;
        case 2: solveExample(); break;
        case 3: toggleDisplay(); break;
        case 4: performance(); break;
        case 0: break;
        default: printf("Wrong choice\n");
    }
}

int main(int argc, char *argv[]) {
    int choice;

    if (argc > 1 && strcmp(argv[1], "--display") == 0)
        display = 1;

    do {
        printMenu();
        if (scanf("%d", &choice) != 1)
            break;
        doChoice(choice);
    } while (choice != 0);

    return 0;
}
