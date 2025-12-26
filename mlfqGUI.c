#include <gtk/gtk.h>
#include <stdio.h>

#define MAX 10
#define AGING_LIMIT 10

typedef struct {
    int pid;
    int burst;
    int remaining;
    int queue;
    int wait;
} Process;

Process p[MAX];
int n = 0;
int tq[3] = {4, 8, 12};

GtkWidget *textview;
GtkTextBuffer *buffer;

/* Append text to GUI output */
void log_output(const char *msg) {
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buffer, &end);
    gtk_text_buffer_insert(buffer, &end, msg, -1);
}

/* Run MLFQ Scheduling */
void run_mlfq(GtkWidget *widget, gpointer data) {
    int time = 0, completed = 0;
    char msg[200];

    sprintf(msg,
        "\nQueue Levels:\nQ0=4  Q1=8  Q2=12\n\n");
    log_output(msg);

    while (completed < n) {
        for (int q = 0; q < 3; q++) {
            for (int i = 0; i < n; i++) {

                if (p[i].queue == q && p[i].remaining > 0) {

                    int exec = (p[i].remaining < tq[q]) ?
                               p[i].remaining : tq[q];

                    sprintf(msg,
                        "Time %d → P%d runs in Q%d for %d units\n",
                        time, p[i].pid, q, exec);
                    log_output(msg);

                    time += exec;
                    p[i].remaining -= exec;

                    for (int k = 0; k < n; k++)
                        if (k != i && p[k].remaining > 0)
                            p[k].wait += exec;

                    for (int k = 0; k < n; k++) {
                        if (p[k].wait >= AGING_LIMIT && p[k].queue > 0) {
                            sprintf(msg,
                                "Aging: P%d promoted Q%d → Q%d\n",
                                p[k].pid,
                                p[k].queue,
                                p[k].queue - 1);
                            log_output(msg);
                            p[k].queue--;
                            p[k].wait = 0;
                        }
                    }

                    if (p[i].remaining == 0) {
                        sprintf(msg, "P%d completed\n\n", p[i].pid);
                        log_output(msg);
                        completed++;
                    } else if (q < 2) {
                        sprintf(msg,
                            "P%d demoted Q%d → Q%d\n\n",
                            p[i].pid, q, q + 1);
                        log_output(msg);
                        p[i].queue++;
                    }

                    p[i].wait = 0;
                }
            }
        }
    }
}

/* Add Process */
void add_process(GtkWidget *widget, gpointer data) {
    if (n >= MAX) return;

    p[n].pid = n + 1;
    p[n].burst = 10 + n * 2;
    p[n].remaining = p[n].burst;
    p[n].queue = 0;
    p[n].wait = 0;

    char msg[100];
    sprintf(msg, "Added Process P%d (Burst=%d)\n",
            p[n].pid, p[n].burst);
    log_output(msg);

    n++;
}

/* Main GUI */
int main(int argc, char *argv[]) {
    GtkWidget *window, *vbox, *btn_add, *btn_run;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window),
                         "MLFQ Scheduler with Aging");
    gtk_window_set_default_size(GTK_WINDOW(window), 600, 400);

    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    btn_add = gtk_button_new_with_label("Add Process");
    btn_run = gtk_button_new_with_label("Run MLFQ");

    textview = gtk_text_view_new();
    buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(textview));
    gtk_text_view_set_editable(GTK_TEXT_VIEW(textview), FALSE);

    gtk_box_pack_start(GTK_BOX(vbox), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), btn_run, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), textview, TRUE, TRUE, 0);

    g_signal_connect(btn_add, "clicked",
                     G_CALLBACK(add_process), NULL);
    g_signal_connect(btn_run, "clicked",
                     G_CALLBACK(run_mlfq), NULL);
    g_signal_connect(window, "destroy",
                     G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
