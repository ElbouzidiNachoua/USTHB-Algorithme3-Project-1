
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 30
#define BUFFER_SIZE 100

#ifndef TIME_LIMIT_SECONDS
#define TIME_LIMIT_SECONDS 600.0
#endif

#define DISPLAY_RODS 1

long long recursive_hanoi(int n, char source,
                          char auxiliary, char destination);

int read_number_of_disks(void);
void run_benchmark(void);
void check_time_limit(void);
void initialize_rods(int n);
void move_disk(int disk, char source, char destination);
void display_rods(void);

int print_moves_enabled = 1;
int display_enabled = DISPLAY_RODS;

int rods[3][MAX_DISKS];
int rod_heights[3] = {0, 0, 0};

clock_t program_start;
long long recursive_call_counter = 0;

int main(void)
{
    int n;
    long long total_moves;

    clock_t start, end;
    double time_taken;

    program_start = clock();

    n = read_number_of_disks();

    if (n == 0)
    {
        return 1;
    }

    initialize_rods(n);

    printf("\nRecursive Tower of Hanoi\n\n");

    start = clock();

    total_moves = recursive_hanoi(n, 'A', 'B', 'C');

    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nTotal moves: %lld\n", total_moves);
    printf("Execution time: %.6f seconds\n", time_taken);

    run_benchmark();

    return 0;
}

void initialize_rods(int n)
{
    int i;

    rod_heights[0] = n;
    rod_heights[1] = 0;
    rod_heights[2] = 0;

    for (i = 0; i < n; i++)
    {
        rods[0][i] = n - i;
    }
}

void move_disk(int disk, char source, char destination)
{
    int src = source - 'A';
    int dest = destination - 'A';

    if (print_moves_enabled)
    {
        printf("Move disk %d from %c to %c\n",
               disk, source, destination);
    }

    if (display_enabled)
    {
        rod_heights[src]--;

        rods[dest][rod_heights[dest]] = disk;
        rod_heights[dest]++;

        display_rods();
    }
}

void display_rods(void)
{
    int i, row, j;
    int max_height = 0;
    int disk;
    int width = 2 * MAX_DISKS + 1;

    for (i = 0; i < 3; i++)
    {
        if (rod_heights[i] > max_height)
        {
            max_height = rod_heights[i];
        }
    }

    printf("\n");

    for (row = max_height - 1; row >= 0; row--)
    {
        for (i = 0; i < 3; i++)
        {
            if (row < rod_heights[i])
            {
                disk = rods[i][row];

                int disk_width = 2 * disk + 1;
                int padding = (width - disk_width) / 2;

                for (j = 0; j < padding; j++)
                    printf(" ");

                for (j = 0; j < disk_width; j++)
                    printf("=");

                for (j = 0; j < padding; j++)
                    printf(" ");
            }
            else
            {
                for (j = 0; j < MAX_DISKS; j++)
                    printf(" ");

                printf("|");

                for (j = 0; j < MAX_DISKS; j++)
                    printf(" ");
            }

            printf("   ");
        }

        printf("\n");
    }

    printf("%*sA%*s   ", MAX_DISKS, "", MAX_DISKS, "");
    printf("%*sB%*s   ", MAX_DISKS, "", MAX_DISKS, "");
    printf("%*sC%*s\n", MAX_DISKS, "", MAX_DISKS, "");

    printf("\n");
}

long long recursive_hanoi(int n, char source,
                          char auxiliary, char destination)
{
    long long moves = 0;

    recursive_call_counter++;

    if (recursive_call_counter % 1024 == 0)
    {
        check_time_limit();
    }

    if (n == 1)
    {
        move_disk(1, source, destination);

        return 1;
    }

    moves += recursive_hanoi(
        n - 1, source, destination, auxiliary
    );

    move_disk(n, source, destination);

    moves++;

    moves += recursive_hanoi(
        n - 1, auxiliary, source, destination
    );

    return moves;
}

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
    int n;

    long long moves;
    long long repeats;
    long long r;

    clock_t start, end;
    double time_taken;

    print_moves_enabled = 0;
    display_enabled = 0;

    printf("\nRecursive Performance Evaluation\n\n");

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
            recursive_hanoi(n, 'A', 'B', 'C');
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
