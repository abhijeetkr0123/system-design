#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>


class Temperature {

public :
    explicit Temperature (double celsius) : celsius_(celsius) {
        if (celsius < -273.15) throw std::invalid_argument("Temperature must be above 273.15");
    }

    double getCelsius() const {
        return celsius_;
    }

    double getFahrenheit() const {
        double F = (celsius_ * (9.0 / 5)) + 32;
        return F;
    }

private :
    double celsius_;
};


void printTemp(const Temperature& t) {
    std::cout << t.getCelsius() << " " << t.getFahrenheit() << "\n";
}


class Ticket {

public:
    explicit Ticket(const std::string Num) : id_(assignId(Num)), Num_(Num) {}

    int getId() const {
        return id_;
    }

    const std::string& getNum() const {
        return Num_;
    }

    static int issuedCount() {
        return nextId_ - 1;
    }

private:
    inline static int nextId_ = 1;
    const int id_;
    const std::string Num_;

    static int assignId(const std::string& Num) {
        if (Num.empty()) throw std::invalid_argument("Vehicle number must not be empty");
        return nextId_ ++;
    }
};


void printTicket(const Ticket& T) {
    std::cout << "id of this ticket is: " << T.getId() << "and vehicle no is: " << T.getNum() << "\n";
}

int main() {
    Temperature T1(32);

    printTemp(T1);

    std::vector<std::string> inputs = {"AB123", "AB234", "", "AB345", "AB456"};

    for (const std::string& in : inputs) {
        try {
            Ticket t(in);
            printTicket(t);
        } catch (const std::invalid_argument& e) {
            std::cout << e.what() << "\n";
        }
    }

    std::cout << Ticket::issuedCount() << "\n";
}


// in case of issuing a new ticket, we should validate first so as to avoid issuing a new id to a vehicle whose number is empty.
// its better to validate first otherwise need to handle nextId in every constructor.