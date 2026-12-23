#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_DISKS 30
#define BUFFER_SIZE 100
#ifndef TIME_LIMIT_SECONDS
#define TIME_LIMIT_SECONDS 600.0
#endif

long long iterative_hanoi(int n, char names[3]);
int read_number_of_disks(void);

int verbose = 1;
int display_on = 0;
clock_t program_start;
unsigned long check_counter = 0;

// visualization part
void dislay_state(int n, int peg[3][MAX_DISKS], int top[3], char names[3])
{
    int level, p, k, size, pad;
    for (level = n - 1; level >= 0; level--)
    {
        for (p = 0; p < 3; p++)
        {
            if (level < top[p])
            {
                size = peg[p][level];
                pad = n - size;
                for (k = 0; k < pad; k++)
                    putchar(' ');
                for (k = 0; k < 2 * size - 1; k++)
                    putchar('=');
                for (k = 0; k < pad; k++)
                    putchar(' ');
            }
            else
            {
                for (k = 0; k < n - 1; k++)
                    putchar(' ');
                putchar('|');
                for (k = 0; k < n - 1; k++)
                    putchar(' ');
            }
            printf("  ");
        }
        putchar('\n');
    }

    for (p = 0; p < 3; p++)
    {
        for (k = 0; k < 2 * 2 - 1; k++)
            putchar('-');
        printf("  ");
    }
    putchar('\n');

    for (p = 0; p < 3; p++)
    {
        for (k = 0; k < n - 1; k++)
            putchar(' ');
        putchar(names[p]);
        for (k = 0; k < n - 1; k++)
            putchar(' ');
        printf("  ");
    }
    printf("\n\n");
}
// time limit
void check_time_limit(void)
{
    double elapsed = (double)(clock() - program_start) / CLOCKS_PER_SEC;
    if (elapsed > TIME_LIMIT_SECONDS)
    {
        printf("execution time exceeded 10 minutes, terninating process\n");
        exit(EXIT_FAILURE);
    }
}
void after_each_move(void)
{
    if ((++check_counter % 1024) == 0)
    {
        check_time_limit();
    }
}
// performance evaluation
void run_benchmark(void)
{
    char names[3] = {'A', 'B', 'C'};
    int n;
    long long moves, repeats, r;
    clock_t t0, t1;
    double us_per_run;
    verbose = 0;
    display_on = 0;
    printf("iterative version\n");
    printf("%-4s %-8s %-10s %-20s\n", "n", "moves", "runs", "time(us/run)");
    for (n = 3; n <= 11; n++)
    {
        moves = (1LL << n) - 1;
        repeats = 20000000LL / moves;
        t0 = clock();
        for (r = 0; r < repeats; r++)
        {
            iterative_hanoi(n, names);
        }
        t1 = clock();
        us_per_run = (double)(t1 - t0) / CLOCKS_PER_SEC / (double)repeats * 1e6;
        printf("%-4d %-8lld %-10lld %-20.3f\n", n, moves, repeats, us_per_run);
    }
}

int main(int argc, char *argv[])
{
    int n, i;
    int benchmark = 0;
    long long total_moves;
    char names[3] = {'A', 'B', 'C'};

    program_start = clock();
    for (i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--display") == 0)
        {
            display_on = 1;
        }
        else if (strcmp(argv[i], "--benchmark") == 0)
        {
            benchmark = 1;
        }
        else
        {
            printf("unknown option: %s\n", argv[i]);
            printf("usage: %s [--display] [--benchmark]\n", argv[0]);
            return 1;
        }
    }
    if (benchmark)
    {
        run_benchmark();
        return 0;
    }

    n = read_number_of_disks();
    if (n == 0)
    {
        return 1;
    }
    printf("\n");
    total_moves = iterative_hanoi(n, names);
    printf("\nTotal moves: %lld\n", total_moves);
    system("pause");
    return 0;
}

static void move_disk(int peg[3][MAX_DISKS], int top[3], int from, int to, char names[3])
{
    int disk = peg[from][--top[from]];
    peg[to][top[to]++] = disk;

    printf("move disk %d from %c to %c\n", disk, names[from], names[to]);
}

long long iterative_hanoi(int n, char names[3])
{
    int peg[3][MAX_DISKS];
    int top[3] = {0, 0, 0};
    long long total = (1LL << n) - 1;
    long long move;
    int smallest_peg = 0;
    int step;
    int a, b;
    int i;

    for (i = n; i >= 1; i--)
    {
        peg[0][top[0]++] = i;
    }
    step = (n % 2 == 1) ? 2 : 1;
    for (move = 1; move <= total; move++)
    {
        if (move % 2 == 1)
        {
            int next = (smallest_peg + step) % 3;
            move_disk(peg, top, smallest_peg, next, names);
            smallest_peg = next;
        }
        else
        {
            a = (smallest_peg + 1) % 3;
            b = (smallest_peg + 2) % 3;
            if (top[a] == 0)
            {
                move_disk(peg, top, b, a, names);
            }
            else if (top[b] == 0)
            {
                move_disk(peg, top, a, b, names);
            }
            else if (peg[a][top[a] - 1] < peg[b][top[b] - 1])
            {
                move_disk(peg, top, a, b, names);
            }
            else
            {
                move_disk(peg, top, b, a, names);
            }
        }
    }
    return total;
}

int read_number_of_disks(void)
{
    char line[BUFFER_SIZE];
    int n = 0;
    char extra;
    int items_read;

    while (1)
    {
        printf("enter the number of disks please:");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("\n NO INPUT RECEUVED\n");
            return 0;
        }
        items_read = sscanf(line, "%d %c", &n, &extra);
        if (items_read != 1)
        {
            printf("invalid input: please type a whole number, e.g 3\n");
        }
        else if (n < 1)
        {
            printf("invalid input: the number of disks must be positive\n");
        }
        else if (n > MAX_DISKS)
        {
            printf("invalid input: the maximum allowed is %d disks\n", MAX_DISKS);
        }
        else
        {
            return n;
        }
    }
}