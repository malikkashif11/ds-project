
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// Book Node
struct Book {
    int id;
    string title;
    string author;
    string category;
    bool issued;
    string borrower;
    Book* next;
};

// Library Class
class Library {
private:

    Book* head;

    // Search Book by ID
    Book* search(int id) {
        Book* temp = head;

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    // Save Records
    void saveData() {
        ofstream file("books.txt");

        Book* temp = head;

        while (temp != NULL) {
            file << temp->id << endl;
            file << temp->title << endl;
            file << temp->author << endl;
            file << temp->category << endl;
            file << temp->issued << endl;
            file << temp->borrower << endl;

            temp = temp->next;
        }

        file.close();
    }

    // Load Records
    void loadData() {
        ifstream file("books.txt");

        if (!file)
            return;

        while (true) {
            Book* newBook = new Book;

            if (!(file >> newBook->id)) {
                delete newBook;
                break;
            }

            file.ignore(10000, '\n');

            getline(file, newBook->title);
            getline(file, newBook->author);
            getline(file, newBook->category);

            file >> newBook->issued;
            file.ignore(10000, '\n');

            getline(file, newBook->borrower);

            if (!file) {
                delete newBook;
                break;
            }

            newBook->next = NULL;

            if (head == NULL) {
                head = newBook;
            } else {
                Book* temp = head;

                while (temp->next != NULL)
                    temp = temp->next;

                temp->next = newBook;
            }
        }

        file.close();
    }

    // Display Single Book
    void showBook(Book* b) {
        cout << "\nBook ID: " << b->id;
        cout << "\nTitle: " << b->title;
        cout << "\nAuthor: " << b->author;
        cout << "\nCategory: " << b->category;

        if (b->issued) {
            cout << "\nStatus: Issued";
            cout << "\nBorrower: " << b->borrower;
        } else {
            cout << "\nStatus: Available";
        }

        cout << "\n--------------------------\n";
    }

public:

    // Constructor
    Library() {
        head = NULL;
        loadData();
    }

    // Destructor
    ~Library() {
        saveData();

        Book* temp = head;

        while (temp != NULL) {
            Book* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    // 1. Add Book
    void addBook() {
        Book* newBook = new Book;

        cout << "\nEnter Book ID: ";
        cin >> newBook->id;

        if (search(newBook->id) != NULL) {
            cout << "Book ID already exists!\n";
            delete newBook;
            return;
        }

        cin.ignore(10000, '\n');

        cout << "Enter Book Title: ";
        getline(cin, newBook->title);

        cout << "Enter Author Name: ";
        getline(cin, newBook->author);

        cout << "Enter Category: ";
        getline(cin, newBook->category);

        if (newBook->title.empty() ||
            newBook->author.empty() ||
            newBook->category.empty()) {
            cout << "Information cannot be empty!\n";
            delete newBook;
            return;
        }

        newBook->issued = false;
        newBook->borrower = "";
        newBook->next = NULL;

        if (head == NULL) {
            head = newBook;
        } else {
            Book* temp = head;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newBook;
        }

        saveData();

        cout << "\nBook Added Successfully!\n";
    }

    // 2. Display All Books
    void displayBooks() {
        Book* temp = head;

        if (temp == NULL) {
            cout << "\nNo Books Found!\n";
            return;
        }

        cout << "\n===== ALL BOOKS =====\n";

        while (temp != NULL) {
            showBook(temp);
            temp = temp->next;
        }
    }

    // 3. Search Book
    void searchBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;

        Book* temp = search(id);

        if (temp != NULL)
            showBook(temp);
        else
            cout << "\nBook Not Found!\n";
    }

    // 4. Search by Title
    void searchTitle() {
        string title;
        bool found = false;

        cin.ignore(10000, '\n');

        cout << "\nEnter Book Title: ";
        getline(cin, title);

        Book* temp = head;

        while (temp != NULL) {
            if (temp->title.find(title) != string::npos) {
                showBook(temp);
                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "\nBook Not Found!\n";
    }

    // 5. Update Book
    void updateBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;

        Book* temp = search(id);

        if (temp == NULL) {
            cout << "Book Not Found!\n";
            return;
        }

        if (temp->issued) {
            cout << "Return book before updating!\n";
            return;
        }

        cin.ignore(10000, '\n');

        cout << "Enter New Title: ";
        getline(cin, temp->title);

        cout << "Enter New Author: ";
        getline(cin, temp->author);

        cout << "Enter New Category: ";
        getline(cin, temp->category);

        saveData();

        cout << "\nBook Updated Successfully!\n";
    }

    // 6. Delete Book
    void deleteBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;

        Book* temp = head;
        Book* previous = NULL;

        while (temp != NULL && temp->id != id) {
            previous = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Book Not Found!\n";
            return;
        }

        if (temp->issued) {
            cout << "Return book before deleting!\n";
            return;
        }

        if (previous == NULL)
            head = temp->next;
        else
            previous->next = temp->next;

        delete temp;

        saveData();

        cout << "\nBook Deleted Successfully!\n";
    }

    // 7. Issue Book
    void issueBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;

        Book* temp = search(id);

        if (temp == NULL) {
            cout << "Book Not Found!\n";
            return;
        }

        if (temp->issued) {
            cout << "Book Already Issued!\n";
            return;
        }

        cin.ignore(10000, '\n');

        cout << "Enter Student Name: ";
        getline(cin, temp->borrower);

        if (temp->borrower.empty()) {
            cout << "Invalid student name!\n";
            temp->borrower = "";
            return;
        }

        temp->issued = true;

        saveData();

        cout << "\nBook Issued Successfully!\n";
    }

    // 8. Return Book
    void returnBook() {
        int id;

        cout << "\nEnter Book ID: ";
        cin >> id;

        Book* temp = search(id);

        if (temp == NULL) {
            cout << "Book Not Found!\n";
            return;
        }

        if (!temp->issued) {
            cout << "Book Is Not Issued!\n";
            return;
        }

        temp->issued = false;
        temp->borrower = "";

        saveData();

        cout << "\nBook Returned Successfully!\n";
    }

    // 9. Available Books
    void availableBooks() {
        Book* temp = head;
        bool found = false;

        cout << "\n===== AVAILABLE BOOKS =====\n";

        while (temp != NULL) {
            if (!temp->issued) {
                showBook(temp);
                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "No Available Books!\n";
    }

    // 10. Issued Books
    void issuedBooks() {
        Book* temp = head;
        bool found = false;

        cout << "\n===== ISSUED BOOKS =====\n";

        while (temp != NULL) {
            if (temp->issued) {
                showBook(temp);
                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "No Issued Books!\n";
    }

    // Main Menu
    void menu() {
        int choice;

        do {
            cout << "\n================================\n";
            cout << "     LIBRARY MANAGEMENT SYSTEM\n";
            cout << "================================\n";

            cout << "1. Add New Book\n";
            cout << "2. Display All Books\n";
            cout << "3. Search Book By ID\n";
            cout << "4. Search Book By Title\n";
            cout << "5. Update Book\n";
            cout << "6. Delete Book\n";
            cout << "7. Issue Book\n";
            cout << "8. Return Book\n";
            cout << "9. Available Books\n";
            cout << "10. Issued Books\n";
            cout << "0. Exit\n";

            cout << "================================\n";
            cout << "Enter Your Choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid Input!\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    addBook();
                    break;

                case 2:
                    displayBooks();
                    break;

                case 3:
                    searchBook();
                    break;

                case 4:
                    searchTitle();
                    break;

                case 5:
                    updateBook();
                    break;

                case 6:
                    deleteBook();
                    break;

                case 7:
                    issueBook();
                    break;

                case 8:
                    returnBook();
                    break;

                case 9:
                    availableBooks();
                    break;

                case 10:
                    issuedBooks();
                    break;

                case 0:
                    cout << "\nThank You For Using Our System!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 0);
    }
};

// Main Function
int main() {
    Library obj;

    obj.menu();

    return 0;
}

