#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    int sub1, sub2, sub3;
    int total;
    float avg;
    int used; // flag to indicate this slot is used
} Student;

Student students[MAX_STUDENTS];

int student_count = 0;

/* Utility to read an integer with prompt */
int read_int(const char *prompt) {
    int x;
    char line[128];
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) {
            clearerr(stdin);
            continue;
        }
        if (sscanf(line, "%d", &x) == 1) return x;
        printf("Invalid input. Please enter an integer.\n");
    }
}

/* Utility to read a string (single line) */
void read_string(const char *prompt, char *out, int maxlen) {
    char line[256];
    printf("%s", prompt);
    if (!fgets(line, sizeof(line), stdin)) {
        out[0] = '\0';
        return;
    }
    // remove trailing newline
    size_t ln = strlen(line);
    if (ln > 0 && line[ln-1] == '\n') line[ln-1] = '\0';
    strncpy(out, line, maxlen-1);
    out[maxlen-1] = '\0';
}

/* Find index by ID, return -1 if not found */
int find_student_index_by_id(int id) {
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (students[i].used && students[i].id == id) return i;
    }
    return -1;
}

/* Calculate total and avg for a student */
void calc_total_avg(Student *s) {
    s->total = s->sub1 + s->sub2 + s->sub3;
    s->avg = s->total / 3.0f;
}

/* Add new student */
void add_new_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Student storage full (%d). Cannot add more.\n", MAX_STUDENTS);
        return;
    }

    int id = read_int("Enter student ID (integer): ");
    if (find_student_index_by_id(id) != -1) {
        printf("A student with ID %d already exists. Use Update option instead.\n", id);
        return;
    }

    char name[NAME_LEN];
    read_string("Enter student name: ", name, NAME_LEN);

    int s1, s2, s3;
    while (1) {
        s1 = read_int("Enter mark for Subject 1 (0-100): ");
        if (s1 < 0 || s1 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }
    while (1) {
        s2 = read_int("Enter mark for Subject 2 (0-100): ");
        if (s2 < 0 || s2 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }
    while (1) {
        s3 = read_int("Enter mark for Subject 3 (0-100): ");
        if (s3 < 0 || s3 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }

    // find first free slot
    int idx = -1;
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (!students[i].used) { idx = i; break; }
    }
    if (idx == -1) {
        printf("Unexpected error: no free slot found.\n");
        return;
    }

    students[idx].id = id;
    strncpy(students[idx].name, name, NAME_LEN-1);
    students[idx].name[NAME_LEN-1] = '\0';
    students[idx].sub1 = s1;
    students[idx].sub2 = s2;
    students[idx].sub3 = s3;
    calc_total_avg(&students[idx]);
    students[idx].used = 1;
    student_count++;

    printf("Student added successfully.\n");
}

/* Update marks for existing student */
void update_marks() {
    if (student_count == 0) { printf("No students available to update.\n"); return; }

    int id = read_int("Enter student ID to update: ");
    int idx = find_student_index_by_id(id);
    if (idx == -1) {
        printf("Student with ID %d not found.\n", id);
        return;
    }

    printf("Updating marks for %s (ID: %d)\n", students[idx].name, students[idx].id);

    int s1, s2, s3;
    while (1) {
        s1 = read_int("Enter new mark for Subject 1 (0-100): ");
        if (s1 < 0 || s1 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }
    while (1) {
        s2 = read_int("Enter new mark for Subject 2 (0-100): ");
        if (s2 < 0 || s2 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }
    while (1) {
        s3 = read_int("Enter new mark for Subject 3 (0-100): ");
        if (s3 < 0 || s3 > 100) { printf("Marks must be between 0 and 100.\n"); continue; }
        break;
    }

    students[idx].sub1 = s1;
    students[idx].sub2 = s2;
    students[idx].sub3 = s3;
    calc_total_avg(&students[idx]);

    printf("Marks updated successfully for ID %d.\n", id);
}

/* Display header for table */
void print_table_header() {
    printf("+----+---------------------------+------+------+------+------+--------+\n");
    printf("| ID | Name                      | Sub1 | Sub2 | Sub3 | Total | Avg    |\n");
    printf("+----+---------------------------+------+------+------+------+--------+\n");
}

/* Display all students */
void display_all_students() {
    if (student_count == 0) {
        printf("No students to display.\n");
        return;
    }
    print_table_header();
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (!students[i].used) continue;
        printf("|%4d| %-25s | %4d | %4d | %4d | %5d | %6.2f |\n",
               students[i].id,
               students[i].name,
               students[i].sub1,
               students[i].sub2,
               students[i].sub3,
               students[i].total,
               students[i].avg);
    }
    printf("+----+---------------------------+------+------+------+------+--------+\n");
}

/* Show class statistics */
void show_class_statistics() {
    if (student_count == 0) {
        printf("No students. Cannot compute statistics.\n");
        return;
    }
    long sum1 = 0, sum2 = 0, sum3 = 0;
    long sumTotal = 0;
    int count = 0;
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (!students[i].used) continue;
        sum1 += students[i].sub1;
        sum2 += students[i].sub2;
        sum3 += students[i].sub3;
        sumTotal += students[i].total;
        count++;
    }
    double avg1 = sum1 / (double)count;
    double avg2 = sum2 / (double)count;
    double avg3 = sum3 / (double)count;
    double overall_avg = (sumTotal / (double)count) / 3.0; // or average of student avgs
    printf("Class Statistics (for %d students):\n", count);
    printf("Subject 1 average: %.2f\n", avg1);
    printf("Subject 2 average: %.2f\n", avg2);
    printf("Subject 3 average: %.2f\n", avg3);
    printf("Overall class average (per subject basis): %.2f\n", overall_avg);
}

/* Show topper */
void show_topper() {
    if (student_count == 0) {
        printf("No students. Cannot find topper.\n");
        return;
    }
    int top_idx = -1;
    float top_avg = -1.0f;
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (!students[i].used) continue;
        if (students[i].avg > top_avg) {
            top_avg = students[i].avg;
            top_idx = i;
        }
    }
    if (top_idx == -1) {
        printf("No topper found (unexpected).\n");
        return;
    }
    printf("Topper:\n");
    printf("ID: %d\nName: %s\nSub1: %d  Sub2: %d  Sub3: %d\nTotal: %d  Avg: %.2f\n",
           students[top_idx].id,
           students[top_idx].name,
           students[top_idx].sub1,
           students[top_idx].sub2,
           students[top_idx].sub3,
           students[top_idx].total,
           students[top_idx].avg);
}

