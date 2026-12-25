#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DISKS          30
#define BUFFER_SIZE        100
#define TIME_LIMIT_MINUTES 10
#define BENCH_MOVES        20000000L

#ifdef _WIN32
#define ARROW "->"
#else
#define ARROW "\xE2\x86\x92"
#endif

typedef struct
{
    int n;
    int peg[3][MAX_DISKS];
    int top[3];
    long long moves;
} Towers;

typedef struct
{
    int print_moves;
    int display;
} Options;

typedef void (*Solver)(Towers *, const Options *);

static const char NAMES[3] = {'A', 'B', 'C'};

static void check_time_limit(void);
static void init_towers(Towers *t, int n);
static void print_chars(char c, int count);
static void display_towers(const Towers *t);
static void move_disk(Towers *t, int from, int to, const Options *opt);
static void hanoi_recursive(Towers *t, int n, int from, int aux, int to, const Options *opt);
static void solve_recursive(Towers *t, const Options *opt);
static void demonstrate(const char *title, Solver solve, int n, const Options *opt);
static double time_solver(Solver solve, int n);
static void run_benchmark(void);
static int read_number_of_disks(void);

int main(int argc, char *argv[])
{
    Options opt = {1, 0};
    int i, n;
    char answer[BUFFER_SIZE];

    for (i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--display") == 0)
        {
            opt.display = 1;
        }
        else
        {
            fprintf(stderr, "Usage: %s [--display]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    do
    {
        n = read_number_of_disks();

        if (n == 0)
        {
            printf("\nNo input received.\n");
            return EXIT_FAILURE;
        }

        if (!opt.display)
        {
            printf("Display the rods? (y/n): ");
            fflush(stdout);

            if (fgets(answer, sizeof answer, stdin) != NULL)
                opt.display = (answer[0] == 'y' || answer[0] == 'Y');
        }

        demonstrate("Recursive", solve_recursive, n, &opt);

        printf("\nDo you want to play again? (y/n): ");
        fflush(stdout);

        if (fgets(answer, sizeof answer, stdin) == NULL)
            break;

        opt.display = (argc > 1 && strcmp(argv[1], "--display") == 0)
                      ? 1 : 0;

    } while (answer[0] == 'y' || answer[0] == 'Y');

    run_benchmark();

    printf("\nThank you for playing!\n");

    return EXIT_SUCCESS;
}

static void check_time_limit(void)
{
    double elapsed = (double)clock() / CLOCKS_PER_SEC;

    if (elapsed > TIME_LIMIT_MINUTES * 60.0)
    {
        printf("\nExecution time exceeded %d minutes. "
               "Terminating process.\n", TIME_LIMIT_MINUTES);
        exit(EXIT_FAILURE);
    }
}

static void init_towers(Towers *t, int n)
{
    int i;

    t->n = n;
    t->moves = 0;
    t->top[0] = n;
    t->top[1] = 0;
    t->top[2] = 0;

    for (i = 0; i < n; i++)
        t->peg[0][i] = n - i;
}

static void print_chars(char c, int count)
{
    while (count-- > 0)
        putchar(c);
}

static void display_towers(const Towers *t)
{
    int level, p;

    putchar('\n');

    for (level = t->n - 1; level >= 0; level--)
    {
        for (p = 0; p < 3; p++)
        {
            int size = level < t->top[p] ? t->peg[p][level] : 0;
            int pad = size ? t->n - size : t->n - 1;

            print_chars(' ', pad);

            if (size)
                print_chars('=', 2 * size - 1);
            else
                putchar('|');

            print_chars(' ', pad + 3);
        }

        putchar('\n');
    }

    for (p = 0; p < 3; p++)
    {
        print_chars('-', 2 * t->n - 1);
        print_chars(' ', 3);
    }

    putchar('\n');

    for (p = 0; p < 3; p++)
    {
        print_chars(' ', t->n - 1);
        putchar(NAMES[p]);
        print_chars(' ', t->n - 1 + 3);
    }

    printf("\n\n");
}

static void move_disk(Towers *t, int from, int to, const Options *opt)
{
    static unsigned long calls = 0;
    int disk = t->peg[from][--t->top[from]];

    t->peg[to][t->top[to]++] = disk;
    t->moves++;

    if (opt->print_moves)
        printf("Move disk %d from %c " ARROW " %c\n",
               disk, NAMES[from], NAMES[to]);

    if (opt->display)
        display_towers(t);

    if (++calls % 1024 == 0)
        check_time_limit();
}

static void hanoi_recursive(Towers *t, int n, int from, int aux, int to, const Options *opt)
{
    if (n == 0)
        return;

    hanoi_recursive(t, n - 1, from, to, aux, opt);
    move_disk(t, from, to, opt);
    hanoi_recursive(t, n - 1, aux, from, to, opt);
}

static void solve_recursive(Towers *t, const Options *opt)
{
    hanoi_recursive(t, t->n, 0, 1, 2, opt);
}

static void demonstrate(const char *title, Solver solve, int n, const Options *opt)
{
    Towers t;
    clock_t start;

    init_towers(&t, n);
    printf("\n=== %s solution ===\n\n", title);

    if (opt->display)
        display_towers(&t);

    start = clock();
    solve(&t, opt);

    printf("\nTotal moves: %lld\n", t.moves);
    printf("Execution time (including output): %.6f seconds\n",
           (double)(clock() - start) / CLOCKS_PER_SEC);
}

static double time_solver(Solver solve, int n)
{
    const Options silent = {0, 0};
    long repeats = BENCH_MOVES / ((1L << n) - 1);
    long r;
    volatile int sink = 0;
    Towers t;
    clock_t start = clock();

    for (r = 0; r < repeats; r++)
    {
        init_towers(&t, n);
        solve(&t, &silent);
        sink = t.peg[2][0];
    }

    (void)sink;
    check_time_limit();

    return (double)(clock() - start) / CLOCKS_PER_SEC / repeats;
}

static void run_benchmark(void)
{
    int n;

    printf("\n=== Recursive performance (seconds per solve) ===\n\n");
    printf("Disks  Moves   Time\n");

    for (n = 3; n <= 11; n++)
        printf("%-6d %-7ld %.9f\n",
               n, (1L << n) - 1, time_solver(solve_recursive, n));
}

static int read_number_of_disks(void)
{
    char line[BUFFER_SIZE];

    for (;;)
    {
        char *end;
        long value;

        printf("Enter the number of disks (1-%d): ", MAX_DISKS);
        fflush(stdout);

        if (fgets(line, sizeof line, stdin) == NULL)
            return 0;

        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            int c;

            while ((c = getchar()) != '\n' && c != EOF)
                ;

            printf("Invalid input: line too long.\n");
            continue;
        }

        errno = 0;
        value = strtol(line, &end, 10);

        if (end != line)
            end += strspn(end, " \t\r\n");

        if (end == line || *end != '\0')
            printf("Invalid input: please type a whole number.\n");
        else if (errno == ERANGE || value < 1 || value > MAX_DISKS)
            printf("Invalid input: out of range.\n");
        else
            return (int)value;
    }
}
