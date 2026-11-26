#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/library.h"

static void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int main(void) {
    Book books[MAX_BOOKS];
    int count = 0;

    int loaded = loadBooksFromFile(books, &count);
    if (loaded > 0) {
        printf(">> Loaded %d book record(s) from persistent storage.\n", count);
    } else {
        // Pre-populate with initial curated titles if file is empty
        Book initialBooks[] = {
            {101, "Systems Programming in C", "R. K. Sterling", "Computer Science", 5, 5, "CS-A1"},
            {102, "Modern Software Engineering", "E. H. Vance", "Software Eng", 4, 3, "SE-B2"},
            {103, "Enterprise System Design", "M. J. Reynolds", "Software Eng", 3, 2, "SE-C1"},
            {104, "Computation & Complexity", "A. S. Thorne", "Computer Science", 2, 2, "CS-D4"},
            {105, "Algorithmic Analysis & Logic", "C. D. Bradley", "Algorithms", 6, 4, "AL-A3"}
        };
        for (size_t i = 0; i < sizeof(initialBooks)/sizeof(initialBooks[0]); i++) {
            books[i] = initialBooks[i];
        }
        count = sizeof(initialBooks)/sizeof(initialBooks[0]);
        saveBooksToFile(books, count);
        printf(">> Initialized library catalog with %d standard engineering reference books.\n", count);
    }

    int choice = 0;
    while (choice != 6) {
        printf("\n=======================================================\n");
        printf("            SHELF - LIBRARY MANAGEMENT SYSTEM          \n");
        printf("         C File Persistence & Records Architecture     \n");
        printf("=======================================================\n");
        printf(" 1. Display All Books in Catalog\n");
        printf(" 2. Add New Book Record\n");
        printf(" 3. Search Books (By ID or Title)\n");
        printf(" 4. Issue Book to Borrower\n");
        printf(" 5. Return Issued Book\n");
        printf(" 6. Exit & Save Database\n");
        printf("Select an operation (1-6): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n[ERROR] Invalid numerical input.\n");
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                displayAllBooks(books, count);
                break;

            case 2: {
                Book b;
                memset(&b, 0, sizeof(Book));
                printf("\n--- REGISTER NEW BOOK ---\n");
                printf("Enter Unique Book ID (e.g. 106): ");
                if (scanf("%d", &b.bookId) != 1 || b.bookId <= 0) {
                    printf("[ERROR] Book ID must be a positive integer.\n");
                    clearInput();
                    break;
                }
                clearInput();

                if (isDuplicateBookId(books, count, b.bookId)) {
                    printf("[ERROR] Book ID %d already exists! Duplicate IDs are rejected.\n", b.bookId);
                    break;
                }

                printf("Enter Title: ");
                fgets(b.title, sizeof(b.title), stdin);
                b.title[strcspn(b.title, "\r\n")] = '\0';

                printf("Enter Author: ");
                fgets(b.author, sizeof(b.author), stdin);
                b.author[strcspn(b.author, "\r\n")] = '\0';

                printf("Enter Category / Subject: ");
                fgets(b.category, sizeof(b.category), stdin);
                b.category[strcspn(b.category, "\r\n")] = '\0';

                printf("Enter Total Copies: ");
                if (scanf("%d", &b.totalCopies) != 1 || b.totalCopies <= 0) {
                    printf("[ERROR] Quantity must be at least 1.\n");
                    clearInput();
                    break;
                }
                clearInput();
                b.availableCopies = b.totalCopies;

                printf("Enter Shelf / Rack Location (e.g., CS-E2): ");
                fgets(b.shelfLocation, sizeof(b.shelfLocation), stdin);
                b.shelfLocation[strcspn(b.shelfLocation, "\r\n")] = '\0';

                int res = addBook(books, &count, &b);
                if (res == 1) {
                    printf("\n[SUCCESS] Book \"%s\" (ID: %d) successfully saved to database!\n", b.title, b.bookId);
                } else {
                    printf("\n[ERROR] Failed to save book. Error code: %d\n", res);
                }
                break;
            }

            case 3: {
                int searchMode = 0;
                printf("\nSearch Mode:\n 1. Search by ID\n 2. Search by Title\nChoice (1-2): ");
                if (scanf("%d", &searchMode) != 1) {
                    clearInput();
                    break;
                }
                clearInput();

                if (searchMode == 1) {
                    int searchId = 0;
                    printf("Enter Book ID: ");
                    if (scanf("%d", &searchId) == 1) {
                        searchBooks(books, count, NULL, 1, searchId);
                    }
                    clearInput();
                } else if (searchMode == 2) {
                    char q[80];
                    printf("Enter Search Query: ");
                    fgets(q, sizeof(q), stdin);
                    q[strcspn(q, "\r\n")] = '\0';
                    searchBooks(books, count, q, 0, 0);
                }
                break;
            }

            case 4: {
                int bid = 0;
                char borrower[40];
                printf("\nEnter Book ID to Issue: ");
                if (scanf("%d", &bid) != 1) {
                    clearInput();
                    break;
                }
                clearInput();

                printf("Enter Borrower Student ID / Name: ");
                fgets(borrower, sizeof(borrower), stdin);
                borrower[strcspn(borrower, "\r\n")] = '\0';

                int issueRes = issueBook(books, count, bid, borrower);
                if (issueRes == 1) {
                    printf("\n[SUCCESS] Book ID %d issued to %s. Availability count decremented.\n", bid, borrower);
                } else if (issueRes == -2) {
                    printf("\n[UNAVAILABLE] All copies of Book ID %d are currently checked out!\n", bid);
                } else {
                    printf("\n[ERROR] Book ID %d was not found in catalog.\n", bid);
                }
                break;
            }

            case 5: {
                int bid = 0;
                int overdue = 0;
                double fine = 0.0;
                printf("\nEnter Book ID to Return: ");
                if (scanf("%d", &bid) != 1) {
                    clearInput();
                    break;
                }
                clearInput();

                printf("Enter Overdue Days (0 if on-time): ");
                if (scanf("%d", &overdue) != 1 || overdue < 0) {
                    overdue = 0;
                }
                clearInput();

                int retRes = returnBook(books, count, bid, overdue, &fine);
                if (retRes == 1) {
                    printf("\n[SUCCESS] Book ID %d returned to inventory.", bid);
                    if (fine > 0.0) {
                        printf(" Late penalty fee: Rs %.2f (Charged at Rs 5/day).\n", fine);
                    } else {
                        printf(" Returned on schedule with no overdue fine.\n");
                    }
                } else if (retRes == -2) {
                    printf("\n[ERROR] All copies for Book ID %d are already in stock.\n", bid);
                } else {
                    printf("\n[ERROR] Book ID %d was not found in catalog.\n", bid);
                }
                break;
            }

            case 6:
                saveBooksToFile(books, count);
                printf("\nDatabase saved to disk successfully. Exiting Shelf.\n");
                break;

            default:
                printf("\n[ERROR] Unknown option. Please choose 1 through 6.\n");
                break;
        }
    }

    return 0;
}
