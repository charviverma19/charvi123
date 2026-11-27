#include <stdio.h>
#include <string.h>

#define STUDENTS 10
#define CLASSES 5

// Structure for storing student details
struct Student
{
    int rollNo;
    char name[30];
    int attendance[CLASSES];
    int presentCount;
    float percentage;
};

// Function to enter student details
void enterStudentDetails(struct Student s[])
{
    int i, j;

    printf("\n----- ENTER STUDENT DETAILS -----\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("Enter Roll Number: ");
        scanf("%d", &s[i].rollNo);
        getchar(); // Clear newline from buffer

        printf("Enter Name: ");
        fgets(s[i].name, sizeof(s[i].name), stdin);

        // Remove trailing newline
        s[i].name[strcspn(s[i].name, "\n")] = '\0';

        for(j = 0; j < CLASSES; j++)
        {
            s[i].attendance[j] = 0;
        }

        s[i].presentCount = 0;
        s[i].percentage = 0;
    }
}

// Function to mark attendance
void markAttendance(struct Student s[])
{
    int i, j, value;

    printf("\n----- MARK ATTENDANCE -----\n");
    printf("Enter 1 for Present and 0 for Absent\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("\nAttendance of %s\n", s[i].name);

        for(j = 0; j < CLASSES; j++)
        {
            do
            {
                printf("Class %d: ", j + 1);
                scanf("%d", &value);

                if(value != 0 && value != 1)
                {
                    printf("Please enter only 0 or 1.\n");
                }

            } while(value != 0 && value != 1);

            s[i].attendance[j] = value;
        }
    }
}

// Function to calculate attendance
void calculateAttendance(struct Student s[])
{
    int i, j;

    for(i = 0; i < STUDENTS; i++)
    {
        s[i].presentCount = 0;

        for(j = 0; j < CLASSES; j++)
        {
            if(s[i].attendance[j] == 1)
            {
                s[i].presentCount++;
            }
        }

        s[i].percentage =
            ((float)s[i].presentCount / CLASSES) * 100;
    }
}

// Function to display attendance report
void showReport(struct Student s[], float threshold)
{
    int i, j;
    int found = 0;

    calculateAttendance(s);

    printf("\n\n================ ATTENDANCE REPORT ================\n");
    printf("Roll\tName\t\tAttendance\tPresent\tPercentage\n");
    printf("-------------------------------------------------------------\n");

    for(i = 0; i < STUDENTS; i++)
    {
        printf("%d\t%-15s\t", s[i].rollNo, s[i].name);

        for(j = 0; j < CLASSES; j++)
        {
            if(s[i].attendance[j] == 1)
                printf("P ");
            else
                printf("A ");
        }

        printf("\t%d\t%.2f%%\n",
               s[i].presentCount,
               s[i].percentage);
    }

    printf("\nStudents below %.2f%% attendance:\n", threshold);
    printf("------------------------------------\n");

    for(i = 0; i < STUDENTS; i++)
    {
        if(s[i].percentage < threshold)
        {
            printf("Roll No: %d | Name: %s | %.2f%%\n",
                   s[i].rollNo,
                   s[i].name,
                   s[i].percentage);

            found = 1;
        }
    }

    if(!found)
    {
        printf("No student is below the attendance threshold.\n");
    }
}

// Main Function
int main()
{
    struct Student students[STUDENTS];

    int choice;
    float threshold = 75.0;

    printf("========================================\n");
    printf("      STUDENT ATTENDANCE ANALYZER\n");
    printf("========================================\n");

    enterStudentDetails(students);

    do
    {
        printf("\n\n------------- MENU -------------\n");
        printf("1. Mark Attendance\n");
        printf("2. Show Attendance Report\n");
        printf("3. Change Attendance Threshold\n");
        printf("4. Exit\n");

        printf("\nCurrent Threshold = %.2f%%\n", threshold);

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            while(getchar() != '\n');
            choice = 0;
            continue;
        }

        switch(choice)
        {
            case 1:
                markAttendance(students);
                calculateAttendance(students);

                printf("\nAttendance recorded successfully!\n");
                break;

            case 2:
                showReport(students, threshold);
                break;

            case 3:
                printf("Enter new attendance threshold (0 - 100): ");
                scanf("%f", &threshold);

                if(threshold < 0 || threshold > 100)
                {
                    printf("Invalid threshold! Reset to 75%%.\n");
                    threshold = 75.0;
                }
                else
                {
                    printf("Threshold changed to %.2f%%\n",
                           threshold);
                }

                break;

            case 4:
                printf("\nThank you for using the program!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while(choice != 4);

    return 0;
}
