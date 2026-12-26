// Day 0 · Part 3 — const & static
// Predict Sections 1 and 3 before running.
// Build & run (PowerShell):
//   g++ -std=c++17 -Wall -Wextra -o examples examples.cpp; .\examples.exe
#include <iostream>
#include <string>

// ---------------------------------------------------------------
// Heavy: prints when it is created AND when it is COPIED.
// The "copy constructor" Heavy(const Heavy&) runs every time a Heavy is copied.
class Heavy {
public:
    explicit Heavy(std::string name) : name_(name) { std::cout << "  construct " << name_ << "\n"; }
    Heavy(const Heavy& other) : name_(other.name_) { std::cout << "  COPY " << name_ << "\n"; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

void byValue(Heavy h)           { std::cout << "  byValue got " << h.name() << "\n"; }
void byConstRef(const Heavy& h) { std::cout << "  byConstRef got " << h.name() << "\n"; }

// ---------------------------------------------------------------
// const member functions
class Account {
public:
    explicit Account(int balance) : balance_(balance) {}
    int balance() const { return balance_; }     // const: only reads
    void deposit(int amount) { balance_ += amount; }  // not const: modifies
private:
    int balance_;
};

void showBalance(const Account& acc) {
    std::cout << "  balance = " << acc.balance() << "\n";   // OK: balance() is const
    // acc.deposit(100);   // <-- uncomment: read the error, then re-comment
}

// ---------------------------------------------------------------
// static: auto-generated ids
class Order {
public:
    explicit Order(std::string item) : id_(nextId_++), item_(item) {}
    int id() const { return id_; }
    const std::string& item() const { return item_; }
    static int totalCreated() { return nextId_ - 1; }
private:
    inline static int nextId_ = 1;   // shared by ALL orders
    const int id_;                   // fixed per order
    const std::string item_;
};

// ---------------------------------------------------------------
// static local variable
int nextTicketNumber() {
    static int n = 0;   // initialized once
    return ++n;
}

int main() {
    std::cout << "SECTION 1: pass by value vs const&\n";
    Heavy big("BIG");
    byValue(big);
    byConstRef(big);

    std::cout << "SECTION 2: const member functions\n";
    Account acc(500);
    showBalance(acc);
    const Account frozen(100);
    std::cout << "  frozen = " << frozen.balance() << "\n";
    // frozen.deposit(50);   // <-- uncomment: why does this fail?

    std::cout << "SECTION 3: static shared counter\n";
    std::cout << "  created so far: " << Order::totalCreated() << "\n";
    Order a("pizza");
    Order b("burger");
    {
        Order c("fries");
        std::cout << "  " << c.item() << " id=" << c.id() << "\n";
    }
    Order d("coke");
    std::cout << "  " << a.item() << " id=" << a.id() << "\n";
    std::cout << "  " << d.item() << " id=" << d.id() << "\n";
    std::cout << "  created so far: " << Order::totalCreated() << "\n";

    std::cout << "SECTION 4: static local\n";
    std::cout << "  " << nextTicketNumber() << " " << nextTicketNumber() << " "
              << nextTicketNumber() << "\n";
    return 0;
}


// prediction :

// SECTION 1: pass by value vs const&\n 

// construct BIG
// byvalue got BIG
// compile error because byConstRef need const object

// SECTION 3: static shared counter\n

//   created so far: 0
//   fries id="3"
//   pizza id="1"
//   coke id="4"
//   created so far: 4