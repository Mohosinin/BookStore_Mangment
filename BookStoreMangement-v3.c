#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book
{
    char name[100];
    char author[100];
    int id;
};

struct BookStore 
{
    struct Book books[MAX_BOOKS];
    int count;
};

struct Stack 
{
    int top;
    int items[MAX_BOOKS];
    struct Book lastDeletedBook;
};

void push(struct Stack *stack, int item) 
{
    if (stack->top == MAX_BOOKS - 1) 
    {
        printf("\n");
        printf("The store is full\n");
    } else 
    {
        stack->top++;
        stack->items[stack->top] = item;
    }
}

int pop(struct Stack *stack) 
{
    if (stack->top == -1) 
    {
        printf("\n");
        printf("No Book Found\n");
        return -1;
    } else
    {
        int item = stack->items[stack->top];
        stack->top--;
        return item;
    }
}

void addBook(struct BookStore *store, char name[], char author[], int id) 
{
    if (store->count < MAX_BOOKS) 
    {
        strcpy(store->books[store->count].name, name);
        strcpy(store->books[store->count].author, author);
        store->books[store->count].id = id;
        store->count++;
        printf("\n");
        printf("----------Book added successfully----------\n");
    } else 
    {
        printf("\n");
        printf("----------Cannot add book. Bookstore is full----------\n");
    }
}

void deleteBook(struct BookStore *store, int id, struct Stack *undoStack)
 {
    int found = 0;
    for (int i = 0; i < store->count; i++) 
    {
        if (store->books[i].id == id)
            {
            undoStack->lastDeletedBook = store->books[i];
            for (int j = i; j < store->count - 1; j++)
            {
                store->books[j] = store->books[j + 1];
            }
            found++;
            store->count--;
            printf("\n");
            printf("----------Book with ID %d deleted successfully----------\n", id);
            break;
            }
    }
    if (found == 0) 
    {
        printf("\n");
        printf("----------Book not found with ID: %d----------\n", id);
    }
}

void searchById(struct BookStore store, int id) 
{
    int found = 0;
    for (int i = 0; i < store.count; i++) 
    {
        if (store.books[i].id == id) 
        {
            printf("\n");
            printf("----------Book found----------\n");
            printf("ID: %d\n", store.books[i].id);
            printf("Name: %s\n", store.books[i].name);
            printf("Author: %s\n", store.books[i].author);
            found++;
            return;
        }
    }
    if (found == 0) 
    {
        printf("\n");
        printf("----------Book not found with ID: %d\n", id);
    }
}

void searchByTitle(struct BookStore store, char title[]) 
{
    int found = 0;
    for (int i = 0; i < store.count; i++) 
    {
        if (strcasecmp(store.books[i].name, title) == 0) 
        {
            printf("\n");
            printf("----------Book found----------\n");
            printf("\n");
            printf("ID: %d\n", store.books[i].id);
            printf("Name: %s\n", store.books[i].name);
            printf("Author: %s\n", store.books[i].author);
            found++;
        }
    }
    if (found == 0) 
    {
        printf("\n");
        printf("----------Book not found with title: %s\n", title);
    }
}

void displayBooks(struct BookStore store) 
{
    int found = 0;
    printf("\n");
    printf("----------Books in Store----------\n");
    printf("\n");
    for (int i = 0; i < store.count; i++) 
    {
        printf("[ID: %d | Name: %s | Author: %s]\n", store.books[i].id, store.books[i].name, store.books[i].author);
        found++;
    }
    if (found == 0) 
    {
        printf("\n");
        printf("----------No Book Found in The Store----------\n");
    }
}

