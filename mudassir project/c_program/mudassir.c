#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10   // Hash table size
#define MAX_TITLE 50
#define MAX_AUTHOR 50
#define MAX_NAME 50

// Book Structure
typedef struct Book {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int available; // 1 = available, 0 = issued
    struct Book* next; // for handling collisions in hash table
} Book;

// Queue Node (for issue requests)
typedef struct QueueNode {
    char studentName[MAX_NAME];
    int bookId;
    struct QueueNode* next;
} QueueNode;

// Queue
typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

// Global Hash Table
Book* hashTable[TABLE_SIZE];

// Initialize Queue
void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}
int hashFunction(int id) {
    return id % TABLE_SIZE; // Simple mod hash
}
void insertBook(int id, char* title, char* author) {
    int index = hashFunction(id);

    // Create new book
    Book* newBook = (Book*)malloc(sizeof(Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->available = 1;
    newBook->next = NULL;

    // Insert into hash table (chaining)
    if (hashTable[index] == NULL) {
        hashTable[index] = newBook;
    } else {
        // Insert at end of linked list
        Book* temp = hashTable[index];
        while (temp->next != NULL) temp = temp->next;
        temp->next = newBook;
    }

    printf("Book inserted: %s by %s (ID: %d)\n", title, author, id);
}
Book* searchBook(int id) {
    int index = hashFunction(id);
    Book* temp = hashTable[index];
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Book Found:\nID: %d\nTitle: %s\nAuthor: %s\nStatus: %s\n",
                   temp->id, temp->title, temp->author,
                   temp->available ? "Available" : "Issued");
            return temp;
        }
        temp = temp->next;
    }
    printf("Book not found!\n");
    return NULL;
}
void enqueue(Queue* q, char* name, int bookId) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    strcpy(newNode->studentName, name);
    newNode->bookId = bookId;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

QueueNode* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    QueueNode* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    return temp;
}
void issueBook(Queue* q, int id, char* student) {
    Book* book = searchBook(id);
    if (book != NULL) {
        if (book->available) {
            book->available = 0;
            printf("Book '%s' issued to %s\n", book->title, student);
        } else {
            printf("Book '%s' is already issued. Added %s to waiting queue.\n", book->title, student);
            enqueue(q, student, id);
        }
    }
}

void returnBook(Queue* q, int id) {
    Book* book = searchBook(id);
    if (book != NULL && !book->available) {
        if (q->front != NULL) {
            QueueNode* nextStudent = dequeue(q);
            printf("Book '%s' reissued to %s\n", book->title, nextStudent->studentName);
            free(nextStudent);
        } else {
            book->available = 1;
            printf("Book '%s' returned and available now.\n", book->title);
        }
    }
}
void displayBooks() {
    printf("\n--- Library Books ---\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        Book* temp = hashTable[i];
        while (temp != NULL) {
            printf("ID: %d | Title: %s | Author: %s | Status: %s\n",
                   temp->id, temp->title, temp->author,
                   temp->available ? "Available" : "Issued");
            temp = temp->next;
        }
    }
}
int main() {
    Queue q;
    initQueue(&q);

    // Sample Books
    insertBook(101, "C Programming", "Dennis Ritchie");
    insertBook(102, "Data Structures in C", "Reema Thareja");
    insertBook(103, "Operating Systems", "Galvin");

    int choice, id;
    char name[MAX_NAME];

    while (1) {
        printf("\n--- Library Menu ---\n");
        printf("1. Search Book\n2. Issue Book\n3. Return Book\n4. Display All Books\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Book ID to search: ");
                scanf("%d", &id);
                searchBook(id);
                break;
            case 2:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                printf("Enter Student Name: ");
                scanf("%s", name);
                issueBook(&q, id, name);
                break;
            case 3:
                printf("Enter Book ID to return: ");
                scanf("%d", &id);
                returnBook(&q, id);
                break;
            case 4:
                displayBooks();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
