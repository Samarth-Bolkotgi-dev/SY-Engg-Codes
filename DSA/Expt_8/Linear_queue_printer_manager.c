#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX 5
#define TITLE_LEN 50

struct PrintJob
{
    int job_id;
    char title[TITLE_LEN];
};

struct PrintJob queue[MAX];
int front = -1;
int rear = -1;

bool is_empty()
{
    return front == -1;
}

bool is_full()
{
    return rear == MAX - 1;
}

void enqueue(int job_id, char title[])
{
    if (is_full())
    {
        printf("\nQueue is full. Cannot add job %d.\n", job_id);
        return;
    }

    if (is_empty())
    {
        front = 0;
    }

    rear++;
    queue[rear].job_id = job_id;
    strcpy(queue[rear].title, title);

    printf("\nJob %d (\"%s\") added to the queue.\n", job_id, title);
}

void dequeue()
{
    if (is_empty())
    {
        printf("\nQueue is empty. No job to print.\n");
        return;
    }

    printf("\nPrinting Job %d: \"%s\"\n", queue[front].job_id, queue[front].title);

    if (front == rear)
    {
        // Last job printed: reset so the whole array can be reused
        front = -1;
        rear = -1;
    }
    else
    {
        front++;
    }
}

void peek()
{
    if (is_empty())
    {
        printf("\nQueue is empty.\n");
        return;
    }

    printf("\nNext job: %d - \"%s\"\n", queue[front].job_id, queue[front].title);
}

void display()
{
    if (is_empty())
    {
        printf("\nQueue is empty.\n");
        return;
    }

    printf("\nPending Print Jobs:\n");
    printf("%-10s %s\n", "Job ID", "Document Title");

    for (int i = front; i <= rear; i++)
    {
        printf("%-10d %s\n", queue[i].job_id, queue[i].title);
    }
}

int main()
{
    int ch, job_id;
    char title[TITLE_LEN];

    do
    {
        printf("\n--- Printer Queue Manager ---\n");
        printf("1. Add Print Job\n");
        printf("2. Print Next Job\n");
        printf("3. View Next Job\n");
        printf("4. Display All Jobs\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter Job ID: ");
                scanf("%d", &job_id);
                printf("Enter Document Title: ");
                scanf(" %49[^\n]", title);
                enqueue(job_id, title);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                peek();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("\nExiting...\n");
                break;

            default:
                printf("\nInvalid choice.\n");
        }
    } while (ch != 5);

    return 0;
}