void sortBooks(struct BookStore *store) 
{
    int sort;
    struct Book temp;
    printf("\n");
    printf("----------Choose Option from Below----------\n");
    printf("\n");
    printf("----------1. Arrange Book By ID\n");
    printf("----------2. Arrange Book By Title\n");
    printf("\n");
    printf("--------->Your Choice: ");
    scanf("%d", &sort);
    if (sort == 1)
     {
        for (int i = 0; i < store->count - 1; i++) 
        {
            for (int j = 0; j < store->count - i - 1; j++) 
            {
                if (store->books[j].id > store->books[j + 1].id) 
                {
                    temp = store->books[j];
                    store->books[j] = store->books[j + 1];
                    store->books[j + 1] = temp;
                }
            }
        }
        printf("----------Books Arranged By ID Success.----------\n");
    } else if (sort == 2) 
    {
        for (int i = 0; i < store->count - 1; i++) 
        {
            for (int j = 0; j < store->count - i - 1; j++) 
            {
                if (strcasecmp(store->books[j].name, store->books[j + 1].name) > 0) 
                {
                    temp = store->books[j];
                    store->books[j] = store->books[j + 1];
                    store->books[j + 1] = temp;
                }
            }
        }
        printf("----------Books Arranged By Name Success----------\n");
    } else 
    {
        printf("\n");
        printf("----------Invalid choice!!----------");
    }
}

void undoLastAction(struct BookStore *store, struct Stack *undoStack)
{
    int lastAction = pop(undoStack);
    if (lastAction == 1)
        {
        store->count--;
        printf("\n");
        printf("----------Last Added Book operation undone----------\n");
        }
    else if (lastAction == 3)
        {
        if (store->count < MAX_BOOKS)
        {
            store->books[store->count] = undoStack->lastDeletedBook;
            store->count++;
            printf("\n");
            printf("----------Last Deleted Book operation undone----------\n");
        } else {
            printf("\n");
            printf("----------Cannot undo delete. Bookstore is full----------\n");
        }
    }
    else
    {
        printf("\n");
        printf("----------No Action to undo----------\n");
    }
}

int main() {
    struct BookStore store;
    store.count = 0;
    struct Stack undoStack;
    undoStack.top = -1;
    int choice;
    while (choice != 8) 
    {
        printf("\n");
        printf("**********************************************\n");
        printf("----------Book Store Management----------\n");
        printf("**********************************************\n");
        printf("\n");
        printf("----------1. Add New Book\n");
        printf("----------2. Search Book By ID.\n");
        printf("----------3. Search Book By Title.\n");
        printf("----------4. Show Book in Store.\n");
        printf("----------5. Arrange Books.\n");
        printf("----------6. Delete book by ID.\n");
        printf("----------7. Undo last Added Book or last Deleted Book Action.\n");
        printf("----------8. Exit.\n");
        printf("\n");
        printf("--------->Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) 
        {
            case 1: {
                char name[100], author[100];
                int id;
                printf("----------Enter Book name: ");
                scanf(" %[^\n]s", name);
                printf("----------Enter Author name: ");
                scanf(" %[^\n]s", author);
                printf("----------Enter Book ID: ");
                scanf("%d", &id);
                addBook(&store, name, author, id);
                push(&undoStack, 1);
                break;
            }
            case 2: {
                int id;
                printf("----------Enter Book ID: ");
                scanf("%d", &id);
                searchById(store, id);
                break;
            }
            case 3: {
                char title[100];
                printf("----------Enter Book Title: ");
                scanf(" %[^\n]s", title);
                searchByTitle(store, title);
                break;
            }
            case 4: {
                displayBooks(store);
                break;
            }
            case 5: {
                sortBooks(&store);
                break;
            }
            case 6: {
                int id;
                printf("----------Enter Book ID to delete: ");
                scanf("%d", &id);
                deleteBook(&store, id, &undoStack);
                push(&undoStack, 3);
                break;
            }
            case 7: {
                undoLastAction(&store, &undoStack);
                break;
            }
            case 8: {
                printf("\n");
                printf("----------Exiting program----------\n");
                break;
            }
            default: {
                printf("\n");
                printf("----------Invalid choice. Please try again----------\n");
            }
        }
    }
    return 0;
}
