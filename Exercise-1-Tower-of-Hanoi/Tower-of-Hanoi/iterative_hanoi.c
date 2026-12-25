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
int read_yes_no(const char *question);
void run_benchmark(void);
void check_time_limit(void);
void print_chars(char c, int count);
void display_state(int n, int peg[3][MAX_DISKS], int top[3], char names[3]);
void move_disk(int n, int peg[3][MAX_DISKS], int top[3], int from, int to, char names[3]);

int verbose = 1;
int display_on = 0;

clock_t program_start;

int main(void)
{
    int n;
    int play_again;
    long long total_moves;
    char names[3] = {'A', 'B', 'C'};

    clock_t start, end;
    double time_taken;

    program_start = clock();

    do
    {
        n = read_number_of_disks();

        if (n == 0)
        {
            return 1;
        }

        display_on = read_yes_no(
            "Display rods after each move? (y/n): ");

        printf("\nIterative Tower of Hanoi\n\n");

        start = clock();

        total_moves = iterative_hanoi(n, names);

        end = clock();

        time_taken = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nTotal moves: %lld\n", total_moves);
        printf("Execution time: %.6f seconds\n", time_taken);

        play_again = read_yes_no(
            "\nDo you want to play again? (y/n): ");

        printf("\n");

    } while (play_again);

    run_benchmark();

    return 0;
}

int read_yes_no(const char *prompt)
{
    char line[BUFFER_SIZE];
    char answer;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            return 0;
        }

        if (sscanf(line, " %c", &answer) != 1)
        {
            printf("Invalid input. Please enter y or n.\n");
        }
        else if (answer == 'y' || answer == 'Y')
        {
            return 1;
        }
        else if (answer == 'n' || answer == 'N')
        {
            return 0;
        }
        else
        {
            printf("Invalid input. Please enter y or n.\n");
        }
    }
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

void move_disk(int n, int peg[3][MAX_DISKS], int top[3], int from, int to, char names[3])
{
    int disk = peg[from][--top[from]];

    peg[to][top[to]++] = disk;

    if (verbose)
    {
        printf("Move disk %d from %c to %c\n",
               disk, names[from], names[to]);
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

// execution time part
void check_time_limit(void)
{
    double elapsed;

    elapsed = (double)(clock() - program_start)
              / CLOCKS_PER_SEC;

    if (elapsed > TIME_LIMIT_SECONDS)
    {
        printf("\nExecution time exceeded 10 minutes. "
               "Terminating process.\n");

        exit(1);
    }
}

void run_benchmark(void)
{
    char names[3] = {'A', 'B', 'C'};

    int n;
    long long moves, repeats, r;

    clock_t start, end;
    double time_taken;

    verbose = 0;
    display_on = 0;

    printf("\nIterative Performance Evaluation\n\n");

    printf("--------------------------------------------------\n");
    printf("Disks     Moves       Execution Time (seconds)\n");
    printf("--------------------------------------------------\n");

    for (n = 3; n <= 11; n++)
    {
        moves = (1LL << n) - 1;

        repeats = 20000000 / moves;

        start = clock();

        for (r = 0; r < repeats; r++)
        {
            iterative_hanoi(n, names);

            if (r % 1024 == 0)
            {
                check_time_limit();
            }
        }

        end = clock();

        time_taken = (double)(end - start)
                     / CLOCKS_PER_SEC
                     / (double)repeats;

        printf("%-10d %-12lld %.9f\n",
               n, moves, time_taken);

        check_time_limit();
    }

    printf("--------------------------------------------------\n");
}

int read_number_of_disks(void)
{
    char line[BUFFER_SIZE];
    int n = 0;
    char extra;
    int items_read;

    while (1)
    {
        printf("Enter the number of disks: ");

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("\nNo input received.\n");
            return 0;
        }

        items_read = sscanf(line, "%d %c", &n, &extra);

        if (items_read != 1)
        {
            printf("Invalid input: please type a whole number, e.g. 3.\n");
        }
        else if (n < 1)
        {
            printf("Invalid input: the number of disks must be positive.\n");
        }
        else if (n > MAX_DISKS)
        {
            printf("Invalid input: the maximum allowed is %d disks.\n",
                   MAX_DISKS);
        }
        else
        {
            return n;
        }
    }
}
