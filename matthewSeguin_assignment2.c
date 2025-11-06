#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// define max amounts for componenets and name length
#define MAX_COMPONENTS 5
#define MAX_NAME_LENGTH 50

// structure for components
typedef struct
{
    char name[MAX_NAME_LENGTH];
    float weight;
    float maxPoints;
    float earnedPoints;
} Component;

// structure for students
typedef struct
{
    char fullName[MAX_NAME_LENGTH];
    Component *components;
    float finalGrade;
} Student;

// function that will check each input given a max and min
int checkInput(int min, float max)
{
    int value;
    while (1)
    {
        scanf(" %d", &value);
        if (value >= min && value <= max)
        {
            return value;
        }
        printf("Invalid input. Enter a value between %d and %f: ", min, max);
    }
}

// function that will calculate the final grade for each student
float calculateFinalGrade(Component *components, int numComponents)
{
    float total = 0;
    for (int i = 0; i < numComponents; i++)
    {
        total += (components[i].earnedPoints / components[i].maxPoints) * (components[i].weight);
    }
    return total;
}

// function to print the letter grade of a mark
void printLetterGrade(float grade)
{
    // assign a letter grade to each mark
    printf("(");
    if (grade <= 49)
    {
        printf("F");
    }
    else if (grade <= 59)
    {
        printf("D");
    }
    else if (grade <= 64)
    {

        printf("C");
    }
    else if (grade <= 69)
    {

        printf("C+");
    }
    else if (grade <= 74)
    {

        printf("B");
    }
    else if (grade <= 79)
    {

        printf("B+");
    }
    else if (grade <= 84)
    {

        printf("A-");
    }
    else if (grade <= 89)
    {

        printf("A");
    }
    else
    {
        printf("A+");
    }
    printf(")\n");
}

// function that will compare two grades
int compareGrades(const void *a, const void *b)
{
    float gradeA = ((Student *)a)->finalGrade;
    float gradeB = ((Student *)b)->finalGrade;
    if (gradeA < gradeB)
        return 1;
    if (gradeA > gradeB)
        return -1;
    return 0;
}

// function to calculate and print the stats for the students
void printStatistics(Student *students, int numStudents)
{
    float sum = 0;

    // calculate the sum of all grades and print the grade for each student
    for (int i = 0; i < numStudents; i++)
    {
        printf("%s - %d%% ", students[i].fullName, (int)(round(students[i].finalGrade)));
        printLetterGrade(students[i].finalGrade);
        sum += students[i].finalGrade;
    }

    // print the average of all the grades
    printf("\nAverage Grade: %d%%\n", (int)(round(sum / numStudents)));

    // sort students for max and median
    qsort(students, numStudents, sizeof(Student), compareGrades);

    // print the maximum
    printf("\nMaximum Grade: %d%% by %s\n", (int)(round(students[0].finalGrade)), students[0].fullName);

    // print the median
    if (numStudents % 2 == 1)
    {
        printf("\nMedian Grade: %d%%\n\n", (int)(round(students[numStudents / 2].finalGrade)));
    }
    else
    {
        float median = (students[numStudents / 2 - 1].finalGrade + students[numStudents / 2].finalGrade) / 2;
        printf("\nMedian Grade: %d%%\n\n", (int)(round(median)));
    }
}

