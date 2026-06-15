

#include <iostream>
#include <fstream>
#include <string>
using namespace std;



//   STRUCT - to store one book's information


struct Book {
    int bookID;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};


//   STRUCT - to store one member's information

struct Member {
    int memberID;
    string name;
    string phone;
};



//   STRUCT - to store one borrow record


struct BorrowRecord {
    int memberID;
    int bookID;
    string memberName;
    string bookTitle;
    string borrowDate;
    string status;   // "borrowed" or "returned"
};



//   CLASS - Library has all the operations


class Library {

public:

    
    //  SAVE one book to books file
    
    void saveBook(Book b) {
        ofstream file;
        file.open("books.txt", ios::app);

        file << b.bookID << "\n";
        file << b.title << "\n";
        file << b.author << "\n";
        file << b.totalCopies << "\n";
        file << b.availableCopies << "\n";
        file << "---" << "\n";

        file.close();
    }


    
    //  LOAD all books from file into array
    
    int loadAllBooks(Book list[], int maxSize) {
        ifstream file;
        file.open("books.txt");

        if (!file) {
            return 0;
        }

        int count = 0;
        string separator;

        while (count < maxSize) {
            file >> list[count].bookID;
            file.ignore();
            getline(file, list[count].title);
            getline(file, list[count].author);
            file >> list[count].totalCopies;
            file >> list[count].availableCopies;
            file.ignore();
            getline(file, separator);

            if (file.fail()) break;

            count++;
        }

        file.close();
        return count;
    }


    
    //  SAVE all books back to file
    
    void saveAllBooks(Book list[], int total) {
        ofstream file;
        file.open("books.txt");

        for (int i = 0; i < total; i++) {
            file << list[i].bookID << "\n";
            file << list[i].title << "\n";
            file << list[i].author << "\n";
            file << list[i].totalCopies << "\n";
            file << list[i].availableCopies << "\n";
            file << "---" << "\n";
        }

        file.close();
    }


    
    //  SAVE one member to members file
    
    void saveMember(Member m) {
        ofstream file;
        file.open("members.txt", ios::app);

        file << m.memberID << "\n";
        file << m.name << "\n";
        file << m.phone << "\n";
        file << "---" << "\n";

        file.close();
    }


    //  LOAD all members from file into array
    int loadAllMembers(Member list[], int maxSize) {
        ifstream file;
        file.open("members.txt");

        if (!file) {
            return 0;
        }

        int count = 0;
        string separator;

        while (count < maxSize) {
            file >> list[count].memberID;
            file.ignore();
            getline(file, list[count].name);
            getline(file, list[count].phone);
            file.ignore();
            getline(file, separator);

            if (file.fail()) break;

            count++;
        }

        file.close();
        return count;
    }


    //  SAVE one borrow record to records file
    void saveBorrowRecord(BorrowRecord r) {
        ofstream file;
        file.open("records.txt", ios::app);

        file << r.memberID << "\n";
        file << r.bookID << "\n";
        file << r.memberName << "\n";
        file << r.bookTitle << "\n";
        file << r.borrowDate << "\n";
        file << r.status << "\n";
        file << "---" << "\n";

        file.close();
    }


    //  LOAD all borrow records from file into array
    int loadAllRecords(BorrowRecord list[], int maxSize) {
        ifstream file;
        file.open("records.txt");

        if (!file) {
            return 0;
        }

        int count = 0;
        string separator;

        while (count < maxSize) {
            file >> list[count].memberID;
            file >> list[count].bookID;
            file.ignore();
            getline(file, list[count].memberName);
            getline(file, list[count].bookTitle);
            getline(file, list[count].borrowDate);
            getline(file, list[count].status);
            getline(file, separator);

            if (file.fail()) break;

            count++;
        }

        file.close();
        return count;
    }


    //  SAVE all borrow records back to file
    void saveAllRecords(BorrowRecord list[], int total) {
        ofstream file;
        file.open("records.txt");

        for (int i = 0; i < total; i++) {
            file << list[i].memberID << "\n";
            file << list[i].bookID << "\n";
            file << list[i].memberName << "\n";
            file << list[i].bookTitle << "\n";
            file << list[i].borrowDate << "\n";
            file << list[i].status << "\n";
            file << "---" << "\n";
        }

        file.close();
    }


    //  GENERATE new book ID
    int generateBookID() {
        Book list[100];
        int total = loadAllBooks(list, 100);

        if (total == 0) return 101;

        int highest = list[0].bookID;
        for (int i = 1; i < total; i++) {
            if (list[i].bookID > highest) {
                highest = list[i].bookID;
            }
        }
        return highest + 1;
    }


    //  GENERATE new member ID
    int generateMemberID() {
        Member list[100];
        int total = loadAllMembers(list, 100);

        if (total == 0) return 201;

        int highest = list[0].memberID;
        for (int i = 1; i < total; i++) {
            if (list[i].memberID > highest) {
                highest = list[i].memberID;
            }
        }
        return highest + 1;
    }


