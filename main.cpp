// Library Management System - OOPM Mini Project (C++17)
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

namespace lib {                                   // Namespace

// User-defined exception (inheritance from a standard class)
class LibraryError : public runtime_error {
public:
    explicit LibraryError(const string& msg) : runtime_error(msg) {}
};

// Abstract class: abstraction through pure virtual functions
class Item {
private:                                          // Encapsulation / data hiding
    int id;
    string title;
    bool issued;
    static int count;                             // Static data member
protected:
    Item(int id, const string& title) : id(id), title(title), issued(false) { ++count; }
    Item(const Item& o) : id(o.id), title(o.title), issued(o.issued) { ++count; } // Copy constructor
public:
    virtual ~Item() { --count; }                  // Virtual destructor
    int getId() const { return id; }              // Inline, const member functions
    const string& getTitle() const { return title; }
    bool isIssued() const { return issued; }
    static int getCount() { return count; }       // Static member function

    void issue() {
        if (issued) throw LibraryError("Item is already issued");
        issued = true;
    }
    void giveBack() {
        if (!issued) throw LibraryError("Item was not issued");
        issued = false;
    }

    virtual string type() const = 0;              // Pure virtual functions
    virtual string details() const = 0;
    virtual double fine(int lateDays) const { return lateDays * 2.0; } // Virtual function

    bool operator<(const Item& o) const { return id < o.id; }     // Binary operator overloading
    bool operator==(const Item& o) const { return id == o.id; }
    friend ostream& operator<<(ostream& out, const Item& i);      // Friend function
};
int Item::count = 0;                              // Scope resolution operator

ostream& operator<<(ostream& out, const Item& i) {
    out << i.id << " | " << i.type() << " | " << i.title << " | " << i.details()
        << " | " << (i.issued ? "Issued" : "Available");
    return out;
}

class Book : public Item {                        // Single + hierarchical inheritance
    string author;
public:
    Book(int id, const string& t, const string& a) : Item(id, t), author(a) {}
    string type() const override { return "Book"; }               // Function overriding
    string details() const override { return "Author: " + author; }
};

class ReferenceBook : public Book {               // Multilevel inheritance
public:
    using Book::Book;                             // Inherited constructor
    string type() const override { return "Reference"; }
    double fine(int d) const override { return d * 10.0; }
};

class Magazine : public Item {
    int issueNo;
public:
    Magazine(int id, const string& t, int n = 1) : Item(id, t), issueNo(n) {} // Default argument
    string type() const override { return "Magazine"; }
    string details() const override { return "Issue: " + to_string(issueNo); }
    double fine(int d) const override { return d * 1.0; }
};

// Hybrid + multiple inheritance, with a virtual base class to solve the diamond problem
class Person {
protected:
    string name;
public:
    Person() : name("Unknown") {}                 // Default constructor
    explicit Person(const string& n) : name(n) {} // Parameterized constructor
};
class Student : virtual public Person {
protected:
    int roll = 0;
};
class Staff : virtual public Person {
protected:
    string dept = "Library";
};
class StudentAssistant : public Student, public Staff {
public:
    StudentAssistant(const string& n, int r) : Person(n) { this->roll = r; } // this pointer
    void show() const {
        cout << "On duty: " << name << " (Roll " << roll << ", " << dept << ")\n";
    }
};

// Operator overloading (+, prefix ++) and type conversion
class Money {
    double amt;
public:
    Money(double a = 0) : amt(a) {}                          // double -> Money
    explicit operator double() const { return amt; }         // Money -> double
    Money operator+(const Money& m) const { return Money(amt + m.amt); }
    Money& operator++() { ++amt; return *this; }
};

// Class template
template <class T>
class Catalog {
    vector<unique_ptr<T>> items;                  // STL + smart pointers (RAII)
public:
    void add(unique_ptr<T> item) {
        for (const auto& i : items)
            if (*i == *item) throw LibraryError("ID already exists");
        items.push_back(move(item));
    }
    T& find(int id) const {                       // Function overloading: by ID
        for (const auto& i : items)
            if (i->getId() == id) return *i;
        throw LibraryError("No item with that ID");
    }
    T& find(const string& title) const {          // Function overloading: by title
        for (const auto& i : items)
            if (i->getTitle() == title) return *i;
        throw LibraryError("No item with that title");
    }
    void list() {
        sort(items.begin(), items.end(),
             [](const unique_ptr<T>& a, const unique_ptr<T>& b) { return *a < *b; });
        if (items.empty()) cout << "Catalog is empty\n";
        for (const auto& i : items) cout << *i << '\n';  // Runtime polymorphism
    }
    void save(const string& file) const {         // File handling: write
        ofstream out(file);
        if (!out) throw LibraryError("Cannot open " + file);
        for (const auto& i : items) out << *i << '\n';
    }
};

// Function template
template <class T>
T maximum(T a, T b) { return a > b ? a : b; }

} // namespace lib

using namespace lib;

// Safe input helpers
int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number\n";
    }
}
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) exit(0);
    return s;
}

int main() {
    Catalog<Item> catalog;                        // Objects
    catalog.add(make_unique<Book>(101, "Let Us C++", "Kanetkar"));
    catalog.add(make_unique<ReferenceBook>(102, "Java Reference", "Schildt"));
    catalog.add(make_unique<Magazine>(103, "Tech Today", 12));
    StudentAssistant helper("Asha", 21);
    Money totalFine;
    helper.show();

    int choice;
    do {
        cout << "\n1.List 2.Add book 3.Issue 4.Return 5.Search title 6.Save 7.Stats 0.Exit\n";
        choice = readInt("Choice: ");
        try {                                     // Exception handling
            if (choice == 1) catalog.list();
            else if (choice == 2) {
                int id = readInt("ID: ");
                string t = readLine("Title: ");
                string a = readLine("Author: ");
                catalog.add(make_unique<Book>(id, t, a));
                cout << "Added\n";
            } else if (choice == 3) {
                catalog.find(readInt("ID: ")).issue();
                cout << "Issued\n";
            } else if (choice == 4) {
                Item& item = catalog.find(readInt("ID: "));
                int late = maximum(readInt("Late days: "), 0);
                item.giveBack();
                Money f = item.fine(late);        // Dynamic binding
                totalFine = totalFine + f;
                cout << "Returned. Fine: Rs " << static_cast<double>(f) << '\n';
            } else if (choice == 5) cout << catalog.find(readLine("Title: ")) << '\n';
            else if (choice == 6) {
                catalog.save("library.txt");
                cout << "Saved to library.txt\n";
            } else if (choice == 7)
                cout << "Items: " << Item::getCount()
                     << ", Fine collected: Rs " << static_cast<double>(totalFine) << '\n';
            else if (choice != 0) cout << "Invalid choice\n";
        } catch (const LibraryError& e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (choice != 0);
}