// function to sort and print students in descending order
void sortAndPrintStudents(Student *students, int numStudents)
{
    printf("\n-- Sorting Students... --\n");

    // bubble sort to sort students in descending order
    for (int x = 0; x < numStudents - 1; x++)
    {
        for (int j = 0; j < numStudents - x - 1; j++)
        {
            if (students[j].finalGrade < students[j + 1].finalGrade)
            {
                // Swap students[j] and students[j + 1]
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    // print sorted students
    for (int i = 0; i < numStudents; i++)
    {
        printf("%d. %s - %d%% ", i + 1, students[i].fullName, (int)(round(students[i].finalGrade)));
        printLetterGrade(students[i].finalGrade);
    }
}

// function to search for a student by name
void searchStudent(Student *students, int numStudents)
{
    char searchName[MAX_NAME_LENGTH];
    int found = 0;

    printf("\nEnter the full name of the student to search: ");
    scanf(" %49[^\n]", searchName);

    for (int i = 0; i < numStudents; i++)
    {
        if (strcmp(students[i].fullName, searchName) == 0)
        {
            printf("Result: %s - %d%% ", students[i].fullName, (int)(round(students[i].finalGrade)));
            printLetterGrade(students[i].finalGrade);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nStudent \"%s\" not found.\n", searchName);
    }
}

// function to get each of the components
void inputComponents(Component *components, int numComponents)
{
    int totalWeight = 0;
    while (totalWeight != 100)
    {
        totalWeight = 0;
        for (int x = 0; x < numComponents; x++)
        {
            printf("Component #%d: ", x + 1);
            scanf(" %49[^\n]", components[x].name);
            printf("Weight: ");
            components[x].weight = checkInput(0, 100);
            totalWeight += components[x].weight;
            printf("Max Points: ");
            components[x].maxPoints = checkInput(1, 100);
        }

        if (totalWeight != 100)
        {
            printf("Total Weight Invalid. Please try again.\n");
        }
    }
}

// function to input scores for one student
void inputStudentScores(Student *student, int numComponents)
{
    for (int i = 0; i < numComponents; i++)
    {
        printf("Score for %s: ", student->components[i].name);
        student->components[i].earnedPoints = checkInput(0, student->components[i].maxPoints);
    }
    student->finalGrade = calculateFinalGrade(student->components, numComponents);
}

int main(void)
{
    bool first = true;
    int count = 0;
    int choice;
    Student *students = NULL;

    do
    {
        puts("======================================\nWeighted Grade Calculation Program\n======================================");
        puts("1. Single Student");
        puts("2. Multiple Students");
        puts("3. Sort Students (Descending order)");
        puts("4. Search for a specific student");
        puts("5. Exit");
        printf("Enter your choice (1,2,3,4,5): ");
        choice = checkInput(1, 5);

        if (choice == 1 || choice == 2)
        {
            int numComponents;
            printf("Number of components: ");
            numComponents = checkInput(1, MAX_COMPONENTS);

            // allocate and input components
            Component *components = malloc(sizeof(Component) * numComponents);
            inputComponents(components, numComponents);

            if (choice == 1)
            {
                Student student;
                student.components = malloc(sizeof(Component) * numComponents);
                memcpy(student.components, components, sizeof(Component) * numComponents);
                printf("Enter student's full name: ");
                scanf(" %49[^\n]", student.fullName);
                inputStudentScores(&student, numComponents);
                printf("\n-- Summary of Scores --\n");
                printf("\nFinal Grade for %s: %.2f%% ", student.fullName, student.finalGrade);
                printLetterGrade(student.finalGrade);

                free(student.components);
            }
            else if (choice == 2)
            {
                // free old students if they exist
                if (!first)
                {
                    for (int i = 0; i < count; i++)
                    {
                        free(students[i].components);
                    }
                    free(students);
                    students = NULL;
                    count = 0;
                }

                char addMore;
                do
                {
                    students = realloc(students, sizeof(Student) * (count + 1));
                    printf("\nEnter full name of Student #%d: ", count + 1);
                    scanf(" %49[^\n]", students[count].fullName);
                    students[count].components = malloc(sizeof(Component) * numComponents);
                    memcpy(students[count].components, components, sizeof(Component) * numComponents);
                    inputStudentScores(&students[count], numComponents);
                    count++;

                    printf("Add another student? (y/n): ");
                    scanf(" %c", &addMore);
                } while (addMore == 'y' || addMore == 'Y');

                printf("\n-- Class Summary --\n");
                printStatistics(students, count);
            }

            free(components);
            first = false;
        }
        else if (choice == 3)
        {
            if (first)
            {
                printf("Invalid option as you have not entered any student info.\n");
            }
            else
            {
                sortAndPrintStudents(students, count);
            }
        }
        else if (choice == 4)
        {
            if (first)
            {
                printf("Invalid option as you have not entered any student info.\n");
            }
            else
            {
                searchStudent(students, count);
            }
        }
    } while (choice != 5);

    // free students and their components before exiting
    if (!first)
    {
        for (int i = 0; i < count; i++)
        {
            free(students[i].components);
        }
        free(students);
    }

    printf("\n--- HAVE A GOOD DAY! ---\n");
    printf("========================\n");
}