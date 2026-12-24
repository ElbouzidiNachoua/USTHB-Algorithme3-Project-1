
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    int priority;
    int order;
} Patient;

typedef struct {
    Patient data[MAX];
    int size;
    int counter;
} PQueue;

int display_enabled = 0;
int colCount[3];
Patient col[3][MAX];

const char *label(int p);
int higher(Patient a, Patient b);
void swap(Patient *a, Patient *b);
void init(PQueue *q);
void sift_up(PQueue *q, int i);
void sift_down(PQueue *q, int i);
int enqueue(PQueue *q, const char *name, int priority);
Patient dequeue(PQueue *q);
void collect(PQueue *copy);
void display(PQueue *q);
int treat_next(PQueue *q);
int random_priority(void);
void treat_all(PQueue *q);
void simulate(PQueue *q, int steps);

/* Main function */
int main(int argc, char *argv[]) {
    PQueue q;
    init(&q);
    srand((unsigned)time(NULL));
    int choice;

    for (int i = 1; i < argc; i++)
        if (strcmp(argv[i], "--display") == 0)
            display_enabled = 1;

    do {
        printf("\n===== HOSPITAL EMERGENCY (iterative) =====\n"
               "1. Add a patient\n"
               "2. Treat next patient\n"
               "3. Display waiting queue\n"
               "4. Treat all patients\n"
               "5. Run simulation\n"
               "6. Enable/disable display after each move (now: %s)\n"
               "0. Quit\n"
               "Choice: ", display_enabled ? "ON" : "OFF");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1: {
            char name[NAME_LEN];
            int pr;
            printf("Name: ");
            scanf("%49s", name);
            printf("Priority (1=critical, 2=urgent, 3=non-urgent): ");
            scanf("%d", &pr);

            if (pr < 1 || pr > 3)
                printf("Invalid priority.\n");
            else
                enqueue(&q, name, pr);
            break;
        }
        case 2:
            treat_next(&q);
            break;
        case 3:
            display(&q);
            break;
        case 4:
            treat_all(&q);
            break;
        case 5: {
            int steps;
            printf("Number of steps: ");
            scanf("%d", &steps);
            simulate(&q, steps);
            break;
        }
        case 6:
            display_enabled = !display_enabled;
            break;
        case 0:
            printf("Goodbye.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}


const char *label(int p) {
    return p == 1 ? "Critical" : (p == 2 ? "Urgent" : "Non-urgent");
}

int higher(Patient a, Patient b) {
    if (a.priority != b.priority)
        return a.priority < b.priority;
    return a.order < b.order;
}

void swap(Patient *a, Patient *b) {
    Patient t = *a;
    *a = *b;
    *b = t;
}

void init(PQueue *q) {
    q->size = 0;
    q->counter = 0;
}

void sift_up(PQueue *q, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (!higher(q->data[i], q->data[p]))
            break;
        swap(&q->data[i], &q->data[p]);
        i = p;
    }
}

void sift_down(PQueue *q, int i) {
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;

        if (l < q->size && higher(q->data[l], q->data[best]))
            best = l;
        if (r < q->size && higher(q->data[r], q->data[best]))
            best = r;
        if (best == i)
            break;

        swap(&q->data[i], &q->data[best]);
        i = best;
    }
}

int enqueue(PQueue *q, const char *name, int priority) {
    if (q->size == MAX) {
        printf("Queue is full!\n");
        return 0;
    }

    Patient p;
    p.id = ++q->counter;
    snprintf(p.name, NAME_LEN, "%s", name);
    p.priority = priority;
    p.order = p.id;

    q->data[q->size] = p;
    sift_up(q, q->size);
    q->size++;

    printf("[ARRIVAL] Patient #%d %s (priority %d - %s) added.\n",
           p.id, p.name, p.priority, label(p.priority));

    return 1;
}

Patient dequeue(PQueue *q) {
    Patient top = q->data[0];
    q->size--;
    q->data[0] = q->data[q->size];
    sift_down(q, 0);
    return top;
}

void collect(PQueue *copy) {
    while (copy->size > 0) {
        Patient p = dequeue(copy);
        int c = p.priority - 1;
        col[c][colCount[c]++] = p;
    }
}

void display(PQueue *q) {
    PQueue copy = *q;

    for (int i = 0; i < 3; i++)
        colCount[i] = 0;

    collect(&copy);

    printf("\n  Waiting queue: %d patient(s)\n", q->size);
    printf(" %-18s%-18s%-18s\n", "1 - Critical", "2 - Urgent", "3 - Non-urgent");
    printf(" %-18s%-18s%-18s\n", "-------------", "-------------", "-------------");

    int rows = 0;

    for (int i = 0; i < 3; i++)
        if (colCount[i] > rows)
            rows = colCount[i];

    for (int r = 0; r < rows; r++) {
        printf(" ");

        for (int c = 0; c < 3; c++) {
            char cell[80];

            if (r < colCount[c])
                snprintf(cell, sizeof(cell), "[#%d %.10s]", col[c][r].id, col[c][r].name);
            else
                cell[0] = '\0';

            printf("%-18s", cell);
        }

        printf("\n");
    }

    if (rows == 0)
        printf("   (empty)\n");

    printf("\n");
}

int treat_next(PQueue *q) {
    if (q->size == 0) {
        printf("No patient waiting.\n");
        return 0;
    }

    Patient p = dequeue(q);

    printf("[TREATMENT] Patient #%d %s (priority %d - %s) is being treated.\n",
           p.id, p.name, p.priority, label(p.priority));

    if (display_enabled)
        display(q);

    return 1;
}

int random_priority(void) {
    int r = rand() % 100;
    return r < 20 ? 1 : (r < 50 ? 2 : 3);
}

void treat_all(PQueue *q) {
    while (q->size > 0)
        treat_next(q);
}

void simulate(PQueue *q, int steps) {
    for (int step = 1; step <= steps; step++) {
        printf("\n=== Step %d/%d ===\n", step, steps);

        if (rand() % 100 < 70) {
            char name[NAME_LEN];
            snprintf(name, NAME_LEN, "Patient_%d", q->counter + 1);
            enqueue(q, name, random_priority());
        }

        if (display_enabled)
            display(q);

        treat_next(q);
    }
}
