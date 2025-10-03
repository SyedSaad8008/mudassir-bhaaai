📘 Flowchart for Library Management System
          ┌───────────────┐
          │   START        │
          └─────┬─────────┘
                │
       ┌────────▼─────────┐
       │ Display Main Menu │
       └─────┬────────────┘
             │
   ┌─────────▼───────────┐
   │ 1. Search Book       │
   │ 2. Issue Book        │
   │ 3. Return Book       │
   │ 4. Display All Books │
   │ 5. Exit              │
   └─────────┬───────────┘
             │
             ▼
2️⃣ Search Book (using Hashing)
       ┌──────────────────┐
       │ Enter Book ID     │
       └───────┬──────────┘
               ▼
       ┌──────────────────┐
       │ Apply Hash Fn(id) │
       └───────┬──────────┘
               ▼
       ┌────────────────────────────┐
       │ Traverse Linked List at idx │
       └───────┬──────────┬─────────┘
               │Found      │ Not Found
               ▼           ▼
   ┌──────────────────┐   ┌──────────────────┐
   │ Print: ID, Title, │   │ "Book Not Found" │
   │ Author, Status    │   └──────────────────┘
   └──────────────────┘
3️⃣ Issue & Return Book (Queue)
(a) Issue Book
   ┌──────────────────────┐
   │ Search Book by ID     │
   └─────────┬────────────┘
             ▼
   ┌──────────────────────┐
   │ Is Book Available?    │
   └──────┬───────────────┘
          │Yes
          ▼
 ┌──────────────────────────┐
 │ Mark as Issued           │
 │ Print "Book issued to X" │
 └──────────────────────────┘
          │No
          ▼
 ┌──────────────────────────────┐
 │ Add Student to Waiting Queue │
 │ Print "Added to queue"       │
 └──────────────────────────────┘
(b) Return Book
   ┌──────────────────────┐
   │ Search Book by ID     │
   └─────────┬────────────┘
             ▼
   ┌───────────────────────────┐
   │ Any Student in Waiting Q ? │
   └──────┬───────────┬────────┘
          │Yes        │ No
          ▼           ▼
 ┌───────────────────────┐   ┌───────────────────────┐
 │ Dequeue Student        │   │ Mark Book as Available│
 │ Print "Reissued to X"  │   │ Print "Book returned" │
 └───────────────────────┘   └───────────────────────┘
4️⃣ Display All Books (Stack)
          ┌──────────────────┐
          │   Display Books   │
          └────────┬─────────┘
                   ▼
      ┌──────────────────────────┐
      │ Loop: i = 0 to TABLE_SIZE│
      └────────┬────────────────┘
               ▼
     ┌───────────────────────────┐
     │ Traverse Linked List at i │
     └─────────┬────────────────┘
               ▼
     ┌──────────────────────────────┐
     │ Print: ID, Title, Author,    │
     │ Status (Available/Issued)    │
     └─────────┬────────────────────┘
               │
               ▼
       ┌──────────────────┐
       │ All lists done ? │
       └───────┬──────────┘
               │Yes
               ▼
         ┌───────────────┐
         │ End Function   │
         └───────────────┘

📘 Code Explanation (Step by Step)
1️⃣ Header Files and Constants
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define MAX_TITLE 50
#define MAX_AUTHOR 50
#define MAX_NAME 50


#include <stdio.h> → For input/output (printf, scanf).

#include <stdlib.h> → For memory functions (malloc, free).

#include <string.h> → For string functions (strcpy).

#define → Like shortcuts:

TABLE_SIZE 10 → We have 10 shelves in the hash table.

MAX_TITLE 50 → Max characters in book title.

MAX_AUTHOR 50 → Max characters in author name.

MAX_NAME 50 → Max characters in student name.

2️⃣ Book Structure
typedef struct Book {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int available; // 1 = available, 0 = issued
    struct Book* next;
} Book;


We create a Book blueprint.

Each book has:

id (like roll number for books).

title (name of the book).

author (who wrote it).

available (1 if free, 0 if issued).

next → pointer to next book (for handling collisions in same shelf).

Think: every book is like a card in a shelf.

3️⃣ Queue (for Students)
typedef struct QueueNode {
    char studentName[MAX_NAME];
    int bookId;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;


QueueNode → One student waiting for a book.

Stores student name + which book they want.

next → link to next student.

Queue → The line of students.

front = first student in line.

rear = last student in line.

4️⃣ Global Hash Table
Book* hashTable[TABLE_SIZE];


This is our library shelves.

Each index = one shelf.

Books are placed according to their ID % TABLE_SIZE.

5️⃣ Initialize Queue
void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}


When library starts, the queue is empty.

6️⃣ Hash Function
int hashFunction(int id) {
    return id % TABLE_SIZE;
}


Converts book ID into shelf number.

Example: id = 101 → 101 % 10 = 1 → goes to shelf 1.

7️⃣ Insert Book
void insertBook(int id, char* title, char* author) {
    int index = hashFunction(id);

    Book* newBook = (Book*)malloc(sizeof(Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->available = 1;
    newBook->next = NULL;

    if (hashTable[index] == NULL) {
        hashTable[index] = newBook;
    } else {
        Book* temp = hashTable[index];
        while (temp->next != NULL) temp = temp->next;
        temp->next = newBook;
    }

    printf("Book inserted: %s by %s (ID: %d)\n", title, author, id);
}


Creates a new book card in memory.

Places it in the right shelf (hash table).

If shelf already has books, attach it at the end (linked list).

Prints confirmation.

8️⃣ Search Book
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


Finds which shelf the book should be on.

Checks one by one until it finds the book ID.

If found → print details.

If not found → say “Book not found!”.

9️⃣ Queue Operations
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


enqueue → Add student to waiting line.

QueueNode* dequeue(Queue* q) {
    if (q->front == NULL) return NULL;
    QueueNode* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    return temp;
}


dequeue → Remove first student from line.

🔟 Issue Book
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


If book is available → issue immediately.

If not → put student in queue.

1️⃣1️⃣ Return Book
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


If queue has students → give to first in line.

Else → mark book as available.

1️⃣2️⃣ Display Books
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


Goes through all shelves.

Prints all books with their details.

1️⃣3️⃣ Main Function
int main() {
    Queue q;
    initQueue(&q);

    insertBook(101, "C Programming", "Dennis Ritchie");
    insertBook(102, "Data Structures in C", "Reema Thareja");
    insertBook(103, "Operating Systems", "Galvin");

    int choice, id;
    char name[MAX_NAME];

    while (1) {
        printf("\n--- Library Menu ---\n");
        printf("1. Search Book\n2. Issue Book\n3. Return Book\n4. Display All Books\n5. Exit\n");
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


Starts queue.

Inserts some sample books.

Shows a menu to user.

Loops forever until user chooses Exit.

🎯 In Simple Words

Books are stored in shelves (hash table).

Searching is fast (just check shelf).

If book is free → issue immediately.

If not free → student joins waiting line (queue).

When returned → give to first student in line.

Display shows full library.