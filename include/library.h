#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS 200
#define DB_FILE "data/library.dat"

typedef struct {
    int bookId;
    char title[80];
    char author[60];
    char category[40];
    int totalCopies;
    int availableCopies;
    char shelfLocation[20];
} Book;

/* File Persistence Routines */
int loadBooksFromFile(Book books[], int *count);
int saveBooksToFile(const Book books[], int count);

/* Validation Routines */
int findBookIndexById(const Book books[], int count, int id);
int isDuplicateBookId(const Book books[], int count, int id);

/* Core Library Operations */
int addBook(Book books[], int *count, const Book *newBook);
int issueBook(Book books[], int count, int bookId, const char *borrowerId);
int returnBook(Book books[], int count, int bookId, int daysOverdue, double *fineCharged);

/* Search & Display */
void displayAllBooks(const Book books[], int count);
void searchBooks(const Book books[], int count, const char *query, int byId, int searchId);

#endif /* LIBRARY_H */