    //  ADD a new book
    void addBook() {
        cout << "\n===== Add New Book =====\n";

        Book b;
        cin.ignore();

        cout << "Enter book title: ";
        getline(cin, b.title);

        cout << "Enter author name: ";
        getline(cin, b.author);

        cout << "Enter number of copies: ";
        cin >> b.totalCopies;

        if (b.totalCopies <= 0) {
            cout << "Number of copies must be at least 1.\n";
            return;
        }

        b.availableCopies = b.totalCopies;
        b.bookID = generateBookID();

        saveBook(b);

        cout << "\n  Book added successfully!\n";
        cout << "  Book ID assigned: " << b.bookID << "\n";
    }


    //  ADD a new member
    void addMember() {
        cout << "\n===== Register New Member =====\n";

        Member m;
        cin.ignore();

        cout << "Enter member name: ";
        getline(cin, m.name);

        cout << "Enter phone number: ";
        getline(cin, m.phone);

        m.memberID = generateMemberID();

        saveMember(m);

        cout << "\n  Member registered successfully!\n";
        cout << "  Member ID assigned: " << m.memberID << "\n";
    }


    //  ISSUE a book to a member
    void issueBook() {
        cout << "\n===== Issue Book =====\n";

        int memberID, bookID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        cout << "Enter Book ID to issue: ";
        cin >> bookID;

        // check if member exists
        Member mlist[100];
        int mtotal = loadAllMembers(mlist, 100);

        bool memberFound = false;
        string memberName = "";

        for (int i = 0; i < mtotal; i++) {
            if (mlist[i].memberID == memberID) {
                memberFound = true;
                memberName = mlist[i].name;
                break;
            }
        }

        if (memberFound == false) {
            cout << "Member ID not found. Please register first.\n";
            return;
        }

        // check if book exists and is available
        Book blist[100];
        int btotal = loadAllBooks(blist, 100);

        bool bookFound = false;
        string bookTitle = "";

        for (int i = 0; i < btotal; i++) {
            if (blist[i].bookID == bookID) {
                bookFound = true;
                bookTitle = blist[i].title;

                if (blist[i].availableCopies == 0) {
                    cout << "Sorry, no copies of this book are available right now.\n";
                    return;
                }

                // reduce available copies by 1
                blist[i].availableCopies = blist[i].availableCopies - 1;
                break;
            }
        }

        if (bookFound == false) {
            cout << "Book ID not found.\n";
            return;
        }

        // save updated book list
        saveAllBooks(blist, btotal);

        // save borrow record
        BorrowRecord r;
        r.memberID = memberID;
        r.bookID = bookID;
        r.memberName = memberName;
        r.bookTitle = bookTitle;
        r.status = "borrowed";

        cout << "Enter issue date (e.g. 14-06-2026): ";
        cin.ignore();
        getline(cin, r.borrowDate);

        saveBorrowRecord(r);

        cout << "\n  Book issued successfully!\n";
        cout << "  Member : " << memberName << "\n";
        cout << "  Book   : " << bookTitle << "\n";
        cout << "  Date   : " << r.borrowDate << "\n";
    }


    //  RETURN a book
    void returnBook() {
        cout << "\n===== Return Book =====\n";

        int memberID, bookID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        cout << "Enter Book ID to return: ";
        cin >> bookID;

        // load all borrow records
        BorrowRecord rlist[200];
        int rtotal = loadAllRecords(rlist, 200);

        bool recordFound = false;

        for (int i = 0; i < rtotal; i++) {
            if (rlist[i].memberID == memberID && rlist[i].bookID == bookID && rlist[i].status == "borrowed") {
                recordFound = true;
                rlist[i].status = "returned";

                cout << "\n  Book returned successfully!\n";
                cout << "  Member : " << rlist[i].memberName << "\n";
                cout << "  Book   : " << rlist[i].bookTitle << "\n";

                break;
            }
        }

        if (recordFound == false) {
            cout << "No active borrow record found for this member and book.\n";
            return;
        }

        // update records file
        saveAllRecords(rlist, rtotal);

        // increase available copies in books file
        Book blist[100];
        int btotal = loadAllBooks(blist, 100);

        for (int i = 0; i < btotal; i++) {
            if (blist[i].bookID == bookID) {
                blist[i].availableCopies = blist[i].availableCopies + 1;
                break;
            }
        }

        saveAllBooks(blist, btotal);
    }


    //  SEARCH book by title
    void searchByTitle() {
        cout << "\n===== Search by Title =====\n";

        string keyword;
        cin.ignore();

        cout << "Enter title to search: ";
        getline(cin, keyword);

        Book list[100];
        int total = loadAllBooks(list, 100);

        int found = 0;

        for (int i = 0; i < total; i++) {
            // check if keyword appears anywhere in the title
        
            if (list[i].title.find(keyword) != string::npos) {
                cout << "\n  Book ID   : " << list[i].bookID << "\n";
                cout << "  Title     : " << list[i].title << "\n";
                cout << "  Author    : " << list[i].author << "\n";
                cout << "  Available : " << list[i].availableCopies << " of " << list[i].totalCopies << " copies\n";
                cout << "  -------------------------\n";
                found++;
            }
        }

        if (found == 0) {
            cout << "No books found with that title.\n";
        } else {
            cout << "\n  Total results: " << found << "\n";
        }
    }


