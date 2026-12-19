// Task 1 

#include <iostream>
#include <string>

class Rectangle {

    int width_ = 1, height_ = 1;

public :

    bool resize (int width, int height) {
        if (width <= 0 || height <= 0) {
            std::cout << "Invalid height or width" << "\n";
            return false;
        }

        width_ = width;
        height_ = height;
        return true;
    }

    int area () {
        return width_ * height_ ;
    }

    int perimeter () {
        return 2 * (width_ + height_);
    }

    
    bool scale (int factor) {
        if (factor <= 0) {
            std::cout << "Invalid factor" << "\n";
            return false;
        }

        width_ *= factor;
        height_ *= factor;
        return true;
    }

};

class Counter {
    
    int value_ = 0;

public :    
    Counter& increment() {
        value_ += 1;
        return *this;
    }

    Counter& decrement() {
        if (value_ == 0) {
            std::cout << "Already 0, Cannot be decremented\n";
            return *this;
        }
        value_ -= 1;
        return *this;
    }

    Counter& reset() {
        value_ = 0;
        return *this;
    }

    int value() {
        return value_;
    }

};

class BankAccount {
    int balance_ = 0, count_ = 0;

public :
    
    bool deposit(int amount) {
        if (amount <= 0) {
            std::cout << "Invalid amount" << "\n";
            return false;
        }
        balance_ += amount;
        count_ += 1;
        return true;
    }

    bool withdraw(int amount) {

        if (amount <= 0) {
            std::cout << "Invalid amount\n";
            return false;
        }
        if (amount > balance_) {
            std::cout << "Insufficient balance" << "\n";
            return false;
        }
        balance_ -= amount;
        count_ += 1;
        return true;
    }

    int transactionCount() {
        return count_;
    }

    int balance() {
        return balance_;
    }
};

class Student {
    std::string name_ = "Not Set Yet";
    int marks_ = 0;        // valid range: 0..100

public : 
    bool setName(std::string name) {
        if (name == "") {
            std::cout << "Invalid Name\n";
            return false;
        }
        name_ = name;
        return true;
    }
    
    bool setMarks(int marks) {
        if (marks < 0 || marks > 100) {
            std::cout << "Invalid marks\n";
            return false;
        }
        marks_ = marks;
        return true;
    }

    std::string getName() {
        return name_;
    }

    int getMarks() {
        return marks_;
    }
};


int main() {
    Rectangle R1, R2;
    Counter C1, C2;
    BankAccount BA1, BA2;
    Student S1, S2;

    std::cout << R1.area() << " ";
    bool b = R1.resize(2,0);
    if (!b) {
        std::cout << "resize failed\n";
    } else {
        std::cout << "resize successful\n";
    }
    R1.resize(3, 4);
    std::cout << R1.area() << "   ";
    R1.scale(0);
    R1.scale(4);

    std::cout << R1.area() << " " << R1.perimeter() << "\n";

    std::cout << C1.value() << " ";
    C2.decrement();
    C1.increment().increment().decrement().increment();
    std::cout << C1.value() << " " << C2.value() << "\n";

    BA1.deposit(50);
    std::cout << BA1.balance() << " " << BA2.balance() << "\n";
    BA2.withdraw(2);
    BA1.withdraw(50);
    BA1.deposit(0);
    BA2.withdraw(-100);
    std::cout << BA1.balance() << " " << BA2.balance() << BA1.transactionCount() << "\n";

    S1.setName("Ram");
    S1.setMarks(101);
    S2.setMarks(52);
    S2.setName("");
    std::cout << S1.getName() << " " << S2.getMarks() << " " << S2.getName();
    S1.setMarks(-1);
    S2.setMarks(0);
    std::cout << S1.getMarks() << " " << S2.getMarks() << "\n";
    S2.setMarks(100);
    std::cout << S2.getMarks();
}

