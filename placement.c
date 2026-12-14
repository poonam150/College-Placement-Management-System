
#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50], course[30], email[50], skills[100];
    char company[50], interviewDate[20], status[20];
};

struct Company {
    char name[50], role[40], eligibility[50], package[20];
};

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readText(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

// 1. Add student record
void addStudent() {
    FILE *fp = fopen("students.dat", "ab");
    struct Student s;

    if (fp == NULL) {
        printf("Unable to open student file.\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    clearInput();

    printf("Enter Name: ");
    readText(s.name, sizeof(s.name));

    printf("Enter Course: ");
    readText(s.course, sizeof(s.course));

    printf("Enter Email: ");
    readText(s.email, sizeof(s.email));

    printf("Enter Skills: ");
    readText(s.skills, sizeof(s.skills));

    strcpy(s.company, "Not Assigned");
    strcpy(s.interviewDate, "Not Scheduled");
    strcpy(s.status, "Pending");

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("\nStudent registered successfully!\n");
}

// 2. Display student records
void viewStudents() {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        printf("\nID: %d\nName: %s\nCourse: %s\n",
               s.id, s.name, s.course);
        printf("Email: %s\nSkills: %s\n",
               s.email, s.skills);
        printf("Company: %s\nInterview: %s\nStatus: %s\n",
               s.company, s.interviewDate, s.status);
    }

    fclose(fp);
}

// 3. Add company record
void addCompany() {
    FILE *fp = fopen("companies.dat", "ab");
    struct Company c;

    if (fp == NULL) {
        printf("Unable to open company file.\n");
        return;
    }

    printf("Enter Company Name: ");
    readText(c.name, sizeof(c.name));

    printf("Enter Job Role: ");
    readText(c.role, sizeof(c.role));

    printf("Enter Eligibility Criteria: ");
    readText(c.eligibility, sizeof(c.eligibility));

    printf("Enter Package: ");
    readText(c.package, sizeof(c.package));

    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);

    printf("\nCompany added successfully!\n");
}

// 4. Display company records
void viewCompanies() {
    FILE *fp = fopen("companies.dat", "rb");
    struct Company c;

    if (fp == NULL) {
        printf("No company records found.\n");
        return;
    }

    printf("\n--- Company Records ---\n");

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        printf("\nCompany: %s\nRole: %s\n",
               c.name, c.role);
        printf("Eligibility: %s\nPackage: %s\n",
               c.eligibility, c.package);
    }

    fclose(fp);
}

// 5. Search and update placement details
void updatePlacement() {
    FILE *fp = fopen("students.dat", "rb+");
    struct Student s;
    int id, found = 0;

    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (s.id == id) {
            found = 1;

            printf("Enter Company Name: ");
            readText(s.company, sizeof(s.company));

            printf("Enter Interview Date: ");
            readText(s.interviewDate, sizeof(s.interviewDate));

            printf("Enter Placement Status (Selected/Not Selected/Pending): ");
            readText(s.status, sizeof(s.status));

            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("\nPlacement record updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student ID not found.\n");

    fclose(fp);
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== COLLEGE PLACEMENT MANAGEMENT SYSTEM =====\n");
        printf("1. Register Student\n");
        printf("2. View Students\n");
        printf("3. Add Company\n");
        printf("4. View Companies\n");
        printf("5. Search and Update Placement Details\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            clearInput();
            continue;
        }

        clearInput();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                addCompany();
                break;
            case 4:
                viewCompanies();
                break;
            case 5:
                updatePlacement();
                break;
            case 0:
                printf("Thank you for using the system!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
