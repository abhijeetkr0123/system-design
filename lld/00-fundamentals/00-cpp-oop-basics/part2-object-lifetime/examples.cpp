// Day 0 · Part 2 — Constructors, Destructors & Object Lifetime
// RULE: predict EVERY section's output (in order!) BEFORE running.
// Build & run (PowerShell):
//   g++ -std=c++17 -Wall -Wextra -o examples examples.cpp; .\examples.exe
#include <iostream>
#include <stdexcept>
#include <string>

// ---------------------------------------------------------------
// Tracer: prints when it is born and when it dies.
class Tracer {
public:
    explicit Tracer(std::string name) : name_(name) {
        std::cout << "  + " << name_ << "\n";
    }
    ~Tracer() {
        std::cout << "  - " << name_ << "\n";
    }
private:
    std::string name_;
};

// ---------------------------------------------------------------
// Overloaded constructors + initializer list
class Point {
public:
    Point() : x_(0), y_(0) {}
    Point(int x, int y) : x_(x), y_(y) {}
    void print() const { std::cout << "  (" << x_ << ", " << y_ << ")\n"; }
private:
    int x_;
    int y_;
};

// ---------------------------------------------------------------
// Constructor that refuses invalid input by throwing
class Student {
public:
    Student(std::string name, int marks) : name_(name), marks_(marks) {
        if (name_.empty()) throw std::invalid_argument("name must not be empty");
        if (marks_ < 0 || marks_ > 100) throw std::invalid_argument("marks must be 0..100");
        std::cout << "  Student " << name_ << " created\n";
    }
    ~Student() { std::cout << "  Student " << name_ << " destroyed\n"; }
private:
    std::string name_;
    int marks_;
};

// ---------------------------------------------------------------
// explicit vs implicit conversion
class LooseWallet {                       // NOT explicit
public:
    LooseWallet(int balance) : balance_(balance) {}
    int balance() const { return balance_; }
private:
    int balance_;
};

class StrictWallet {                      // explicit
public:
    explicit StrictWallet(int balance) : balance_(balance) {}
    int balance() const { return balance_; }
private:
    int balance_;
};

void payLoose(LooseWallet w)   { std::cout << "  paid from wallet with " << w.balance() << "\n"; }
void payStrict(StrictWallet w) { std::cout << "  paid from wallet with " << w.balance() << "\n"; }

// ---------------------------------------------------------------
// RAII: cleanup is guaranteed, even with an early return
class FileHandle {
public:
    explicit FileHandle(std::string path) : path_(path) { std::cout << "  open " << path_ << "\n"; }
    ~FileHandle() { std::cout << "  close " << path_ << "\n"; }
private:
    std::string path_;
};

void process(bool fail) {
    FileHandle f("data.txt");
    if (fail) {
        std::cout << "  error! returning early\n";
        return;
    }
    std::cout << "  processing done\n";
}

int main() {
    std::cout << "SECTION 1: overloaded constructors\n";
    Point p1;
    Point p2(3, 4);
    p1.print();
    p2.print();

    std::cout << "SECTION 2: scope decides lifetime\n";
    {
        Tracer a("A");
        {
            Tracer b("B");
            std::cout << "  inner scope ending\n";
        }
        std::cout << "  outer scope ending\n";
    }

    std::cout << "SECTION 3: same scope -> reverse order\n";
    {
        Tracer x("X");
        Tracer y("Y");
        Tracer z("Z");
    }

    std::cout << "SECTION 4: heap objects ignore scope\n";
    Tracer* h = nullptr;
    {
        h = new Tracer("HEAP");
        Tracer s("STACK");
    }
    std::cout << "  after the scope\n";
    delete h;
    std::cout << "  after delete\n";

    std::cout << "SECTION 5: constructor throws -> object never exists\n";
    try {
        Student ok("Ram", 85);
        Student bad("Shyam", 150);
        std::cout << "  this line never prints\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "  caught: " << e.what() << "\n";
    }

    std::cout << "SECTION 6: implicit conversion vs explicit\n";
    payLoose(500);                  // compiles: silently becomes payLoose(LooseWallet(500))
    payStrict(StrictWallet(700));   // must be explicit
    // payStrict(700);              // <-- uncomment: read the error, then re-comment

    std::cout << "SECTION 7: RAII cleans up on every path\n";
    process(false);
    process(true);

    std::cout << "SECTION 8: leaving main\n";
    Tracer last("LAST");
    return 0;
}
