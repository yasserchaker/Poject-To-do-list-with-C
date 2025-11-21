#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#ifdef _WIN32
    #include <windows.h>
    #define sleep_ms(x) Sleep(x)
#else
    #include <unistd.h>
    #define sleep_ms(x) usleep((x) * 1000)
#endif

typedef struct sll {
    char description[500];
    int identifier;
    int priority;
    int status;
    struct sll *next;
} sll;

int id = 1;

void type_animation(const char *text) {
    while (*text) {
        putchar(*text);   // Print one character at a time
        fflush(stdout);   // Ensure it prints immediately
        sleep_ms(50);     // Sleep for 50 milliseconds
        text++;
    }
}
sll* Insertion (sll *Tasks, sll *T) {
    const char *text;
    sll *temp = Tasks, *prev = NULL;
    const char *prompt = "Enter the task description: ";
    type_animation(prompt);  // Animate the prompt
    printf("\n");
    getchar(); 
    fgets(T->description, sizeof(T->description), stdin);
    T->description[strcspn(T->description, "\n")] = '\0';

    const char *priority = "Enter the task's priority (1 to 5):  ";
    type_animation(priority);  // Animate the priority
    printf("\n");
    do {
       scanf("%d", &T->priority);
    } while (T->priority < 1 || T->priority > 5);
    const char *statut = "Enter the task's status (1 \033[1;31mfor pending\033[0m, 2 \033[1;33mfor In progress\033[0m, 3 \033[1;32mfor Completed\033[0m): ";
    type_animation(statut);  // Animate the prompt
    printf("\n");
    do {
        scanf("%d", &T->status);
    } while (T->status < 1 || T->status > 3);

    T->identifier = id++;
    T->next = NULL;

    if (!Tasks || Tasks->priority < T->priority)
    {
        T->next = Tasks;
        return T;
    }

    while (temp && temp->priority > T->priority) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = T;
    T->next = temp;

    return Tasks;
}

sll* Deletion(sll *Tasks){
    sll *temp = Tasks, *prev = NULL;
    int ide;
    printf("\n Enter the ID of the task to \033[2;31mdelete\033[0m:");
    scanf("%d", &ide);


    while (temp) {
        if (temp->identifier == ide) {
            if (!prev) {
                Tasks = temp->next;
            } else if (temp->next == NULL) {
                prev->next = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("\033[2;31mTask deleted successfully.\033[0m\n");
            return Tasks;
        }
        prev = temp;
        temp = temp->next;
    }
}

void UpdateStatus (sll *Tasks) {
    sll *temp = Tasks;
    int new_status, ide;
    const char *update = "\n give the id of the task you want to update it's status:";
    type_animation(update);
    scanf("%d", &ide);
    const char *statut = "Enter the task's status (1 \033[1;31mfor pending\033[0m, 2 \033[1;33mfor In progress\033[0m, 3 \033[1;32mfor Completed\033[0m): ";
    type_animation(statut);  
    printf("\n");
    do {
        scanf("%d", &new_status);
    } while (new_status < 1 || new_status > 3);

    while (temp) {
        if (temp->identifier == ide) {
            temp->status = new_status;
            const char *updated = "\033[1;32mfTask status updated successfully.\n\033[0m): ";
    type_animation(updated); 
    printf("\n");
            break;
        }
        temp = temp->next;
    }
}

void display (sll* Tasks) {
    sll *temp = Tasks;

    printf("# \033[1;41mPending Tasks:\033[0m\n");
    while (temp) {
        if (temp->status == 1) {
            printf(" \033[1;100m Task ID: [%d], Description: %s, Priority: %d\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
        }
        temp = temp->next;
    }
    
    temp = Tasks;
    printf("# \033[1;43mIn Progress Tasks:\033[0m\n");
    while (temp) {
        if (temp->status == 2) {
            printf(" \033[1;100m Task ID: [%d], Description: %s, Priority: %d\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
        }
        temp = temp->next;
    }

    temp = Tasks;
    printf("# \033[1;42mCompleted Tasks:\033[0m\n");
    while (temp) {
        if (temp->status == 3) {
            printf(" \033[1;100mTask ID: [%d], Description: %s, Priority: %d\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
        }
        temp = temp->next;
    }
}

void SearchbyPriority (sll *Tasks) {
    int pr;
    sll *temp = Tasks;
      const char *text = "\nEnter the prioriy to search for:";
    type_animation(text);
    scanf("%d", &pr);

    printf("\n# \033[4;37mtasks with the priority of %d:\033[0m", pr);

    while (temp)
    {
        if (temp->priority == pr)
        {
            if (temp->status == 1) {
                printf(" \n\033[1;100m Task ID: [%d], Description: %s, Priority: %d, Status: Pending\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
            }
            else if (temp->status == 2) {
                printf(" \n \033[1;100m Task ID: [%d], Description: %s, Priority: %d, Status:  In Progress\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
            }
            else  if (temp->status == 3) {
                printf(" \n \033[1;100m Task ID: [%d], Description: %s, Priority: %d, Status: Completed\033[0m\n",
                   temp->identifier, temp->description, temp->priority);
            }
        }
        temp = temp->next;
    }
}

void FreeTasks(sll *Tasks) {
    sll *temp;

    while (Tasks) {
        temp = Tasks;
        Tasks = Tasks->next;
        free(temp);
    }
}


int main() {
    sll *Tasks = NULL, *newTask;

    while (1) {
        int choice;
        printf("\n1. \033[1;32mAdd Task\033[0m\U00002795\n\033[0m2. \033[1;31mDelete Task\033[0m\U0001F5D1\n\033[0m3. \033[1;33mUpdate Status\033[0m\U0001F501\n\033[0m4. \033[1;34mDisplay Tasks\033[0m\U0001F4BB\n\033[0m5. \033[1;35mSearch by Priority\033[0m\U0001F50D\n\033[0m6. \033[1;31mExit\U0000274C\n");

        printf("\033[0mEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                newTask = (sll*)malloc(sizeof(sll));
                if (!newTask) {
                    printf("Memory allocation failed!\n");
                    return 1;
                }
                Tasks = Insertion(Tasks, newTask);
                break;
            case 2:
                Tasks = Deletion(Tasks);
                break;
            case 3:
                UpdateStatus(Tasks);
                break;
            case 4:
                display(Tasks);
                break;
            case 5:
                SearchbyPriority(Tasks);
                break;
            case 6:
                FreeTasks(Tasks);
                return 0;
            default:
                printf("Invalid choice. Try again\n");
        }
    }

    return 0;
}
