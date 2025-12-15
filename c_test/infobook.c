#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <string.h>

/* Function Prototypes */

void username(void); //Modification

void menu(void);
void password(void);
void namefun(void);
void searchfun(void);
void listfun(void);
void modifyfun(void);
void deletefun(void);
void exitfun(void);

/* Cursor positioning */
void gotoxy(int x, int y) {
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

/* Remove newline added by fgets */
void trim_newline(char* str) {
    str[strcspn(str, "\n")] = '\0';
}

int main() {
    system("color B");
    username();
    return 0;
}

/* ================= ADD NEW CONTACT ================= */
void namefun() {
    FILE* fptr;
    char name[100], address[100], gmail[100], gender[8];
    double phone;

    system("cls");
    gotoxy(31, 4);
    printf("NEW SECTION");

    fptr = fopen("ebraj.txt", "a+");
    if (!fptr) {
        printf("File error!");
        return;
    }

    gotoxy(31, 6); printf("Name: ");
    fgets(name, sizeof(name), stdin); trim_newline(name);

    gotoxy(31, 7); printf("Address: ");
    fgets(address, sizeof(address), stdin); trim_newline(address);

    gotoxy(31, 8); printf("Gender: ");
    fgets(gender, sizeof(gender), stdin); trim_newline(gender);

    gotoxy(31, 9); printf("Gmail: ");
    fgets(gmail, sizeof(gmail), stdin); trim_newline(gmail);

    gotoxy(31, 10); printf("Phone Number: ");
    scanf("%lf", &phone);
    getchar(); // clear buffer

    fprintf(fptr, "%s %s %s %s %.0lf\n",
        name, address, gender, gmail, phone);

    fclose(fptr);

    gotoxy(31, 12);
    printf("Press Y to return to menu");
    if (_getch() == 'y') menu();
}

/* ================= SEARCH CONTACT ================= */
void searchfun() {
    FILE* fptr;
    char name[100], address[100], gmail[100], gender[8];
    char search[100];
    double phone;
    int found = 0;

    system("cls");
    printf("Enter name to search: ");
    fgets(search, sizeof(search), stdin);
    trim_newline(search);

    fptr = fopen("ebraj.txt", "r");
    if (!fptr) {
        printf("File not found!");
        return;
    }

    while (fscanf(fptr, "%s %s %s %s %lf",
        name, address, gender, gmail, &phone) != EOF) {

        if (strcmp(name, search) == 0) {
            printf("\nRecord Found\n");
            printf("Name: %s\nAddress: %s\nGender: %s\nGmail: %s\nPhone: %.0lf\n",
                name, address, gender, gmail, phone);
            found = 1;
            break;
        }
    }

    fclose(fptr);

    if (!found)
        printf("\nNo record found.");

    printf("\nPress Y for menu");
    if (_getch() == 'y') menu();
}

/* ================= LIST CONTACTS ================= */
void listfun() {
    FILE* fptr;
    char name[100], address[100], gmail[100], gender[8];
    double phone;

    system("cls");
    fptr = fopen("ebraj.txt", "r");

    if (!fptr) {
        printf("No records found.");
        return;
    }

    while (fscanf(fptr, "%s %s %s %s %lf",
        name, address, gender, gmail, &phone) != EOF) {

        printf("---------------------------\n");
        printf("Name: %s\nAddress: %s\nGender: %s\nGmail: %s\nPhone: %.0lf\n",
            name, address, gender, gmail, phone);
    }

    fclose(fptr);
    printf("\nPress Y for menu");
    if (_getch() == 'y') menu();
}

/* ================= MODIFY CONTACT ================= */
void modifyfun() {
    FILE* fptr, * temp;
    char name[100], address[100], gmail[100], gender[8];
    char target[100];
    double phone;
    int found = 0;

    system("cls");
    printf("Enter name to modify: ");
    fgets(target, sizeof(target), stdin);
    trim_newline(target);

    fptr = fopen("ebraj.txt", "r");
    temp = fopen("temp.txt", "w");

    while (fscanf(fptr, "%s %s %s %s %lf",
        name, address, gender, gmail, &phone) != EOF) {

        if (strcmp(name, target) == 0) {
            found = 1;
            printf("New Address: "); scanf("%s", address);
            printf("New Gender: "); scanf("%s", gender);
            printf("New Gmail: "); scanf("%s", gmail);
            printf("New Phone: "); scanf("%lf", &phone);
        }
        fprintf(temp, "%s %s %s %s %.0lf\n",
            name, address, gender, gmail, phone);
    }

    fclose(fptr);
    fclose(temp);

    remove("ebraj.txt");
    rename("temp.txt", "ebraj.txt");

    if (!found) printf("Record not found!");
    printf("\nPress Y for menu");
    if (_getch() == 'y') menu();
}

/* ================= DELETE CONTACT ================= */
void deletefun() {
    FILE* fptr, * temp;
    char name[100], address[100], gmail[100], gender[8];
    char target[100];
    double phone;
    int found = 0;

    system("cls");
    printf("Enter name to delete: ");
    fgets(target, sizeof(target), stdin);
    trim_newline(target);

    fptr = fopen("ebraj.txt", "r");
    temp = fopen("temp.txt", "w");

    while (fscanf(fptr, "%s %s %s %s %lf",
        name, address, gender, gmail, &phone) != EOF) {

        if (strcmp(name, target) != 0)
            fprintf(temp, "%s %s %s %s %.0lf\n",
                name, address, gender, gmail, phone);
        else
            found = 1;
    }

    fclose(fptr);
    fclose(temp);

    remove("ebraj.txt");
    rename("temp.txt", "ebraj.txt");

    if (!found) printf("Record not found!");
    else printf("Record deleted!");

    printf("\nPress Y for menu");
    if (_getch() == 'y') menu();
}

/* ================= EXIT ================= */
void exitfun() {
    system("cls");
    printf("TEAM MEMBERS\n");
    printf("EBRAJ GURUNG\nBEEKASH BASAULA\nSAMUNDRA POUDEL\nSAGAR DHAKAL\n");

}


void username() {
    char user[20];
    const char correct[] = "tyler";
    int i = 0;
    char ch;

    system("cls");
    printf("username: ");

    while ((ch = _getch()) != 13 && i < 19) {
        user[i++] = ch;
        printf("*");
    }
    user[i] = '\0';

    if (strcmp(user, correct) == 0) {
        printf("\nCorrect User");
        Sleep(1000);
        password();
    }
    else {
        printf("\nWrong user");
        Sleep(1000);
        username();
    }
}


/* ================= PASSWORD ================= */
void password() {
    char pass[20];
    const char correct[] = "tyler";
    int i = 0;
    char ch;

    system("cls");
    printf("Password: ");

    while ((ch = _getch()) != 13 && i < 19) {
        pass[i++] = ch;
        printf("*");
    }
    pass[i] = '\0';

    if (strcmp(pass, correct) == 0) {
        printf("\nAccess Granted");
        Sleep(1000);
        menu();
    }
    else {
        printf("\nWrong Password");
        Sleep(1000);
        password();
    }
}

/* ================= MENU ================= */
void menu() {
    system("cls");
    printf("PHONEBOOK DIRECTORY\n");
    printf("1. Add New\n2. Search\n3. List\n4. Modify\n5. Delete\n6. Exit\n");

    switch (_getch()) {
    case '1': namefun(); break;
    case '2': searchfun(); break;
    case '3': listfun(); break;
    case '4': modifyfun(); break;
    case '5': deletefun(); break;
    case '6': exitfun(); break;
    default: menu();
    }
}