#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_STUDENTS "students.txt"
#define FILE_USERS "credentials.txt"

typedef struct {
    int id;
    char fullname[60];
    float mark;
} Record;

char roleType[20];
char loginName[40];

/* Function Prototypes */
int verifyLogin();
void homeScreen();
void menuAdmin();
void menuStaff();

void addData();
void displayData();
void searchData();
void updateData();
void deleteData();

int main() {

    if (verifyLogin()) {
        homeScreen();
    } else {
        printf("Invalid credentials. Program terminated.\n");
    }

    return 0;
}

/* LOGIN SYSTEM */
int verifyLogin() {
    char inpUser[30], inpPass[30];
    char u[30], p[30], r[20];

    printf("========== LOGIN ==========\n");
    printf("User: ");
    scanf("%s", inpUser);
    printf("Pass: ");
    scanf("%s", inpPass);

    FILE *fp = fopen(FILE_USERS, "r");
    if (!fp) {
        printf("Error: credentials file missing.\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", u, p, r) == 3) {
        if (strcmp(inpUser, u) == 0 && strcmp(inpPass, p) == 0) {
            strcpy(roleType, r);
            strcpy(loginName, u);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* MAIN MENU CONTROL */
void homeScreen() {

    if (strcmp(roleType, "ADMIN") == 0)
        menuAdmin();
    else
        menuStaff();
}

/* ADMIN MENU */
void menuAdmin() {

    int ch;
    do {
        printf("\n========== ADMIN PANEL ==========\n");
        printf("1. Add Student\n");
        printf("2. View All\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addData(); break;
            case 2: displayData(); break;
            case 3: searchData(); break;
            case 4: updateData(); break;
            case 5: deleteData(); break;
            case 6: return;
            default: printf("Invalid option\n");
        }

    } while (1);
}

/* STAFF MENU */
void menuStaff() {

    int ch;
    do {
        printf("\n========== STAFF PANEL ==========\n");
        printf("1. View All Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: displayData(); break;
            case 2: searchData(); break;
            case 3: return;
            default: printf("Invalid option\n");
        }

    } while (1);
}

/* ADD STUDENT */
void addData() {

    Record r;
    FILE *fp = fopen(FILE_STUDENTS, "a");

    if (!fp) {
        printf("File error\n");
        return;
    }

    printf("Roll No: ");
    scanf("%d", &r.id);
    printf("Name: ");
    scanf("%s", r.fullname);
    printf("Marks: ");
    scanf("%f", &r.mark);

    fprintf(fp, "%d %s %.2f\n", r.id, r.fullname, r.mark);

    printf("Record Saved.\n");
    fclose(fp);
}

/* VIEW STUDENT LIST */
void displayData() {

    FILE *fp = fopen(FILE_STUDENTS, "r");
    Record r;

    if (!fp) {
        printf("No data found.\n");
        return;
    }

    printf("\n===== STUDENT DATABASE =====\n");
    printf("ID\tNAME\tMARKS\n");

    while (fscanf(fp, "%d %s %f", &r.id, r.fullname, &r.mark) == 3) {
        printf("%d\t%s\t%.2f\n", r.id, r.fullname, r.mark);
    }

    fclose(fp);
}

/* SEARCH STUDENT */
void searchData() {

    int sid, found = 0;
    Record r;
    FILE *fp = fopen(FILE_STUDENTS, "r");

    if (!fp) {
        printf("File missing.\n");
        return;
    }

    printf("Enter Roll No: ");
    scanf("%d", &sid);

    while (fscanf(fp, "%d %s %f", &r.id, r.fullname, &r.mark) == 3) {
        if (r.id == sid) {
            printf("FOUND → %d %s %.2f\n", r.id, r.fullname, r.mark);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("No record with roll number %d.\n", sid);

    fclose(fp);
}

/* UPDATE STUDENT */
void updateData() {

    int sid, found = 0;
    Record r;

    printf("Enter Roll No to Update: ");
    scanf("%d", &sid);

    FILE *fp = fopen(FILE_STUDENTS, "r");
    FILE *tmp = fopen("temp.tmp", "w");

    if (!fp || !tmp) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &r.id, r.fullname, &r.mark) == 3) {
        if (r.id == sid) {
            printf("Old: %d %s %.2f\n", r.id, r.fullname, r.mark);
            printf("New Name: ");
            scanf("%s", r.fullname);
            printf("New Marks: ");
            scanf("%f", &r.mark);
            found = 1;
        }
        fprintf(tmp, "%d %s %.2f\n", r.id, r.fullname, r.mark);
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        printf("Roll number not found.\n");
        remove("temp.tmp");
    } else {
        remove(FILE_STUDENTS);
        rename("temp.tmp", FILE_STUDENTS);
        printf("Record Updated.\n");
    }
}

/* DELETE STUDENT */
void deleteData() {

    int sid, found = 0;
    Record r;

    printf("Enter Roll No to Delete: ");
    scanf("%d", &sid);

    FILE *fp = fopen(FILE_STUDENTS, "r");
    FILE *tmp = fopen("temp.tmp", "w");

    if (!fp || !tmp) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fp, "%d %s %f", &r.id, r.fullname, &r.mark) == 3) {
        if (r.id == sid) {
            printf("Deleted: %d %s %.2f\n", r.id, r.fullname, r.mark);
            found = 1;
        } else {
            fprintf(tmp, "%d %s %.2f\n", r.id, r.fullname, r.mark);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found)
        printf("Roll number not found.\n");
    else {
        remove(FILE_STUDENTS);
        rename("temp.tmp", FILE_STUDENTS);
        printf("Record deleted.\n");
    }
}
