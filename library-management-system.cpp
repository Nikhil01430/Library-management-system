#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm> // sort() ke liye
using namespace std;

// ---------- Book class ----------
class Book
{
public:
    int id;
    string title;
    string author;
    bool isIssued;
    string issuedTo; // student ka naam jisko book issue hui

    Book(int id, string title, string author)
    {
        this->id = id;
        this->title = title;
        this->author = author;
        this->isIssued = false;
        this->issuedTo = "";
    }

    void display()
    {
        cout << "ID: " << id
             << " | Title: " << title
             << " | Author: " << author
             << " | Status: " << (isIssued ? ("Issued to " + issuedTo) : "Available")
             << endl;
    }
};

// ---------- Student class ----------
class Student
{
public:
    int id;
    string name;

    Student(int id, string name)
    {
        this->id = id;
        this->name = name;
    }
};

// ---------- CRUD Functions (Day 1 se) ----------

void addBook(vector<Book> &books, int id, string title, string author)
{
    for (auto &b : books)
    {
        if (b.id == id)
        {
            cout << "Error: ID " << id << " already exists!\n";
            return;
        }
    }
    books.push_back(Book(id, title, author));
    cout << "Book added successfully!\n";
}

void removeBook(vector<Book> &books, int id)
{
    for (int i = 0; i < books.size(); i++)
    {
        if (books[i].id == id)
        {
            books.erase(books.begin() + i);
            cout << "Book removed successfully!\n";
            return;
        }
    }
    cout << "Error: Book with ID " << id << " not found!\n";
}

void displayAllBooks(vector<Book> &books)
{
    if (books.empty())
    {
        cout << "No books in library yet.\n";
        return;
    }
    cout << "\n--- Library Books ---\n";
    for (auto &b : books)
    {
        b.display();
    }
    cout << "---------------------\n";
}

// ---------- DAY 2: SORTING ----------
// Comparator function - sort() ko batata hai kis basis pe compare karna hai
bool compareByTitle(Book &a, Book &b)
{
    return a.title < b.title; // alphabetical order
}

void sortBooksByTitle(vector<Book> &books)
{
    sort(books.begin(), books.end(), compareByTitle);
    cout << "Books sorted by title!\n";
}

// Sort by ID (Binary Search se pehle yeh zaroori hai)
bool compareById(Book &a, Book &b)
{
    return a.id < b.id;
}

void sortBooksById(vector<Book> &books)
{
    sort(books.begin(), books.end(), compareById);
}

// ---------- DAY 2: BINARY SEARCH ----------
// IMPORTANT: yeh sirf tab kaam karega jab books ID ke hisaab se sorted hon
int binarySearchById(vector<Book> &books, int targetId)
{
    int low = 0, high = books.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2; // overflow se bachne ka standard tarika

        if (books[mid].id == targetId)
        {
            return mid; // mil gaya! index return karo
        }
        else if (books[mid].id < targetId)
        {
            low = mid + 1; // right half mein dhundo
        }
        else
        {
            high = mid - 1; // left half mein dhundo
        }
    }
    return -1; // nahi mila
}

void searchBookById(vector<Book> &books, int id)
{
    sortBooksById(books); // binary search se pehle sort karna zaroori hai
    int index = binarySearchById(books, id);

    if (index != -1)
    {
        cout << "Book found:\n";
        books[index].display();
    }
    else
    {
        cout << "Book with ID " << id << " not found.\n";
    }
}

// ---------- DAY 2: ISSUE / RETURN SYSTEM (Queue) ----------
// Queue us book ke liye "waiting list" maintain karega jo already issued hai
// key idea: agar book available hai toh seedha issue karo,
// agar issued hai toh student ko queue mein daal do

void issueBook(vector<Book> &books, queue<string> &waitingList, int bookId, string studentName)
{
    sortBooksById(books);
    int index = binarySearchById(books, bookId);

    if (index == -1)
    {
        cout << "Book not found!\n";
        return;
    }

    if (!books[index].isIssued)
    {
        books[index].isIssued = true;
        books[index].issuedTo = studentName;
        cout << "Book issued to " << studentName << " successfully!\n";
    }
    else
    {
        waitingList.push(studentName);
        cout << "Book already issued to " << books[index].issuedTo
             << ". " << studentName << " added to waiting list.\n";
    }
}

void returnBook(vector<Book> &books, queue<string> &waitingList, int bookId)
{
    sortBooksById(books);
    int index = binarySearchById(books, bookId);

    if (index == -1)
    {
        cout << "Book not found!\n";
        return;
    }

    if (!books[index].isIssued)
    {
        cout << "This book was not issued.\n";
        return;
    }

    cout << books[index].issuedTo << " returned the book.\n";

    // agar waiting list mein koi hai, toh usko turant issue kar do
    if (!waitingList.empty())
    {
        string nextStudent = waitingList.front();
        waitingList.pop(); // queue se front wala hata do (FIFO - first come first serve)
        books[index].issuedTo = nextStudent;
        books[index].isIssued = true;
        cout << "Book auto-issued to next in queue: " << nextStudent << "\n";
    }
    else
    {
        books[index].isIssued = false;
        books[index].issuedTo = "";
    }
}

// ---------- Main function with menu ----------
int main()
{
    vector<Book> books;
    queue<string> waitingList; // global waiting list (simple version - ek hi book ke liye)
    int choice;

    do
    {
        cout << "\n===== LIBRARY MENU =====\n";
        cout << "1. Add Book\n";
        cout << "2. Remove Book\n";
        cout << "3. Display All Books\n";
        cout << "4. Sort Books by Title\n";
        cout << "5. Search Book by ID (Binary Search)\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int id;
            string title, author;
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            addBook(books, id, title, author);
        }
        else if (choice == 2)
        {
            int id;
            cout << "Enter Book ID to remove: ";
            cin >> id;
            removeBook(books, id);
        }
        else if (choice == 3)
        {
            displayAllBooks(books);
        }
        else if (choice == 4)
        {
            sortBooksByTitle(books);
            displayAllBooks(books);
        }
        else if (choice == 5)
        {
            int id;
            cout << "Enter Book ID to search: ";
            cin >> id;
            searchBookById(books, id);
        }
        else if (choice == 6)
        {
            int id;
            string studentName;
            cout << "Enter Book ID to issue: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Student Name: ";
            getline(cin, studentName);
            issueBook(books, waitingList, id, studentName);
        }
        else if (choice == 7)
        {
            int id;
            cout << "Enter Book ID to return: ";
            cin >> id;
            returnBook(books, waitingList, id);
        }
        else if (choice == 8)
        {
            cout << "Exiting... Bye!\n";
        }
        else
        {
            cout << "Invalid choice, try again.\n";
        }

    } while (choice != 8);

    return 0;
}
