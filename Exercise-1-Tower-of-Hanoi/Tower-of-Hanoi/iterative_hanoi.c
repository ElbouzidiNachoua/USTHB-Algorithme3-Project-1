#include <stdio.h>
#define MAX_DISKS 30
#define BUFFER_SIZE 100

long long iterative_hanoi(int n, char names[3]);
int read_number_of_disks(void);

int main(void)
{
    int n;
    long long total_moves;
    char names[3] = {'A', 'B', 'C'};
    n = read_number_of_disks();
    if (n == 0)
    {
        return 1;
    }
    printf("\n");
    total_moves = iterative_hanoi(n, names);
    printf("\nTotal moves: %lld\n", total_moves);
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