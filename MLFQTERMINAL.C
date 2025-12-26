#include <stdio.h>

#define MAX 10
#define AGING_LIMIT 10

typedef struct {
    int pid;
    int burst_time;
    int remaining_time;
    int queue_level;
    int waiting_time;
} Process;

int time_quantum[3] = {4, 8, 12};

/* Display Queue Information */
void displayQueueInfo() {
    printf("\n--- Queue Levels and Time Slices ---\n");
    printf("Q0 (High Priority)   : 4 units\n");
    printf("Q1 (Medium Priority) : 8 units\n");
    printf("Q2 (Low Priority)    : 12 units\n");
}

/* MLFQ Scheduling Simulation */
void MLFQ_Scheduling(Process p[], int n) {
    int time = 0, completed = 0;

    displayQueueInfo();

    while (completed < n) {
        for (int q = 0; q < 3; q++) {
            for (int i = 0; i < n; i++) {

                if (p[i].queue_level == q && p[i].remaining_time > 0) {

                    int execute =
                        (p[i].remaining_time < time_quantum[q]) ?
                        p[i].remaining_time : time_quantum[q];

                    printf("\nTime %d -> Process P%d executing in Q%d for %d units",
                           time, p[i].pid, q, execute);

                    time += execute;
                    p[i].remaining_time -= execute;

                    /* Update waiting time */
                    for (int k = 0; k < n; k++) {
                        if (k != i && p[k].remaining_time > 0)
                            p[k].waiting_time += execute;
                    }

                    /* Aging check */
                    for (int k = 0; k < n; k++) {
                        if (p[k].waiting_time >= AGING_LIMIT &&
                            p[k].queue_level > 0) {

                            printf("\nAging Applied: Process P%d promoted from Q%d to Q%d",
                                   p[k].pid,
                                   p[k].queue_level,
                                   p[k].queue_level - 1);

                            p[k].queue_level--;
                            p[k].waiting_time = 0;
                        }
                    }

                    if (p[i].remaining_time == 0) {
                        printf("\nProcess P%d completed", p[i].pid);
                        completed++;
                    }
                    else if (q < 2) {
                        printf("\nProcess P%d demoted from Q%d to Q%d",
                               p[i].pid, q, q + 1);
                        p[i].queue_level++;
                    }

                    p[i].waiting_time = 0;
                }
            }
        }
    }
}

int main() {
    int n;
    Process p[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter burst time for Process P%d: ", p[i].pid);
        scanf("%d", &p[i].burst_time);

        p[i].remaining_time = p[i].burst_time;
        p[i].queue_level = 0;
        p[i].waiting_time = 0;
    }

    MLFQ_Scheduling(p, n);

    printf("\n\nAll processes executed successfully.\n");
    return 0;
}
