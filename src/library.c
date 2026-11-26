#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/library.h"

static void toLowerCase(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

int loadBooksFromFile(Book books[], int *count) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) {
        *count = 0;
        return 0; // File does not exist yet (first run)
    }

    size_t readCount = fread(count, sizeof(int), 1, fp);
    if (readCount != 1 || *count < 0 || *count > MAX_BOOKS) {
        *count = 0;
        fclose(fp);
        return -1;
    }

    size_t items = fread(books, sizeof(Book), (size_t)*count, fp);
    fclose(fp);
    return (int)items;
}

int saveBooksToFile(const Book books[], int count) {
    FILE *fp = fopen(DB_FILE, "wb");
    if (!fp) {
        return 0;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(books, sizeof(Book), (size_t)count, fp);
    fclose(fp);
    return 1;
}

int findBookIndexById(const Book books[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (books[i].bookId == id) {
            return i;
        }
    }
    return -1;
}

int isDuplicateBookId(const Book books[], int count, int id) {
    return (findBookIndexById(books, count, id) != -1);
}

int addBook(Book books[], int *count, const Book *newBook) {
    if (*count >= MAX_BOOKS) {
        return -1; // Overflow
    }
    if (isDuplicateBookId(books, *count, newBook->bookId)) {
        return -2; // Duplicate ID
    }
    books[*count] = *newBook;
    (*count)++;
    saveBooksToFile(books, *count);
    return 1;
}

int issueBook(Book books[], int count, int bookId, const char *borrowerId) {
    int idx = findBookIndexById(books, count, bookId);
    if (idx == -1) {
        return -1; // Not found
    }
    if (books[idx].availableCopies <= 0) {
        return -2; // Out of stock
    }
    books[idx].availableCopies--;
    saveBooksToFile(books, count);

    // Append to audit log
    FILE *log = fopen("data/circulation.log", "a");
    if (log) {
        fprintf(log, "ISSUE | BookID: %d | Borrower: %s | Title: %s\n", bookId, borrowerId, books[idx].title);
        fclose(log);
    }
    return 1;
}

int returnBook(Book books[], int count, int bookId, int daysOverdue, double *fineCharged) {
    int idx = findBookIndexById(books, count, bookId);
    if (idx == -1) {
        return -1; // Not found
    }
    if (books[idx].availableCopies >= books[idx].totalCopies) {
        return -2; // All copies already returned
    }
    books[idx].availableCopies++;

    *fineCharged = 0.0;
    if (daysOverdue > 0) {
        *fineCharged = (double)daysOverdue * 5.0; // Rs 5 per day late fee
    }

    saveBooksToFile(books, count);

    // Append to audit log
    FILE *log = fopen("data/circulation.log", "a");
    if (log) {
        fprintf(log, "RETURN | BookID: %d | OverdueDays: %d | Fine: Rs %.2f\n", bookId, daysOverdue, *fineCharged);
        fclose(log);
    }
    return 1;
}

void displayAllBooks(const Book books[], int count) {
    if (count == 0) {
        printf("\n[INFO] The library catalog is currently empty. Add books to begin.\n\n");
        return;
    }

    printf("\n+-----+--------------------------------+----------------------+--------------------+-------+-------+----------+\n");
    printf("| ID  | Title                          | Author               | Category           | Total | Avail | Location |\n");
    printf("+-----+--------------------------------+----------------------+--------------------+-------+-------+----------+\n");
    for (int i = 0; i < count; i++) {
        printf("| %-3d | %-30.30s | %-20.20s | %-18.18s | %-5d | %-5d | %-8.8s |\n",
               books[i].bookId,
               books[i].title,
               books[i].author,
               books[i].category,
               books[i].totalCopies,
               books[i].availableCopies,
               books[i].shelfLocation);
    }
    printf("+-----+--------------------------------+----------------------+--------------------+-------+-------+----------+\n");
    printf("Total registered titles: %d\n\n", count);
}

void searchBooks(const Book books[], int count, const char *query, int byId, int searchId) {
    int matchFound = 0;
    char lowerQuery[100];
    char lowerTitle[100];

    if (!byId && query) {
        toLowerCase(lowerQuery, query);
    }

    printf("\n--- SEARCH RESULTS ---\n");
    for (int i = 0; i < count; i++) {
        int matches = 0;
        if (byId) {
            matches = (books[i].bookId == searchId);
        } else {
            toLowerCase(lowerTitle, books[i].title);
            matches = (strstr(lowerTitle, lowerQuery) != NULL);
        }

        if (matches) {
            matchFound++;
            printf("  [%d] \"%s\" by %s\n", books[i].bookId, books[i].title, books[i].author);
            printf("      Genre: %s | Location: %s | Status: %d/%d available\n",
                   books[i].category, books[i].shelfLocation, books[i].availableCopies, books[i].totalCopies);
        }
    }

    if (!matchFound) {
        printf("  No books matching your query were found.\n");
    }
    printf("----------------------\n\n");
}
