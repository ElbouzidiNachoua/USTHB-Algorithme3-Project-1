
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define REPS 200000

typedef struct {
    int priority;
    int order;
} Item;

Item heap[MAX];
int size = 0;
int treated = 0;
clock_t programStart;

void check_time(void);
int higher(Item a, Item b);
void swap(Item *a, Item *b);

void rec_sift_up(int i);
void rec_sift_down(int i);
void it_sift_up(int i);
void it_sift_down(int i);

void rec_add(int priority, int order);
void rec_remove(void);
void it_add(int priority, int order);
void it_remove(void);

void rec_treat_all(void);
void it_treat_all(void);

double time_recursive(int n);
double time_iterative(int n);

int main(void) {
    programStart = clock();

    printf("n patients are added, then all are treated.\n");
    printf("Each time is the average of %d runs (nothing is printed).\n\n", REPS);
    printf("%-4s %-22s %-22s\n", "n", "recursive (microsec)", "iterative (microsec)");
    printf("----------------------------------------------------\n");

    for (int n = 3; n <= 11; n++) {
        treated = 0;

        double tr = time_recursive(n);
        double ti = time_iterative(n);

        if (treated != 2 * n * REPS)
            printf("Error: wrong number of treated patients\n");

        printf("%-4d %-22.3f %-22.3f\n",
               n, tr / REPS * 1000000, ti / REPS * 1000000);
    }

    printf("\nTotal CPU time: %.2f s\n",
           (double)(clock() - programStart) / CLOCKS_PER_SEC);

    return 0;
}


void check_time(void) {
    double elapsed = (double)(clock() - programStart) / CLOCKS_PER_SEC;

    if (elapsed > 600) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        exit(1);
    }
}

int higher(Item a, Item b) {
    if (a.priority != b.priority)
        return a.priority < b.priority;
    return a.order < b.order;
}

void swap(Item *a, Item *b) {
    Item t = *a;
    *a = *b;
    *b = t;
}

void rec_sift_up(int i) {
    if (i == 0)
        return;

    int p = (i - 1) / 2;

    if (higher(heap[i], heap[p])) {
        swap(&heap[i], &heap[p]);
        rec_sift_up(p);
    }
}

void rec_sift_down(int i) {
    int l = 2 * i + 1, r = 2 * i + 2, best = i;

    if (l < size && higher(heap[l], heap[best]))
        best = l;
    if (r < size && higher(heap[r], heap[best]))
        best = r;
    if (best == i)
        return;

    swap(&heap[i], &heap[best]);
    rec_sift_down(best);
}

void it_sift_up(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;

        if (!higher(heap[i], heap[p]))
            break;

        swap(&heap[i], &heap[p]);
        i = p;
    }
}

void it_sift_down(int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;

        if (l < size && higher(heap[l], heap[best]))
            best = l;
        if (r < size && higher(heap[r], heap[best]))
            best = r;
        if (best == i)
            break;

        swap(&heap[i], &heap[best]);
        i = best;
    }
}

void rec_add(int priority, int order) {
    heap[size].priority = priority;
    heap[size].order = order;

    rec_sift_up(size);
    size++;
}

void rec_remove(void) {
    size--;
    heap[0] = heap[size];
    rec_sift_down(0);
}

void it_add(int priority, int order) {
    heap[size].priority = priority;
    heap[size].order = order;

    it_sift_up(size);
    size++;
}

void it_remove(void) {
    size--;
    heap[0] = heap[size];
    it_sift_down(0);
}

void rec_treat_all(void) {
    if (size == 0)
        return;

    rec_remove();
    treated++;
    rec_treat_all();
}

void it_treat_all(void) {
    while (size > 0) {
        it_remove();
        treated++;
    }
}

double time_recursive(int n) {
    clock_t start = clock();

    for (int r = 0; r < REPS; r++) {
        if (r % 1000 == 0)
            check_time();

        size = 0;

        for (int i = 0; i < n; i++)
            rec_add((i * 7) % 3 + 1, i);

        rec_treat_all();
    }

    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

double time_iterative(int n) {
    clock_t start = clock();

    for (int r = 0; r < REPS; r++) {
        if (r % 1000 == 0)
            check_time();

        size = 0;

        for (int i = 0; i < n; i++)
            it_add((i * 7) % 3 + 1, i);

        it_treat_all();
    }

    return (double)(clock() - start) / CLOCKS_PER_SEC;
}
