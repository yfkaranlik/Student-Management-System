#include <stdio.h>
#include <string.h>
#define MAX_STUDENTS 100
#define NAME_LEN 52
#define PART_LEN 26
#define NUM_EXAMS 3
int read_line(const char *prompt, char *dest, int size)
{
    int len;
    int ch;
    printf("%s", prompt);
    if (fgets(dest, size, stdin) == NULL)
    {
        return -1;
    }
    len = (int)strlen(dest);
    if (len > 0 && dest[len - 1] == '\n')
    {
        dest[len - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            return -2;
        }
    }
    return 1;
}
int read_int(const char *prompt, int *value)
{
    char line[128];
    char extra;
    int result = read_line(prompt, line, sizeof(line));
    if (result != 1)
    {
        return result;
    }
    if (sscanf(line, " %d %c", value, &extra) != 1)
    {
        return 0;
    }
    return 1;
}
int read_float(const char *prompt, float *value)
{
    char line[128];
    char extra;
    int result = read_line(prompt, line, sizeof(line));
    if (result != 1)
    {
        return result;
    }
    if (sscanf(line, " %f %c", value, &extra) != 1)
    {
        return 0;
    }
    return 1;
}
int find_by_id(int *ids, int count, int id)
{
    int i;
    for (i = 0; i < count; i++)
    {
        if (ids[i] == id)
        {
            return i;
        }
    }
    return -1;
}
void to_lower_simple(char *dest, const char *src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        if (src[i] >= 'A' && src[i] <= 'Z')
        {
            dest[i] = src[i] + ('a' - 'A');
        }
        else
        {
            dest[i] = src[i];
        }
        i++;
    }
    dest[i] = '\0';
}
float calc_average(float *grades)
{
    float sum = 0.0f;
    int i;
    for (i = 0; i < NUM_EXAMS; i++)
    {
        sum += grades[i];
    }
    return sum / NUM_EXAMS;
}
void print_header(void)
{
    printf("%-10s %-52s %6s %6s %6s %8s\n", "ID", "Full Name", "Exam 1", "Exam 2", "Exam 3", "Average");
    printf("------------------------------------------------------------------\n");
}
void print_student(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int idx)
{
    printf("%-10d %-52s %6.1f %6.1f %6.1f %8.2f\n", ids[idx], names[idx], grades[idx][0], grades[idx][1], grades[idx][2], averages[idx]);
}
void add_student(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int *count)
{
    int id, i;
    char first[PART_LEN];
    char last[PART_LEN];
    char full_name[NAME_LEN];
    float temp_grades[NUM_EXAMS];
    if (*count >= MAX_STUDENTS)
    {
        printf("Student list is full.\n");
        return;
    }
    if (read_int("Student ID: ", &id) != 1 || id <= 0)
    {
        printf("Invalid ID. Please enter a positive integer.\n");
        return;
    }
    if (find_by_id(ids, *count, id) != -1)
    {
        printf("This student ID already exists.\n");
        return;
    }
    if (read_line("First name: ", first, PART_LEN) != 1 ||
        first[0] == '\0')
    {
        printf("Invalid first name.\n");
        return;
    }
    if (read_line("Last name: ", last, PART_LEN) != 1 ||
        last[0] == '\0')
    {
        printf("Invalid last name.\n");
        return;
    }
    strcpy(full_name, first);
    strcat(full_name, " ");
    strcat(full_name, last);
    printf("Enter three exam grades (0-100):\n");
    for (i = 0; i < NUM_EXAMS; i++)
    {
        if (read_float("Grade: ", &temp_grades[i]) != 1 ||
            !(temp_grades[i] >= 0.0f &&
              temp_grades[i] <= 100.0f))
        {
            printf("Invalid grade. Student was not added.\n");
            return;
        }
    }
    ids[*count] = id;
    strcpy(names[*count], full_name);
    for (i = 0; i < NUM_EXAMS; i++)
    {
        grades[*count][i] = temp_grades[i];
    }
    averages[*count] = calc_average(grades[*count]);
    (*count)++;
    printf("Student added successfully.\n");
}
void list_students(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int count)
{
    int i;
    if (count == 0)
    {
        printf("No students registered yet.\n");
        return;
    }
    print_header();
    for (i = 0; i < count; i++)
    {
        print_student(ids, names, grades, averages, i);
    }
}
void best_and_worst(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int count)
{
    int i;
    int best = 0;
    int worst = 0;
    if (count == 0)
    {
        printf("No students registered yet.\n");
        return;
    }
    for (i = 1; i < count; i++)
    {
        if (averages[i] > averages[best])
        {
            best = i;
        }
        if (averages[i] < averages[worst])
        {
            worst = i;
        }
    }
    printf("\nHighest average:\n");
    print_header();
    print_student(ids, names, grades, averages, best);
    printf("\nLowest average:\n");
    print_header();
    print_student(ids, names, grades, averages, worst);
}
void search_by_id(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int count)
{
    int id;
    int idx;
    if (read_int("Enter student ID: ", &id) != 1)
    {
        printf("Invalid ID.\n");
        return;
    }
    idx = find_by_id(ids, count, id);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    print_header();
    print_student(ids, names, grades, averages, idx);
}
void search_by_name(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int count)
{
    char query[NAME_LEN];
    char query_low[NAME_LEN];
    char name_low[NAME_LEN];
    int i;
    int found = 0;
    if (read_line("Enter full name: ", query, NAME_LEN) != 1 ||
        query[0] == '\0')
    {
        printf("Invalid name.\n");
        return;
    }
    to_lower_simple(query_low, query);
    for (i = 0; i < count; i++)
    {
        to_lower_simple(name_low, names[i]);
        if (strcmp(name_low, query_low) == 0)
        {
            if (!found)
            {
                print_header();
            }
            print_student(ids, names, grades, averages, i);
            found = 1;
        }
    }
    if (!found)
    {
        printf("Student not found.\n");
    }
}
void update_student(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int count)
{
    int id, idx;
    int new_id;
    int update_grades;
    int i;
    char first[PART_LEN];
    char last[PART_LEN];
    char temp_name[NAME_LEN];
    float temp_grades[NUM_EXAMS];
    if (read_int("Enter student ID to update: ", &id) != 1)
    {
        printf("Invalid ID.\n");
        return;
    }
    idx = find_by_id(ids, count, id);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    printf("\nUpdating student: %s\n", names[idx]);

    if (read_int("New ID (0 to keep current ID): ", &new_id) != 1 || new_id < 0)
    {
        printf("Invalid ID.\n");
        return;
    }
    if (new_id != 0 && new_id != ids[idx] && find_by_id(ids, count, new_id) != -1)
    {
        printf("This student ID is already in use.\n");
        return;
    }
    strcpy(temp_name, names[idx]);
    if (read_line("New first name (Enter to keep current name): ", first, PART_LEN) != 1)
    {
        printf("Invalid name input.\n");
        return;
    }
    if (first[0] != '\0')
    {
        if (read_line("New last name: ", last, PART_LEN) != 1 || last[0] == '\0')
        {
            printf("Invalid last name.\n");
            return;
        }
        strcpy(temp_name, first);
        strcat(temp_name, " ");
        strcat(temp_name, last);
    }
    if (read_int("Update exam grades? (1 = Yes / 0 = No): ", &update_grades) != 1 || (update_grades != 0 && update_grades != 1))
    {
        printf("Invalid choice.\n");
        return;
    }
    if (update_grades == 1)
    {
        printf("Enter three new grades (0-100):\n");
        for (i = 0; i < NUM_EXAMS; i++)
        {
            if (read_float("Grade: ", &temp_grades[i]) != 1 ||
                !(temp_grades[i] >= 0.0f &&
                  temp_grades[i] <= 100.0f))
            {
                printf("Invalid grade. No changes were saved.\n");
                return;
            }
        }
    }
    if (new_id != 0)
    {
        ids[idx] = new_id;
    }
    strcpy(names[idx], temp_name);
    if (update_grades == 1)
    {
        for (i = 0; i < NUM_EXAMS; i++)
        {
            grades[idx][i] = temp_grades[i];
        }
        averages[idx] = calc_average(grades[idx]);
    }
    printf("Student information updated successfully.\n");
}
void delete_student(int *ids, char names[][NAME_LEN], float grades[][NUM_EXAMS], float *averages, int *count)
{
    int id;
    int idx;
    int i, j;
    int confirm;
    if (read_int("Enter student ID to delete: ", &id) != 1)
    {
        printf("Invalid ID.\n");
        return;
    }
    idx = find_by_id(ids, *count, id);
    if (idx == -1)
    {
        printf("Student not found.\n");
        return;
    }
    printf("Delete student: %s? (1 = Yes / 0 = No): ", names[idx]);
    if (read_int("", &confirm) != 1 ||
        (confirm != 0 && confirm != 1))
    {
        printf("Invalid choice.\n");
        return;
    }
    if (confirm == 0)
    {
        printf("Deletion cancelled.\n");
        return;
    }
    for (i = idx; i < *count - 1; i++)
    {
        ids[i] = ids[i + 1];
        strcpy(names[i], names[i + 1]);
        for (j = 0; j < NUM_EXAMS; j++)
        {
            grades[i][j] = grades[i + 1][j];
        }
        averages[i] = averages[i + 1];
    }
    (*count)--;
    printf("Student deleted successfully.\n");
}
void print_menu(void)
{
    printf("\n========== STUDENT MANAGEMENT SYSTEM ==========\n");
    printf("1. Add student\n");
    printf("2. List all students\n");
    printf("3. Show highest and lowest averages\n");
    printf("4. Search student by ID\n");
    printf("5. Search student by name\n");
    printf("6. Update student information\n");
    printf("7. Delete student\n");
    printf("0. Exit\n");
    printf("================================================\n");
}
int main(void)
{
    int ids[MAX_STUDENTS];
    char names[MAX_STUDENTS][NAME_LEN];
    float grades[MAX_STUDENTS][NUM_EXAMS];
    float averages[MAX_STUDENTS];
    int count = 0;
    int choice = -1;
    int result;
    do
    {
        print_menu();
        result = read_int("Enter your choice: ", &choice);
        if (result == -1)
        {
            printf("\nInput closed. Exiting program.\n");
            break;
        }
        if (result != 1)
        {
            choice = -1;
            printf("Invalid input. Please enter a menu number.\n");
            continue;
        }
        switch (choice)
        {
        case 1:
            add_student(ids, names, grades, averages, &count);
            break;
        case 2:
            list_students(ids, names, grades, averages, count);
            break;
        case 3:
            best_and_worst(ids, names, grades, averages, count);
            break;
        case 4:
            search_by_id(ids, names, grades, averages, count);
            break;
        case 5:
            search_by_name(ids, names, grades, averages, count);
            break;
        case 6:
            update_student(ids, names, grades, averages, count);
            break;
        case 7:
            delete_student(ids, names, grades, averages, &count);
            break;
        case 0:
            printf("Thank you for using the Student Management System.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    return 0;
}