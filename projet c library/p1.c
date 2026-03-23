#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Define a structure for a Book
typedef struct {
int id;
char title[100];
char author[100];
float price;

} Book;
// Function prototypes
void addBook(Book **books, int *count);

void displayBooks(Book *books, int count);

void searchBook(Book *books, int count);

void deleteBook(Book **books, int *count);

int authenticateAdmin(); // Function to authenticate admin mdp=tassnim123

int main() {

Book *books = NULL; // Pointer to dynamically allocated array of books

int count = 0; // Number of books in the library

int choice;

do {

// Menu for Library Management System

printf("\nLibrary Management System\n");

printf("1. Add Book\n");

printf("2. Display Books\n");

printf("3. Search Book by Title\n");

printf("4. Delete Book by ID\n");

printf("5. Exit\n");

printf("Enter your choice: ");

scanf("%d", &choice);


switch (choice) {

case 1:

if (authenticateAdmin()) {

addBook(&books, &count);

}

break;

case 2:

displayBooks(books, count);

break;

case 3:

searchBook(books, count);

break;

case 4:

if (authenticateAdmin()) {

deleteBook(&books, &count);

}

break;

case 5:

printf("Exiting the program. Goodbye!\n");

break;

default:

printf("Invalid choice. Please try again.\n");

}

} while (choice != 5);


// Free dynamically allocated memory

free(books);


return 0;

}

// Function to add a new book
void addBook(Book **books, int *count) {

// Increase memory for the new book //st3mlt allloc dynamique kol kteb andou id, nom,auteur..kol manzid kteb ye5ouli blasa fl mémoire

*books = realloc(*books, (*count + 1) * sizeof(Book));

if (*books == NULL) {

printf("Memory allocation failed. Cannot add book.\n");

return;

}

printf("\nEnter Book Details:\n");

(*books)[*count].id = *count + 1; // Automatically assign an ID

printf("Title: ");

scanf(" %[^\n]", (*books)[*count].title);

printf("Author: ");

scanf(" %[^\n]", (*books)[*count].author);

printf("Price: ");

scanf("%f", &(*books)[*count].price);


printf("Book added successfully with ID: %d\n", (*books)[*count].id);

(*count)++;

}


// Function to display all books

void displayBooks(Book *books, int count) {

if (count == 0) {

printf("\nNo books available in the library.\n");

return;

}


printf("\nList of Books:\n");

printf("*****************\n");

printf("ID\tTitle\t\tAuthor\t\tPrice\n");

printf("--------------------------------------------\n");

for (int i = 0; i < count; i++) {

printf("%d\t%s\t\t%s\t\t%.2f\n", books[i].id, books[i].title, books[i].author, books[i].price);

}

printf("--------------------------------------------\n");

printf("*****************");

}


// Function to search for a book by title

void searchBook(Book *books, int count) {

if (count == 0) {

printf("\nNo books available to search.\n");

return;

}


char searchTitle[100];

printf("\nEnter the title of the book to search: ");

scanf(" %[^\n]", searchTitle);


for (int i = 0; i < count; i++) {

if (strcmp(books[i].title, searchTitle) == 0) {

printf("\nBook Found:\n");

printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: %.2f\n", books[i].id, books[i].title, books[i].author, books[i].price);

return;

}

}

printf("Book with title '%s' not found.\n", searchTitle);

}


// Function to delete a book by ID

void deleteBook(Book **books, int *count) {

if (*count == 0) {

printf("\nNo books available to delete.\n");

return;

}


int deleteId;

printf("\nEnter the ID of the book to delete: ");

scanf("%d", &deleteId);


for (int i = 0; i < *count; i++) {

if ((*books)[i].id == deleteId) {

// Shift remaining books to fill the gap

for (int j = i; j < *count - 1; j++) {

(*books)[j] = (*books)[j + 1];

}

(*count)--;


// Reallocate memory to shrink the array

*books = realloc(*books, (*count) * sizeof(Book));

if (*books == NULL && *count > 0) {

printf("Memory reallocation failed after deletion.\n");

return;

}


printf("Book with ID %d deleted successfully.\n", deleteId);

return;

}

}

printf("Book with ID %d not found.\n", deleteId);

}


// Function to authenticate admin password mynjm kn l'admin yfasa5 wela yzid kteb 3ndou l'accés

int authenticateAdmin() {

char password[50];

const char correctPassword[] = "tassnim123"; // Define the correct password


printf("Enter Admin Password: ");

scanf("%s", password);


if (strcmp(password, correctPassword) == 0) {//comparer deux chaines car par car

printf("Password correct! Access granted.\n");

return 1; // Access granted

} else {

printf("Incorrect password. Access denied.\n");

return 0; // Access denied
}
}
