#include <stdio.h>
#include <string.h>
#include <time.h>
#include <conio.h>

#define FILE_NAME "users.txt"
#define DOC_FILE "document.txt"
#define SUGGEST_FILE "suggestions.txt"
#define HISTORY_FILE "history.txt"
#define CHAT_FILE "chat.txt"

// ---------- UI ----------
void line() {
    printf("========================================\n");
}

void title(char t[]) {
    line();
    printf("   %s\n", t);
    line();
}

// ---------- PASSWORD MASK ----------
void inputPassword(char password[]) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();

        if (ch == 13) break;
        else if (ch == 8 && i > 0) {
            i--;
            printf("\b \b");
        } else if (ch >= 32 && ch <= 126) {
            password[i++] = ch;
            printf("*");
        }
    }
    password[i] = '\0';
}

// ---------- FUNCTION DECL ----------
void registerUser();
int loginUser(char role[], char username[]);
int usernameExists(char username[]);
void showTime();
void viewerMenu(char username[]);
void editorMenu(char username[]);
void viewDocument();
void editDocument();
void suggestChange(char username[]);
void showStats();
void saveHistory();
void viewHistory();
void chatSystem(char username[]);
void executeCode();

// ---------- MAIN MENU ----------
void menu() {
    title("SwiftCode Editor");
    printf("1. Login\n");
    printf("2. Register\n");
    printf("3. Exit\n");
    line();
    printf("Choice: ");
}

// ---------- MAIN ----------
int main() {
    int choice;
    char role[20], username[50];

    while (1) {
        menu();
        scanf("%d", &choice);

        if (choice == 1) {
            if (loginUser(role, username)) {
                printf("\nLogin Successful!\n");
                showTime();

                if (strcmp(role, "viewer") == 0)
                    viewerMenu(username);
                else
                    editorMenu(username);
            }
        }
        else if (choice == 2) {
            registerUser();
        }
        else break;
    }
}

// ---------- REGISTER ----------
void registerUser() {
    FILE *fp;
    char username[50], password[50], confirm[50];
    int roleChoice;
    char role[20];

    title("Register");

    printf("Username: ");
    scanf("%s", username);

    if (usernameExists(username)) {
        printf("User already exists!\n");
        return;
    }

    printf("Password: ");
    inputPassword(password);

    printf("\nConfirm Password: ");
    inputPassword(confirm);

    if (strcmp(password, confirm) != 0) {
        printf("\nPasswords do not match!\n");
        return;
    }

    printf("\nSelect Role:\n1.Admin\n2.Editor\n3.Viewer\nChoice: ");
    scanf("%d", &roleChoice);

    if (roleChoice == 1) strcpy(role, "admin");
    else if (roleChoice == 2) strcpy(role, "editor");
    else strcpy(role, "viewer");

    fp = fopen(FILE_NAME, "a");
    fprintf(fp, "%s %s %s\n", username, password, role);
    fclose(fp);

    printf("Registered successfully!\n");
}

