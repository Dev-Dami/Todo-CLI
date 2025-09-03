#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN 100

typedef struct {
    char text[MAX_LEN];
    int done;
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;

void loadTasks() {
    FILE *file = fopen("tasks.txt", "r");
    if (file == NULL) return;

    while (fscanf(file, "%d %[^\n]", &tasks[taskCount].done, tasks[taskCount].text) != EOF) {
        taskCount++;
    }
    fclose(file);
}

void saveTasks() {
    FILE *file = fopen("tasks.txt", "w");
    for (int i = 0; i < taskCount; i++) {
        fprintf(file, "%d %s\n", tasks[i].done, tasks[i].text);
    }
    fclose(file);
}

void addTask() {
    if (taskCount >= MAX_TASKS) {
        printf("Task list full!\n");
        return;
    }
    getchar();
    printf("Enter task: ");
    fgets(tasks[taskCount].text, MAX_LEN, stdin);
    tasks[taskCount].text[strcspn(tasks[taskCount].text, "\n")] = 0;
    tasks[taskCount].done = 0;
    taskCount++;
    saveTasks();
}

void viewTasks() {
    printf("\nYour To-Do List:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("%d. [%c] %s\n", i + 1, tasks[i].done ? 'X' : ' ', tasks[i].text);
    }
    printf("\n");
}

void markDone() {
    int num;
    printf("Enter task number to mark done: ");
    scanf("%d", &num);
    if (num < 1 || num > taskCount) {
        printf("Invalid number!\n");
        return;
    }
    tasks[num - 1].done = 1;
    saveTasks();
}

void deleteTasks() {
    int num;
    printf("Enter task number to remove: ");
    scanf("%d", &num);

    if (num < 1 || num > taskCount) {
        printf("Invalid number!\n");
        return;
    }
    for (int i = num - 1; i < taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    taskCount--;
    saveTasks();
    printf("Task %d deleted Successfully!\n", num);
}

int main() {
    int choice;
    loadTasks();

    while (1) {
        printf("\nTO-DO LIST\n");
        printf("1. View tasks\n");
        printf("2. Add task\n");
        printf("3. Mark task as done\n");
        printf("4. Delete task\n");
        printf("5. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: viewTasks(); break;
            case 2: addTask(); break;
            case 3: markDone(); break;
            case 4: deleteTasks(); break;
            case 5: saveTasks(); printf("Goodbye!\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
