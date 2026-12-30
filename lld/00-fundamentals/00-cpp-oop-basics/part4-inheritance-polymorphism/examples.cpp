// Day 0 · Part 4: inheritance, virtual, interfaces, polymorphism
// Predict Sections 1, 2 and 3 before running.
// Build & run (PowerShell):
//   g++ -std=c++17 -Wall -Wextra examples.cpp -o examples.exe; if ($?) { .\examples.exe }
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Vehicle {                                   // abstract base
public:
    explicit Vehicle(std::string plate) : plate_(plate) { std::cout << "  Vehicle()\n"; }
    virtual ~Vehicle() { std::cout << "  ~Vehicle()\n"; }

    const std::string& plate() const { return plate_; }
    std::string kind() const { return "vehicle"; }       // NOT virtual
    virtual int wheels() const { return 0; }             // virtual, has a default
    virtual double hourlyRate() const = 0;               // pure virtual → Vehicle is abstract
private:
    std::string plate_;
};

class Car : public Vehicle {
public:
    explicit Car(std::string plate) : Vehicle(plate) { std::cout << "  Car()\n"; }
    ~Car() override { std::cout << "  ~Car()\n"; }

    std::string kind() const { return "car"; }          // hides Vehicle::kind (NOT an override)
    int wheels() const override { return 4; }
    double hourlyRate() const override { return 20; }
};

class Bike : public Vehicle {
public:
    explicit Bike(std::string plate) : Vehicle(plate) { std::cout << "  Bike()\n"; }
    ~Bike() override { std::cout << "  ~Bike()\n"; }

    int wheels() const override { return 2; }
    double hourlyRate() const override { return 10; }
};

void describe(const Vehicle& v) {                 // works for ANY vehicle
    std::cout << "  " << v.plate() << ": kind=" << v.kind()
              << " wheels=" << v.wheels() << " rate=" << v.hourlyRate() << "\n";
}

int main() {
    std::cout << "SECTION 1: construction / destruction order\n";
    {
        Car c("KA01");
        std::cout << "  -- car ready --\n";
    }

    std::cout << "SECTION 2: virtual vs non-virtual\n";
    Car car("KA02");
    const Vehicle& ref = car;
    std::cout << "  car.kind()   = " << car.kind() << "\n";
    std::cout << "  ref.kind()   = " << ref.kind() << "\n";
    std::cout << "  ref.wheels() = " << ref.wheels() << "\n";

    std::cout << "SECTION 3: one container, many types\n";
    std::vector<std::unique_ptr<Vehicle>> lot;
    lot.push_back(std::make_unique<Bike>("KA03"));
    lot.push_back(std::make_unique<Car>("KA04"));
    double total = 0;
    for (const auto& v : lot) {
        describe(*v);
        total += v->hourlyRate() * 3;              // 3 hours, no if/else on type
    }
    std::cout << "  total for 3h = " << total << "\n";
    lot.clear();
    std::cout << "  lot cleared\n";

    std::cout << "SECTION 4: abstract class\n";
    // Vehicle v("KA05");   // <-- uncomment: read the error, then re-comment

    std::cout << "END OF MAIN\n";
    return 0;
}