// ---------- LOGIN ----------
int loginUser(char role[], char username[]) {
    FILE *fp;
    char u[50], p[50], r[20], pass[50];

    title("Login");

    printf("Username: ");
    scanf("%s", username);

    printf("Password: ");
    inputPassword(pass);

    fp = fopen(FILE_NAME, "r");
    if (!fp) {
        printf("No users found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", u, p, r) != EOF) {
        if (strcmp(username, u) == 0 && strcmp(pass, p) == 0) {
            strcpy(role, r);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    printf("\nInvalid login!\n");
    return 0;
}

// ---------- USER CHECK ----------
int usernameExists(char username[]) {
    FILE *fp = fopen(FILE_NAME, "r");
    char u[50], p[50], r[20];

    if (!fp) return 0;

    while (fscanf(fp, "%s %s %s", u, p, r) != EOF) {
        if (strcmp(username, u) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ---------- TIME ----------
void showTime() {
    time_t t;
    time(&t);
    printf("Login Time: %s\n", ctime(&t));
}

// ---------- VIEW DOC ----------
void viewDocument() {
    FILE *fp = fopen(DOC_FILE, "r");
    char ch;

    title("Document");

    if (!fp) {
        printf("No document found!\n");
        return;
    }

    while ((ch = fgetc(fp)) != EOF)
        printf("%c", ch);

    fclose(fp);
    line();
}

// ---------- SAVE HISTORY ----------
void saveHistory() {
    FILE *src = fopen(DOC_FILE, "r");
    FILE *dest = fopen(HISTORY_FILE, "a");
    char ch;

    if (!src) return;

    while ((ch = fgetc(src)) != EOF)
        fputc(ch, dest);

    fprintf(dest, "\n---Version---\n");

    fclose(src);
    fclose(dest);
}

// ---------- EDIT DOC ----------
void editDocument() {
    FILE *fp;
    char text[500];
    int choice;

    title("Edit Document");

    viewDocument();

    printf("1. Overwrite\n2. Append\nChoice: ");
    scanf("%d", &choice);

    getchar();

    saveHistory();

    if (choice == 1)
        fp = fopen(DOC_FILE, "w");
    else
        fp = fopen(DOC_FILE, "a");

    printf("Enter content:\n");
    fgets(text, sizeof(text), stdin);

    fprintf(fp, "%s", text);
    fclose(fp);

    printf("Updated successfully!\n");
}

// ---------- STATS ----------
void showStats() {
    FILE *fp = fopen(DOC_FILE, "r");
    char ch;
    int chars=0, words=0, lines=0, inWord=0;

    if (!fp) {
        printf("No document!\n");
        return;
    }

    while ((ch = fgetc(fp)) != EOF) {
        chars++;
        if (ch=='\n') lines++;

        if (ch==' '||ch=='\n') inWord=0;
        else if (!inWord) {
            words++;
            inWord=1;
        }
    }

    fclose(fp);

    printf("\nChars:%d Words:%d Lines:%d\n", chars, words, lines+1);
}

// ---------- HISTORY ----------
void viewHistory() {
    FILE *fp = fopen(HISTORY_FILE, "r");
    char ch;

    title("History");

    if (!fp) {
        printf("No history!\n");
        return;
    }

    while ((ch = fgetc(fp)) != EOF)
        printf("%c", ch);

    fclose(fp);
}

// ---------- CHAT ----------
void chatSystem(char username[]) {
    FILE *fp;
    char msg[200], ch;

    title("Chat");

    fp = fopen(CHAT_FILE, "r");
    if (fp) {
        while ((ch = fgetc(fp)) != EOF)
            printf("%c", ch);
        fclose(fp);
    }

    printf("\nMessage: ");
    getchar();
    fgets(msg, 200, stdin);

    fp = fopen(CHAT_FILE, "a");
    fprintf(fp, "%s: %s", username, msg);
    fclose(fp);
}

// ---------- EXECUTE ----------
void executeCode() {
    printf("\nExecuting code... (simulation)\n");
}

// ---------- VIEWER MENU ----------
void viewerMenu(char username[]) {
    int c;

    while (1) {
        title("Viewer Menu");

        printf("1.View Document\n2.Suggest\n3.Chat\n4.Exit\nChoice: ");
        scanf("%d", &c);

        if (c==1) viewDocument();
        else if (c==2) suggestChange(username);
        else if (c==3) chatSystem(username);
        else break;
    }
}

// ---------- EDITOR MENU ----------
void editorMenu(char username[]) {
    int c;

    while (1) {
        title("Editor Panel");

        printf("1.View\n2.Edit\n3.Stats\n4.History\n5.Chat\n6.Execute\n7.Exit\nChoice: ");
        scanf("%d", &c);

        if (c==1) viewDocument();
        else if (c==2) editDocument();
        else if (c==3) showStats();
        else if (c==4) viewHistory();
        else if (c==5) chatSystem(username);
        else if (c==6) executeCode();
        else break;
    }
}

// ---------- SUGGEST ----------
void suggestChange(char username[]) {
    FILE *fp = fopen(SUGGEST_FILE, "a");
    char s[200];

    printf("Enter suggestion: ");
    getchar();
    fgets(s, 200, stdin);

    fprintf(fp, "%s: %s", username, s);
    fclose(fp);

    printf("Suggestion saved!\n");
}
