#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    int marks;
};

struct User {
    char username[30];
    char password[30];
    char role[10];     // admin / staff / guest
};

/* ---------- Function Declarations ---------- */
void initCredentials();
int login(struct User *loggedUser);
void adminMenu(struct User u);
void staffMenu(struct User u);
void guestMenu();

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void changePassword(struct User u);

/* ---------- Program Entry ---------- */
int main() {
    struct User loggedUser;

    initCredentials();     // Ensure default admin exists

    printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");

    if (login(&loggedUser)) {
        if (strcmp(loggedUser.role, "admin") == 0)
            adminMenu(loggedUser);
        else if (strcmp(loggedUser.role, "staff") == 0)
            staffMenu(loggedUser);
        else
            guestMenu();
    } else {
        printf("\nInvalid Credentials! Exiting...\n");
    }

    return 0;
}

/* ---------- Create Default Admin if File Missing ---------- */
void initCredentials() {
    FILE *fp = fopen("credentials.txt", "r");
    if (!fp) {
        fp = fopen("credentials.txt", "w");
        fprintf(fp, "admin admin123 admin\n");
        fclose(fp);
        printf("\nDefault Admin Created: username=admin, password=admin123\n");
    } else {
        fclose(fp);
    }
}

/* ---------- LOGIN FUNCTION ---------- */
int login(struct User *loggedUser) {
    char u[30], p[30];
    printf("\nEnter Username: ");
    scanf("%s", u);
    printf("Enter Password: ");
    scanf("%s", p);

    FILE *fp = fopen("credentials.txt", "r");
    if (!fp) return 0;

    struct User temp;
    while (fscanf(fp, "%s %s %s", temp.username, temp.password, temp.role) != EOF) {
        if (strcmp(temp.username, u) == 0 && strcmp(temp.password, p) == 0) {
            *loggedUser = temp;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* ---------- ADMIN MENU ---------- */
void adminMenu(struct User u) {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n2. Display Students\n3. Search Student\n");
        printf("4. Update Student\n5. Delete Student\n6. Change Password\n7. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: changePassword(u); break;
        }
    } while (choice != 7);
}

/* ---------- STAFF MENU ---------- */
void staffMenu(struct User u) {
    int choice;
    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Display Students\n2. Search Student\n3. Change Password\n4. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: changePassword(u); break;
        }
    } while (choice != 4);
}

/* ---------- GUEST MENU ---------- */
void guestMenu() {
    int choice;
    do {
        printf("\n===== GUEST MENU =====\n");
        printf("1. Display Students\n2. Logout\n");
        scanf("%d", &choice);

        if (choice == 1) displayStudents();

    } while (choice != 2);
}

/* ---------- ADD STUDENT ---------- */
void addStudent() {
    struct Student s;

    printf("\nEnter Roll: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Marks: ");
    scanf("%d", &s.marks);

    FILE *fp = fopen("students.txt", "a");
    fprintf(fp, "%d %s %d\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student Added Successfully!\n");
}

/* ---------- DISPLAY ALL STUDENTS ---------- */
void displayStudents() {
    FILE *fp = fopen("students.txt", "r");
    if (!fp) {
        printf("\nNo Records Found.\n");
        return;
    }

    struct Student s;
    printf("\nROLL\tNAME\tMARKS\n");
    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        printf("%d\t%s\t%d\n", s.roll, s.name, s.marks);
    }
    fclose(fp);
}

/* ---------- SEARCH STUDENT ---------- */
void searchStudent() {
    int roll, found = 0;
    printf("\nEnter Roll to search: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    struct Student s;

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == roll) {
            printf("\nRecord Found!\nROLL: %d\nNAME: %s\nMARKS: %d\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) printf("Student Not Found!\n");
}

/* ---------- UPDATE STUDENT ---------- */
void updateStudent() {
    int roll, found = 0;
    printf("\nEnter Roll to Update: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Student s;

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == roll) {
            printf("\nEnter New Name: ");
            scanf("%s", s.name);
            printf("Enter New Marks: ");
            scanf("%d", &s.marks);

            found = 1;
        }
        fprintf(temp, "%d %s %d\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        printf("Record Updated Successfully!\n");
    else
        printf("Student Not Found!\n");
}

/* ---------- DELETE STUDENT ---------- */
void deleteStudent() {
    int roll, found = 0;
    printf("\nEnter Roll to Delete: ");
    scanf("%d", &roll);

    FILE *fp = fopen("students.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Student s;

    while (fscanf(fp, "%d %s %d", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll != roll) {
            fprintf(temp, "%d %s %d\n", s.roll, s.name, s.marks);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        printf("Record Deleted Successfully!\n");
    else
        printf("Student Not Found!\n");
}

/* ---------- CHANGE PASSWORD ---------- */
void changePassword(struct User u) {
    char newpass[30];

    printf("\nEnter New Password: ");
    scanf("%s", newpass);

    FILE *fp = fopen("credentials.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct User tempUser;

    while (fscanf(fp, "%s %s %s",
                  tempUser.username, tempUser.password, tempUser.role) != EOF) {

        if (strcmp(tempUser.username, u.username) == 0) {
            fprintf(temp, "%s %s %s\n", tempUser.username, newpass, tempUser.role);
        } else {
            fprintf(temp, "%s %s %s\n", tempUser.username, tempUser.password, tempUser.role);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("credentials.txt");
    rename("temp.txt", "credentials.txt");

    printf("Password Updated Successfully!\n");
}