    //  SEARCH book by author
    void searchByAuthor() {
        cout << "\n===== Search by Author =====\n";

        string keyword;
        cin.ignore();

        cout << "Enter author name to search: ";
        getline(cin, keyword);

        Book list[100];
        int total = loadAllBooks(list, 100);

        int found = 0;

        for (int i = 0; i < total; i++) {
            if (list[i].author.find(keyword) != string::npos) {
                cout << "\n  Book ID   : " << list[i].bookID << "\n";
                cout << "  Title     : " << list[i].title << "\n";
                cout << "  Author    : " << list[i].author << "\n";
                cout << "  Available : " << list[i].availableCopies << " of " << list[i].totalCopies << " copies\n";
                cout << "  -------------------------\n";
                found++;
            }
        }

        if (found == 0) {
            cout << "No books found by that author.\n";
        } else {
            cout << "\n  Total results: " << found << "\n";
        }
    }


    //  VIEW ALL BOOKS
    void viewAllBooks() {
        cout << "\n===== All Books =====\n";

        Book list[100];
        int total = loadAllBooks(list, 100);

        if (total == 0) {
            cout << "No books added yet.\n";
            return;
        }

        for (int i = 0; i < total; i++) {
            cout << "\n  Book " << (i + 1) << ":\n";
            cout << "  ID        : " << list[i].bookID << "\n";
            cout << "  Title     : " << list[i].title << "\n";
            cout << "  Author    : " << list[i].author << "\n";
            cout << "  Available : " << list[i].availableCopies << " of " << list[i].totalCopies << " copies\n";
            cout << "  -------------------------\n";
        }

        cout << "\n  Total books: " << total << "\n";
    }


    //  VIEW ALL MEMBERS
    void viewAllMembers() {
        cout << "\n===== All Members =====\n";

        Member list[100];
        int total = loadAllMembers(list, 100);

        if (total == 0) {
            cout << "No members registered yet.\n";
            return;
        }

        for (int i = 0; i < total; i++) {
            cout << "\n  Member " << (i + 1) << ":\n";
            cout << "  ID    : " << list[i].memberID << "\n";
            cout << "  Name  : " << list[i].name << "\n";
            cout << "  Phone : " << list[i].phone << "\n";
            cout << "  -------------------------\n";
        }

        cout << "\n  Total members: " << total << "\n";
    }


    //  VIEW ALL BORROW RECORDS
    void viewAllRecords() {
        cout << "\n===== Borrow Records =====\n";

        BorrowRecord list[200];
        int total = loadAllRecords(list, 200);

        if (total == 0) {
            cout << "No borrow records found.\n";
            return;
        }

        for (int i = 0; i < total; i++) {
            cout << "\n  Record " << (i + 1) << ":\n";
            cout << "  Member   : " << list[i].memberName << " (ID: " << list[i].memberID << ")\n";
            cout << "  Book     : " << list[i].bookTitle << " (ID: " << list[i].bookID << ")\n";
            cout << "  Date     : " << list[i].borrowDate << "\n";
            cout << "  Status   : " << list[i].status << "\n";
            cout << "  -------------------------\n";
        }

        cout << "\n  Total records: " << total << "\n";
    }

};  // end of class Library


//   MAIN FUNCTION

int main() {

    Library lib;
    int choice;

    cout << "\n  ==========================================\n";
    cout << "       WELCOME TO LIBRARY MANAGEMENT        \n";
    cout << "  ==========================================\n";

    while (true) {

        cout << "\n  ----------- MAIN MENU -----------\n";
        cout << "  1.  Add New Book\n";
        cout << "  2.  Register New Member\n";
        cout << "  3.  Issue Book\n";
        cout << "  4.  Return Book\n";
        cout << "  5.  Search Book by Title\n";
        cout << "  6.  Search Book by Author\n";
        cout << "  7.  View All Books\n";
        cout << "  8.  View All Members\n";
        cout << "  9.  View All Borrow Records\n";
        cout << "  10. Exit\n";
        cout << "  ---------------------------------\n";
        cout << "  Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            lib.addBook();
        }
        else if (choice == 2) {
            lib.addMember();
        }
        else if (choice == 3) {
            lib.issueBook();
        }
        else if (choice == 4) {
            lib.returnBook();
        }
        else if (choice == 5) {
            lib.searchByTitle();
        }
        else if (choice == 6) {
            lib.searchByAuthor();
        }
        else if (choice == 7) {
            lib.viewAllBooks();
        }
        else if (choice == 8) {
            lib.viewAllMembers();
        }
        else if (choice == 9) {
            lib.viewAllRecords();
        }
        else if (choice == 10) {
            cout << "\n  Thank you for using the Library System. Goodbye!\n\n";
            break;
        }
        else {
            cout << "  Invalid choice. Please enter a number from 1 to 10.\n";
        }

    }

    return 0;
}
