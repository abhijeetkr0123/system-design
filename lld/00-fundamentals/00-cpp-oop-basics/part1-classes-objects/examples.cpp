// Day 0 · Part 1 — Classes and Objects
// RULE: for each SECTION, write down your predicted output BEFORE running.
// Build & run:  g++ -std=c++17 -Wall -Wextra -o examples examples.cpp && ./examples
#include <iostream>
#include <string>

// ---------------------------------------------------------------
// A plain data bundle -> struct (everything public by default)
struct Point {
    int x = 0;
    int y = 0;
};

// ---------------------------------------------------------------
// An object with an invariant -> class (everything private by default)
// Invariant: speed_ is always between 0 and maxSpeed_.
class Car {
public:
    Car& accelerate(int by) {
        if (by <= 0) {
            std::cout << "  rejected accelerate(" << by << ")\n";
            return *this;
        }
        speed_ += by;
        if (speed_ > maxSpeed_) speed_ = maxSpeed_;
        return *this;                 // return THIS object, enables chaining
    }

    Car& brake(int by) {
        if (by <= 0) return *this;
        speed_ -= by;
        if (speed_ < 0) speed_ = 0;
        return *this;
    }

    int speed() { return speed_; }

    void printAddress() { std::cout << "  this = " << this << "\n"; }

private:
    int speed_ = 0;
    int maxSpeed_ = 120;
};

// ---------------------------------------------------------------
// Chaining done WRONG: returns a copy instead of a reference.
class BrokenCounter {
public:
    BrokenCounter increment() {        // NOTE: returns BrokenCounter, not BrokenCounter&
        ++count_;
        return *this;                  // returns a COPY of the object
    }
    int value() { return count_; }
private:
    int count_ = 0;
};

// ---------------------------------------------------------------
// Method declared inside, defined outside with ClassName::
class Thermostat {
public:
    void set(int celsius);
    int get() { return celsius_; }
private:
    int celsius_ = 20;
};

void Thermostat::set(int celsius) {
    if (celsius < 10 || celsius > 30) {
        std::cout << "  rejected " << celsius << "C (allowed 10..30)\n";
        return;
    }
    celsius_ = celsius;
}

int main() {
    std::cout << "SECTION 1: struct, public by default\n";
    Point p;
    p.x = 3;
    p.y = 4;
    std::cout << "  p = (" << p.x << ", " << p.y << ")\n";

    std::cout << "SECTION 2: two objects, separate data\n";
    Car a;
    Car b;
    a.accelerate(50);
    b.accelerate(10);
    std::cout << "  a=" << a.speed() << " b=" << b.speed() << "\n";

    std::cout << "SECTION 3: invariant is protected\n";
    a.accelerate(-30);
    a.accelerate(500);
    std::cout << "  a=" << a.speed() << "\n";
    a.brake(1000);
    std::cout << "  a=" << a.speed() << "\n";
    // a.speed_ = -500;   // <-- uncomment this line: read the compiler error, then re-comment it

    std::cout << "SECTION 4: chaining with Car& (reference)\n";
    Car c;
    c.accelerate(10).accelerate(20).brake(5);
    std::cout << "  c=" << c.speed() << "\n";

    std::cout << "SECTION 5: chaining with a COPY (bug!)\n";
    BrokenCounter bc;
    bc.increment().increment().increment();
    std::cout << "  bc=" << bc.value() << "\n";

    std::cout << "SECTION 6: `this` differs per object\n";
    std::cout << "  &a   = " << &a << "\n";
    a.printAddress();
    std::cout << "  &b   = " << &b << "\n";
    b.printAddress();

    std::cout << "SECTION 7: pointer to object uses ->\n";
    Car* ptr = &b;
    ptr->accelerate(5);
    std::cout << "  b=" << b.speed() << "\n";

    std::cout << "SECTION 8: method defined outside the class\n";
    Thermostat t;
    t.set(25);
    t.set(45);
    std::cout << "  t=" << t.get() << "\n";

    return 0;
}
