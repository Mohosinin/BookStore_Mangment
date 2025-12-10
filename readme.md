# Book Store Management System

A console-based Book Store Management System written in C. This program allows users to manage a bookstore inventory, including adding, searching, sorting, deleting, and undoing specific actions using a stack-based approach.

## 📋 Features

* **Add New Book:** Input book details (Name, Author, ID).
* **Search Functionality:**
    * Search by Book ID.
    * Search by Book Title (Case-insensitive).
* **Inventory Display:** View all books currently in the store.
* **Sorting:**
    * Sort books by ID (Ascending).
    * Sort books by Title (Alphabetical).
* **Delete Book:** Remove a book from the inventory using its ID.
* **Undo Feature:** Revert the last "Add" or "Delete" operation using a Stack data structure.

## 🛠️ Technical Details

* **Language:** C
* **Data Structures Used:**
    * `struct Book`: Stores individual book metadata.
    * `struct BookStore`: Manages the array of books and the current count.
    * `struct Stack`: Implements LIFO (Last-In-First-Out) logic to handle the **Undo** functionality.
* **Capacity:** The store is defined with a `MAX_BOOKS` limit of 100.

## 🚀 Getting Started

### Prerequisites
You need a C compiler installed on your system (e.g., GCC).

### Compilation
Open your terminal or command prompt and run the following command to compile the file:

```bash
gcc BookStoreMangement-v3.c -o bookstore