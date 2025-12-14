#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;        
    struct Book *next;
};

struct Book *head = NULL;
void addBook(int id, char title[], char author[]) {
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    if (newBook == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->issued = 0;
    newBook->next = head;
    head = newBook;

    printf("Book added successfully\n");
}
void displayBooks() {
    struct Book *temp = head;
    if (temp == NULL) {
        printf("No records found\n");
        return;
    }

    printf("\nID\tTitle\tAuthor\tStatus\n");
    while (temp != NULL) {
        printf("%d\t%s\t%s\t%s\n",
               temp->id,
               temp->title,
               temp->author,
               temp->issued ? "Issued" : "Available");
        temp = temp->next;
    }
}
struct Book* searchBook(int id) {
    struct Book *temp = head;
    while (temp != NULL) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void issueBook(int id) {
    struct Book *book = searchBook(id);
    if (book == NULL)
        printf("Book not found\n");
    else if (book->issued)
        printf("Book already issued\n");
    else {
        book->issued = 1;
        printf("Book issued successfully\n");
    }
}
void returnBook(int id, int daysLate) {
    struct Book *book = searchBook(id);
    if (book == NULL)
        printf("Book not found\n");
    else if (!book->issued)
        printf("Book was not issued\n");
    else {
        book->issued = 0;
        if (daysLate > 0)
            printf("Book returned. Fine = Rs.%d\n", daysLate * 2);
        else
            printf("Book returned successfully. No fine.\n");
    }
}
int main() {
    int choice, id, days;
    char title[50], author[50];

    while (1) {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Book ID: ");
            scanf("%d", &id);
            getchar(); 
            printf("Enter Title: ");
            scanf(" %[^\n]", title);
            printf("Enter Author: ");
            scanf(" %[^\n]", author);
            addBook(id, title, author);
            break;
        case 2:
            displayBooks();
            break;
        case 3:
            printf("Enter Book ID: ");
            scanf("%d", &id);
            if (searchBook(id))
                printf("Book found\n");
            else
                printf("Book not found\n");
            break;
        case 4:
            printf("Enter Book ID to issue: ");
            scanf("%d", &id);
            issueBook(id);
            break;
        case 5:
            printf("Enter Book ID to return: ");
            scanf("%d", &id);
            printf("Enter days late: ");
            scanf("%d", &days);
            returnBook(id, days);
            break;
        case 6:
            while (head != NULL) {
                struct Book *temp = head;
                head = head->next;
                free(temp);
            }
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}
