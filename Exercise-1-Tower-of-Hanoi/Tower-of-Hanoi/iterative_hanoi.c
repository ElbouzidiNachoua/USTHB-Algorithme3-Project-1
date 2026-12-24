#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_DISKS 30
#define BUFFER_SIZE 100
#ifndef TIME_LIMIT_SECONDS
#define TIME_LIMIT_SECONDS 600.0
#endif

long long iterative_hanoi(int n, char names[3]);
int read_number_of_disks(void);
int ask_yes_no(const char *question);
void run_benchmark(void);
void check_time_limit(void);
int verbose = 1;
int display_on = 0;
clock_t program_start;

int main(void)
{

    int n;
    long long total_moves;
    char names[3] = {'A', 'B', 'C'};
    clock_t start, end;
    double time_taken;

    program_start = clock();

    n = read_number_of_disks();
    if (n == 0)
    {
        return 1;
    }
    display_on = ask_yes_no("do you want to show the rods after each move? (y/n):");
    printf("\n");
    start = clock();
    total_moves = iterative_hanoi(n, names);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\ntotal moves: %lld\n", total_moves);
    printf("execution time: %.6f seconds\n", time_taken);
    if (ask_yes_no("\ndo you want to run the performance test for n=3 to 11? (y/n):"))
    {
        run_benchmark();
    }
    system("pause");
    return 0;
}

// visualizaion part
void print_chars(char c, int count)
{
    int i;
    for (i = 0; i < count; i++)
    {
        putchar(c);
    }
}

void display_state(int n, int peg[3][MAX_DISKS], int top[3], char names[3])
{
    int level, p, size;
    for (level = n - 1; level >= 0; level--)
    {
        for (p = 0; p < 3; p++)
        {
            if (level < top[p])
            {
                size = peg[p][level];
                print_chars(' ', n - size);
                print_chars('=', 2 * size - 1);
                print_chars(' ', n - size);
            }
            else
            {
                print_chars(' ', n - 1);
                putchar('|');
                print_chars(' ', n - 1);
            }
            printf("   ");
        }
        printf("\n");
    }
    for (p = 0; p < 3; p++)
    {
        print_chars('-', 2 * n - 1);
        printf("   ");
    }
    printf("\n");
    for (p = 0; p < 3; p++)
    {
        print_chars(' ', n - 1);
        putchar(names[p]);
        print_chars(' ', n - 1);
        printf("   ");
    }
    printf("\n\n");
}

static void move_disk(int n, int peg[3][MAX_DISKS], int top[3], int from, int to, char names[3])
{
    int disk = peg[from][--top[from]];
    peg[to][top[to]++] = disk;

    if (verbose)
    {
        printf("move disk %d from %c to %c\n", disk, names[from], names[to]);
    }
    if (display_on)
    {
        display_state(n, peg, top, names);
    }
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
    if (display_on)
    {
        display_state(n, peg, top, names);
    }
    step = (n % 2 == 1) ? 2 : 1;
    for (move = 1; move <= total; move++)
    {
        if (move % 1024 == 0)
        {
            check_time_limit();
        }
        if (move % 2 == 1)
        {
            int next = (smallest_peg + step) % 3;
            move_disk(n, peg, top, smallest_peg, next, names);
            smallest_peg = next;
        }
        else
        {
            a = (smallest_peg + 1) % 3;
            b = (smallest_peg + 2) % 3;
            if (top[a] == 0)
            {
                move_disk(n, peg, top, b, a, names);
            }
            else if (top[b] == 0)
            {
                move_disk(n, peg, top, a, b, names);
            }
            else if (peg[a][top[a] - 1] < peg[b][top[b] - 1])
            {
                move_disk(n, peg, top, a, b, names);
            }
            else
            {
                move_disk(n, peg, top, b, a, names);
            }
        }
    }
    return total;
}

// time execution
void check_time_limit(void)
{
    double elapsed = (double)(clock() - program_start) / CLOCKS_PER_SEC;
    if (elapsed > TIME_LIMIT_SECONDS)
    {
        printf("execution time exceeded 10 minutes. terminating program\n");
        exit(1);
    }
}
// the part where we compare the time taken for different values of n=3 to 11
void run_benchmark(void)
{
    char names[3] = {'A', 'B', 'C'};
    int n;
    long long moves, repeats, r;
    clock_t start, end;
    double time_taken;
    verbose = 0;
    display_on = 0;

    printf("\n");
    for (n = 3; n <= 11; n++)
    {
        moves = (1LL << n) - 1;
        repeats = 20000000 / moves;
        start = clock();
        for (r = 0; r < repeats; r++)
        {
            iterative_hanoi(n, names);
        }
        end = clock();
        time_taken = (double)(end - start) / CLOCKS_PER_SEC / (double)repeats;
        printf("n = %-2d, moves = %5lld, execution time: %.9f seconds\n", n, moves, time_taken);
        check_time_limit();
    }
}
int ask_yes_no(const char *question)
{
    char line[BUFFER_SIZE];
    printf("%s", question);
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return 0;
    }
    return (line[0] == 'y' || line[0] == 'Y');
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