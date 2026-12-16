
#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "scholarship.dat"

struct Student
{
    int id;
    char name[50];
    char course[30];
    float percentage;
    double income;
    float amount;
    char status[20];
};

struct Student s[MAX];
int count = 0;

void loadRecords()
{
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp != NULL)
    {
        count = fread(s, sizeof(struct Student), MAX, fp);
        fclose(fp);
    }
}

void saveRecords()
{
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
    {
        printf("Unable to save records.\n");
        return;
    }

    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);
}

void addStudent()
{
    if (count >= MAX)
    {
        printf("Student limit reached.\n");
        return;
    }

    printf("\nEnter Application ID: ");
    scanf("%d", &s[count].id);

    for (int i = 0; i < count; i++)
    {
        if (s[i].id == s[count].id)
        {
            printf("Application ID already exists.\n");
            return;
        }
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s[count].name);

    printf("Enter Course: ");
    scanf(" %29[^\n]", s[count].course);

    printf("Enter Percentage: ");
    scanf("%f", &s[count].percentage);

    printf("Enter Annual Family Income: ");
    scanf("%lf", &s[count].income);

    if (s[count].percentage >= 60 &&
        s[count].income <= 250000)
    {
        strcpy(s[count].status, "Pending");
        s[count].amount = 10000;
        printf("\nStudent is eligible for scholarship.\n");
    }
    else
    {
        strcpy(s[count].status, "Not Eligible");
        s[count].amount = 0;
        printf("\nStudent is not eligible.\n");
    }

    count++;
    saveRecords();

    printf("Student record added successfully.\n");
}

void displayStudents()
{
    int i;

    if (count == 0)
    {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n------ STUDENT SCHOLARSHIP DETAILS ------\n");

    for (i = 0; i < count; i++)
    {
        printf("\nApplication ID : %d", s[i].id);
        printf("\nName           : %s", s[i].name);
        printf("\nCourse         : %s", s[i].course);
        printf("\nPercentage     : %.2f", s[i].percentage);
        printf("\nFamily Income  : Rs. %.2lf", s[i].income);
        printf("\nScholarship    : Rs. %.2f", s[i].amount);
        printf("\nStatus         : %s\n", s[i].status);
    }
}

void searchStudent()
{
    int id, i, found = 0;

    printf("\nEnter Application ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (s[i].id == id)
        {
            printf("\nStudent Found!");
            printf("\nName       : %s", s[i].name);
            printf("\nCourse     : %s", s[i].course);
            printf("\nPercentage : %.2f", s[i].percentage);
            printf("\nStatus     : %s\n", s[i].status);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nStudent record not found.\n");
}

void updateStatus()
{
    int id, choice, i, found = 0;

    printf("\nEnter Application ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (s[i].id == id)
        {
            found = 1;

            if (strcmp(s[i].status, "Pending") != 0)
            {
                printf("This application cannot be updated.\n");
                break;
            }

            printf("1. Approve Application\n");
            printf("2. Reject Application\n");
            printf("Enter choice: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                strcpy(s[i].status, "Approved");
                printf("Scholarship approved successfully.\n");
            }
            else if (choice == 2)
            {
                strcpy(s[i].status, "Rejected");
                s[i].amount = 0;
                printf("Application rejected.\n");
            }
            else
            {
                printf("Invalid choice.\n");
            }

            saveRecords();
            break;
        }
    }

    if (!found)
        printf("Student record not found.\n");
}

void scholarshipSummary()
{
    int i, approved = 0, pending = 0, rejected = 0;
    float total = 0;

    for (i = 0; i < count; i++)
    {
        if (strcmp(s[i].status, "Approved") == 0)
        {
            approved++;
            total += s[i].amount;
        }
        else if (strcmp(s[i].status, "Pending") == 0)
            pending++;
        else if (strcmp(s[i].status, "Rejected") == 0)
            rejected++;
    }

    printf("\n------ SCHOLARSHIP SUMMARY ------\n");
    printf("Total Applications : %d\n", count);
    printf("Approved           : %d\n", approved);
    printf("Pending            : %d\n", pending);
    printf("Rejected           : %d\n", rejected);
    printf("Total Amount       : Rs. %.2f\n", total);
}

int main()
{
    int choice;

    loadRecords();

    do
    {
        printf("\n===== STUDENT SCHOLARSHIP MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Application Status\n");
        printf("5. Scholarship Summary\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStatus();
                break;

            case 5:
                scholarshipSummary();
                break;

            case 6:
                printf("\nThank you for using the system.\n");
                break;

            default:
                printf("\nInvalid choice.\n");
        }

    } while (choice != 6);

    return 0;
}
