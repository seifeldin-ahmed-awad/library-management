#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    char title[50];
    int  ID;
    int  status;
    struct Book* next; 
};

struct Book* head = NULL;

struct Book* findBook(int ID) {
    struct Book* curr = head;
    while (curr != NULL) {
        if (curr->ID == ID)
            return curr;
        curr = curr->next;
    }
    return NULL;
}


void addBook() {
    struct Book* newNode = (struct Book*)malloc(sizeof(struct Book));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter the title: ");
    scanf("%49s", newNode->title);

    printf("Enter the ID: ");
    scanf("%d", &newNode->ID);

    // Check for duplicate ID
    if (findBook(newNode->ID) != NULL) {
        printf("A book with ID %d already exists.\n", newNode->ID);
        free(newNode);
        return;
    }

    newNode->status = 0;
    newNode->next   = NULL;

    // Insert at the end
    if (head == NULL) {
        head = newNode;
    } else {
        struct Book* curr = head;
        while (curr->next != NULL)
            curr = curr->next;
        curr->next = newNode;
    }

    printf("Book added successfully.\n");
}

void searchBook(int ID) {
    struct Book* b = findBook(ID);
    if (b == NULL) {
        printf("Book not found.\n");
        return;
    }
    printf("Book found:\n");
    printf("  Title  : %s\n", b->title);
    printf("  ID     : %d\n", b->ID);
    printf("  Status : %s\n", b->status == 0 ? "Available" : "Borrowed");
}


void deleteBook(int ID) {
    struct Book* curr = head;
    struct Book* prev = NULL;

    while (curr != NULL) {
        if (curr->ID == ID) {
            if (prev == NULL)
                head = curr->next;   // removing head
            else
                prev->next = curr->next;

            free(curr);
            printf("Book with ID %d has been deleted.\n", ID);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Book not found.\n");
}


void borrowBook(int ID) {
    struct Book* b = findBook(ID);
    if (b == NULL) {
        printf("Book not found.\n");
        return;
    }
    if (b->status == 1) {
        printf("Sorry, the book is already borrowed.\n");
        return;
    }
    b->status = 1;
    printf("You have successfully borrowed: %s\n", b->title);
}

void returnBook(int ID) {
    struct Book* b = findBook(ID);
    if (b == NULL) {
        printf("Book not found.\n");
        return;
    }
    if (b->status == 0) {
        printf("This book was not borrowed.\n");
        return;
    }
    b->status = 0;
    printf("You have successfully returned: %s\n", b->title);
}


void displayAll() {
    if (head == NULL) {
        printf("No books in the library.\n");
        return;
    }
    struct Book* curr = head;
    int i = 1;
    printf("\n%-4s %-50s %-6s %-10s\n", "No.", "Title", "ID", "Status");
    printf("---------------------------------------------------------------\n");
    while (curr != NULL) {
        printf("%-4d %-50s %-6d %-10s\n",
               i++,
               curr->title,
               curr->ID,
               curr->status == 0 ? "Available" : "Borrowed");
        curr = curr->next;
    }
}


void freeList() {
    struct Book* curr = head;
    while (curr != NULL) {
        struct Book* tmp = curr->next;
        free(curr);
        curr = tmp;
    }
    head = NULL;
}


int main() {
    int choice, ID;

    while (1) {
        printf("\n===== Library Menu =====\n");
        printf("1. Add a book\n");
        printf("2. Search for a book\n");
        printf("3. Delete a book\n");
        printf("4. Borrow a book\n");
        printf("5. Return a book\n");
        printf("6. Display all books\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                printf("Enter book ID to search: ");
                scanf("%d", &ID);
                searchBook(ID);
                break;
            case 3:
                printf("Enter book ID to delete: ");
                scanf("%d", &ID);
                deleteBook(ID);
                break;
            case 4:
                printf("Enter book ID to borrow: ");
                scanf("%d", &ID);
                borrowBook(ID);
                break;
            case 5:
                printf("Enter book ID to return: ");
                scanf("%d", &ID);
                returnBook(ID);
                break;
            case 6:
                displayAll();
                break;
            case 7:
                freeList();
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
