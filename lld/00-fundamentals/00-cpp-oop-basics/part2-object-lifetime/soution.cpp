#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

class student {

public : 
    student (std::string name, int marks) : name_(name), marks_(marks) {
        if (name.empty()) throw std::invalid_argument("name must not be empty");
        if (marks < 0 or marks > 100) throw std::invalid_argument("marks must be in 0...100");
        std::cout << "student" << " " << name_ << " created\n";
    }

    ~student() {
        std::cout << "student" << " " << name_ << " destroyed\n"; 
    }

    bool setMarks(int marks) {
        if (marks < 0 or marks > 100) return false;
        marks_ = marks;
        return true;
    }

    int getMarks() {
        return marks_;
    }

    std::string getName() {
        return name_;
    }

private :
    std::string name_;
    int marks_;
};


struct StudentInput {
    std::string name;
    int marks;
};



class Temperature {

public :
    explicit Temperature (double celsius) : celsius_(celsius) {
        if (celsius < -273.15) throw std::invalid_argument("Temperature must be above 273.15");
    }

    double getCelsius() {
        return celsius_;
    }

    double getFahrenheit() {
        double F = (celsius_ * (9.0 / 5)) + 32;
        return F;
    }

private :
    double celsius_;
};


void printTemp(Temperature t) {
    std::cout << t.getCelsius() << " " << t.getFahrenheit() << "\n";
}
//printTemp(36.6) wont compile cause the constructor is explicit so it needs the Temperature.


class Tracer {

public : 

    explicit Tracer (std::string name) : name_(name) {
        if(name_.empty()) throw std::invalid_argument("name must not be empty");
        std::cout << "+" << name_ << " created\n";
    }

    ~Tracer () {
        std::cout << "-" << name_ << "\n";
    }

private: 
    std::string name_;
};

void callfunc() {
    Tracer F("FUNC");
}

int main() {

    std::vector<StudentInput> inputs = {
        {"Ram", 50},
        {"", 2},
        {"Rohan", 101},
    };

    for (const auto& in : inputs) {
        try {
            student s(in.name, in.marks);

        } catch (const std::invalid_argument &e) {
            std::cout << "rejected: " << e.what() << "\n";
        }
    }

    std::cout << "program gracefully finished\n";


    std::vector<double> temp = {36.6, -273.15, -273.16, -500};

    for (const auto& c : temp) {
        try {
            Temperature t(c);
            printTemp(t);
        } catch (const std::invalid_argument &e) {
            std::cout << "rejected: " << e.what() << "\n";
        }
    }

    Tracer A("MAIN");

    std::cout << "before inner block\n";
    {
        Tracer B("INNER1");
        Tracer C("INNER2");
    }


    std::cout << "after inner block\n";

    Tracer *c = new Tracer("HEAP");

    callfunc();

    std::cout << "before delete\n";
    delete c;
    std::cout << "after delete\n";
}


// prediction : 

// +MAIN created
// before inner block
// +INNER1 created
// +INNER2 created
// -INNER2
// -INNER1 
// after inner block 
// +HEAP created 
// +FUNC created 
// -FUNC 
// before delete 
// -HEAP 
// after delete 
// -MAIN