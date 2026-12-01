#include <stdio.h>

#define STUDENTS 10
#define CLASSES 5

// structure to store student details
struct Student
{
    int rollNo;
    char name[30];
    int attendance[CLASSES];
    int present;
    float percentage;
};

// function to enter student details
void enterDetails(struct Student s[])
{
    int i;

    printf("\n----- ENTER STUDENT DETAILS -----\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("Enter Roll Number: ");
        scanf("%d", &s[i].rollNo);

        printf("Enter Name: ");
        scanf(" %[^\n]", s[i].name);
    }
}

// function to take attendance
void takeAttendance(struct Student *s)
{
    int i, j;

    printf("\n----- ENTER ATTENDANCE -----\n");
    printf("Enter 1 for Present and 0 for Absent\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("\nAttendance for %s:\n", (s + i)->name);

        for(j = 0; j < CLASSES; j++)
        {
            do
            {
                printf("Class %d: ", j + 1);
                scanf("%d", &(s + i)->attendance[j]);

                if((s + i)->attendance[j] != 0 &&
                   (s + i)->attendance[j] != 1)
                {
                    printf("Please enter only 1 or 0.\n");
                }

            } while((s + i)->attendance[j] != 0 &&
                    (s + i)->attendance[j] != 1);
        }
    }
}

// function to calculate attendance percentage
void calculateAttendance(struct Student *s)
{
    int i, j;

    for(i = 0; i < STUDENTS; i++)
    {
        (s + i)->present = 0;

        for(j = 0; j < CLASSES; j++)
        {
            if((s + i)->attendance[j] == 1)
            {
                (s + i)->present++;
            }
        }

        (s + i)->percentage =
            ((float)(s + i)->present / CLASSES) * 100;
    }
}

// function to display complete report
void displayReport(struct Student s[])
{
    int i;

    printf("\n\n---------- ATTENDANCE REPORT ----------\n");

    printf("\nRoll No\tName\t\tPresent\tPercentage\n");
    printf("-----------------------------------------------\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("%d\t%-15s\t%d/%d\t%.2f%%\n",
               s[i].rollNo,
               s[i].name,
               s[i].present,
               CLASSES,
               s[i].percentage);
    }
}

// function to find students below threshold
void belowThreshold(struct Student s[], float threshold)
{
    int i;
    int found = 0;

    printf("\nStudents having attendance below %.2f%%:\n",
           threshold);

    printf("------------------------------------------\n");

    for(i = 0; i < STUDENTS; i++)
    {
        if(s[i].percentage < threshold)
        {
            printf("%d  %-15s  %.2f%%\n",
                   s[i].rollNo,
                   s[i].name,
                   s[i].percentage);

            found = 1;
        }
    }

    if(found == 0)
    {
        printf("No student is below the attendance threshold.\n");
    }
}

int main()
{
    struct Student students[STUDENTS];

    int choice;
    float threshold = 75.0;

    printf("=========================================\n");
    printf("       STUDENT ATTENDANCE ANALYZER\n");
    printf("=========================================\n");

    // first entering student details
    enterDetails(students);

    do
    {
        printf("\n\n------------- MENU -------------\n");
        printf("1. Enter Attendance\n");
        printf("2. Display Attendance Report\n");
        printf("3. Show Students Below Threshold\n");
        printf("4. Change Attendance Threshold\n");
        printf("5. Exit\n");

        printf("\nCurrent Threshold: %.2f%%\n", threshold);

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                takeAttendance(students);

                calculateAttendance(students);

                printf("\nAttendance entered successfully!\n");

                break;

            case 2:

                calculateAttendance(students);

                displayReport(students);

                break;

            case 3:

                calculateAttendance(students);

                belowThreshold(students, threshold);

                break;

            case 4:

                printf("Enter new attendance threshold: ");
                scanf("%f", &threshold);

                printf("Threshold changed to %.2f%%\n",
                       threshold);

                break;

            case 5:

                printf("\nThank you for using Student Attendance Analyzer!\n");

                break;

            default:

                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 5);

    return 0;
}