/* Save report to file */
void save_report_to_file() {
    if (student_count == 0) {
        printf("No students. Nothing to save.\n");
        return;
    }
    FILE *fp = fopen("students_report.txt", "w");
    if (!fp) {
        perror("Failed to open file for writing");
        return;
    }

    fprintf(fp, "+----+---------------------------+------+------+------+------+--------+\n");
    fprintf(fp, "| ID | Name                      | Sub1 | Sub2 | Sub3 | Total | Avg    |\n");
    fprintf(fp, "+----+---------------------------+------+------+------+------+--------+\n");
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        if (!students[i].used) continue;
        fprintf(fp, "|%4d| %-25s | %4d | %4d | %4d | %5d | %6.2f |\n",
                students[i].id,
                students[i].name,
                students[i].sub1,
                students[i].sub2,
                students[i].sub3,
                students[i].total,
                students[i].avg);
    }
    fprintf(fp, "+----+---------------------------+------+------+------+------+--------+\n");

    fclose(fp);
    printf("Report saved to students_report.txt\n");
}

/* Print menu */
void print_menu() {
    printf("\n--- Student Management Menu ---\n");
    printf("1. Add New Student\n");
    printf("2. Update Marks\n");
    printf("3. Display All Students\n");
    printf("4. Show Class Statistics\n");
    printf("5. Show Topper\n");
    printf("6. Save Report to File\n");
    printf("7. Exit\n");
}

/* Initialize storage */
void init_students() {
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        students[i].used = 0;
    }
}

int main() {
    init_students();
    while (1) {
        print_menu();
        int choice = read_int("Enter choice (1-7): ");
        switch (choice) {
            case 1:
                add_new_student();
                break;
            case 2:
                update_marks();
                break;
            case 3:
                display_all_students();
                break;
            case 4:
                show_class_statistics();
                break;
            case 5:
                show_topper();
                break;
            case 6:
                save_report_to_file();
                break;
            case 7:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please choose 1-7.\n");
        }
    }
    return 0;
}