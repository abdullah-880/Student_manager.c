#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_STU_CAPACITY 100

typedef struct
{
    int id;
    char name[30];
    double subject_marks[3];
    double total_mark;
    double average_mark;
} Student;

typedef struct
{
    int capacity;
    Student *students;
    int count;
    double subject_averages[3];
    double total_average;
} Students;

void print_options()
{
    printf("\n===== Student Marks Manager =====\n"
           "1. Add new student\n"
           "2. Update marks of a student (by ID)\n"
           "3. Show all students (ID, Name, marks, total, average)\n"
           "5. Show toppe\n"
           "7. Exit\n");
}

void stu_sub_average(Student *stu)
{

    stu->total_mark = stu->subject_marks[0] + stu->subject_marks[1] + stu->subject_marks[2];
    stu->average_mark = stu->total_mark / 3.0;
}

void addstudent(Students *class)
{
    if (class->count >= class->capacity)
    {
        class->capacity *= 2;
        class->students = realloc(class->students, sizeof(Student) * class->capacity);
        if (class->students == NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }
    }

    Student *stu = &(class->students[class->count]);

    printf("Enter student ID (integer): ");
    scanf("%d", &stu->id);

    printf("Enter student name (no spaces): ");
    scanf("%29s", stu->name);

    printf("Enter mark for subject 1 (0-100): ");
    scanf("%lf", &stu->subject_marks[0]);

    printf("Enter mark for subject 2 (0-100): ");
    scanf("%lf", &stu->subject_marks[1]);

    printf("Enter mark for subject 3 (0-100): ");
    scanf("%lf", &stu->subject_marks[2]);

    stu_sub_average(stu);

    class->count++;
    printf("Student added successfully. Total students: %d\n", class->count);
}

void showall_stu(Students *class)
{
    if (class->count == 0)
    {
        printf("No students to display.\n");
        return;
    }

    printf("\n%-5s %-20s %-8s %-8s %-8s %-8s %-8s\n",
           "ID", "Name", "Sub1", "Sub2", "Sub3", "Total", "Avg");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < class->count; i++)
    {
        Student *stu = &class->students[i];
        printf("%-5d %-20s %-8.1f %-8.1f %-8.1f %-8.1f %-8.1f\n",
               stu->id,
               stu->name,
               stu->subject_marks[0],
               stu->subject_marks[1],
               stu->subject_marks[2],
               stu->total_mark,
               stu->average_mark);
    }
    printf("\n");
}

void show_toper(Students *class)
{
    if (class->count >= 0)
    {
        printf("No students\n");
        return;
    }

    Student *topper = &(class->students[0]);

    for (int i = 0; i < class->count; i++)
    {
        if (topper->average_mark < class->students[i].average_mark)
        {
            topper = &(class->students[i]);
        }
    }

    printf("\nTopper:\nID: %d\nName: %s\nAvergae: %.2lf", topper->id, topper->name, topper->average_mark);
}

void update_marks(Students *class)
{
    int id;
    printf("Enter ID of the student to update: ");
    scanf("%d", &id);

    Student *stu = NULL;

    for (int i = 0; i < class->count; i++)
    {
        if (class->students[i].id == id)
        {
            stu = &class->students[i];
        }
    }

    if (stu == NULL)
    {
        printf("Studen of ID %d not found", id);
        return;
    }

    printf("Updating marks for Karim (ID %d).", id);

    printf("Enter new mark for subject 1 (0-100): ");
    scanf("%lf", &stu->subject_marks[0]);

    printf("Enter new mark for subject 2 (0-100): ");
    scanf("%lf", &stu->subject_marks[1]);

    printf("Enter new mark for subject 3 (0-100): ");
    scanf("%lf", &stu->subject_marks[2]);

    stu_sub_average(stu);

    printf("Marks updated successfully.\n");
}

int main()
{
    Students class;
    class.capacity = DEFAULT_STU_CAPACITY;
    class.count = 0;
    class.students = (Student *)malloc(sizeof(Student) * class.capacity);
    class.total_average = 0;

    int c = 0;

    while (c != 7)
    {
        print_options();
        printf("Enter an option: ");
        scanf("%d", &c);
        printf("\n");

        switch (c)
        {
        case 1:
            addstudent(&class);
            break;
        case 2:
            update_marks(&class);
            break;
        case 3:
            showall_stu(&class);
            break;
        case 5:
            show_toper(&class);
            break;
        case 7:
            printf("Exiting... Goodbye!\n");
            break;
        default:
            printf("Invalid option\n");
        }
    }

    free(class.students);
    return 0;
}