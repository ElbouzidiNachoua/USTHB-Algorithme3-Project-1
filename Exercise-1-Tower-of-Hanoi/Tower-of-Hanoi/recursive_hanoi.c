#include <stdio.h>

#define MAX_DISKS 30
#define BUFFER_SIZE 100

long long hanoi(int n, char source, char auxiliary, char destination);
int read_number_of_disks(void);


int main(void)
{
    int n;
    long long total_moves;

    n = read_number_of_disks();
    if (n == 0)
    {
        return 1;
    }

    printf("\n");

    total_moves = hanoi(n, 'A', 'B', 'C');

    printf("\nTotal moves: %lld\n", total_moves);

    return 0;
}


long long hanoi(int n, char source, char auxiliary, char destination)
{
    long long moves = 0;

    if (n == 1)
    {
        printf("Move disk 1 from %c to %c\n", source, destination);
        return 1;
    }

    moves = moves + hanoi(n - 1, source, destination, auxiliary);

    printf("Move disk %d from %c to %c\n", n, source, destination);
    moves = moves + 1;

    moves = moves + hanoi(n - 1, auxiliary, source, destination);

    return moves;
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
            printf("\nNo input received. Exiting.\n");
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
