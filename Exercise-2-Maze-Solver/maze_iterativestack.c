#include <stdio.h>
#define MAX 100

typedef struct { int r, c; } Cell;

void printStep(char maze[MAX][MAX], int rows, int cols, int r, int c, int step) {
    printf("\nStep %d (%d, %d):\n", step, r, c);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%c ", (i == r && j == c) ? 'X' : maze[i][j]);
        printf("\n");
    }
}

int solveMaze(char maze[MAX][MAX], int rows, int cols,
              int sr, int sc, int er, int ec, Cell stack[MAX * MAX]) {
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int visited[MAX][MAX] = {0}, top = 0, step = 1;
    stack[0] = (Cell){sr, sc};
    visited[sr][sc] = 1;

    while (top >= 0) {
        int r = stack[top].r, c = stack[top].c, moved = 0;
        printStep(maze, rows, cols, r, c, step++);
        if (r == er && c == ec) return top + 1;

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze[nr][nc] != '1' && !visited[nr][nc]) {
                visited[nr][nc] = 1;
                stack[++top] = (Cell){nr, nc};
                moved = 1;
                break;
            }
        }
        if (!moved) top--;
    }
    return 0;
}

void displayPath(char maze[MAX][MAX], int rows, int cols, Cell stack[MAX * MAX], int len) {
    for (int i = 0; i < len; i++)
        if (maze[stack[i].r][stack[i].c] == '0')
            maze[stack[i].r][stack[i].c] = '*';

    printf("\nMaze with path:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%c ", maze[i][j]);
        printf("\n");
    }

    printf("\nPath coordinates:\n");
    for (int i = 0; i < len; i++)
        printf("(%d, %d)%s", stack[i].r, stack[i].c, i < len - 1 ? " -> " : "\n");
}

int main(void) {
    char maze[MAX][MAX];
    Cell stack[MAX * MAX];
    int rows, cols, sr = -1, sc = -1, er = -1, ec = -1;

    printf("Enter number of rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || rows > MAX || cols <= 0 || cols > MAX)
        return printf("Invalid maze dimensions.\n"), 1;

    printf("Enter the maze (%d x %d) using S, E, 0, 1:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf(" %c", &maze[i][j]) != 1)
                return printf("Invalid maze input.\n"), 1;
            if (maze[i][j] == 'S') { sr = i; sc = j; }
            else if (maze[i][j] == 'E') { er = i; ec = j; }
            else if (maze[i][j] != '0' && maze[i][j] != '1')
                return printf("Invalid cell '%c' at (%d, %d).\n", maze[i][j], i, j), 1;
        }
    }

    if (sr == -1 || er == -1)
        return printf("Maze must contain both a start (S) and an exit (E).\n"), 1;

    int len = solveMaze(maze, rows, cols, sr, sc, er, ec, stack);
    if (len > 0) {
        printf("\nPath exists!\n");
        displayPath(maze, rows, cols, stack, len);
    } else {
        printf("\nNo path exists.\n");
    }
    return 0;
}
