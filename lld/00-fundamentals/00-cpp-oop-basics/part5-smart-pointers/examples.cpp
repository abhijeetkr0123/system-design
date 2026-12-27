// Day 0 · Part 5: smart pointers & ownership
// Predict the output of Sections 1, 2 and 4 before running.
// Build & run (PowerShell):
//   g++ -std=c++17 -Wall -Wextra examples.cpp -o examples.exe; if ($?) { .\examples.exe }
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Res prints when it is created and destroyed, so you can SEE ownership.
class Res {
public:
    explicit Res(std::string name) : name_(name) { std::cout << "  + " << name_ << "\n"; }
    ~Res() { std::cout << "  - " << name_ << "\n"; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

void show(const Res& r) { std::cout << "  show " << r.name() << "\n"; }   // just reads
void sink(std::unique_ptr<Res> r) {                                       // takes ownership
    std::cout << "  sink got " << r->name() << "\n";
}                                                                         // r dies here

std::unique_ptr<Res> factory(const std::string& name) {                   // gives ownership
    return std::make_unique<Res>(name);
}

int main() {
    std::cout << "SECTION 1: unique_ptr and scope\n";
    {
        auto a = std::make_unique<Res>("A");
        show(*a);
        std::cout << "  leaving block\n";
    }
    std::cout << "  after block\n";

    std::cout << "SECTION 2: moving ownership\n";
    auto b = std::make_unique<Res>("B");
    // auto copyB = b;              // <-- uncomment: read the error, then re-comment
    auto c = std::move(b);
    std::cout << "  b is " << (b ? "full" : "empty") << ", c holds " << c->name() << "\n";
    sink(std::move(c));
    std::cout << "  after sink, c is " << (c ? "full" : "empty") << "\n";

    std::cout << "SECTION 3: factory + vector of owners\n";
    std::vector<std::unique_ptr<Res>> owners;
    owners.push_back(factory("X"));
    owners.push_back(factory("Y"));
    for (const auto& p : owners) show(*p);
    owners.clear();
    std::cout << "  cleared\n";

    std::cout << "SECTION 4: shared_ptr reference count\n";
    auto s1 = std::make_shared<Res>("S");
    std::cout << "  count=" << s1.use_count() << "\n";
    {
        auto s2 = s1;
        std::cout << "  count=" << s1.use_count() << "\n";
    }
    std::cout << "  count=" << s1.use_count() << "\n";

    std::cout << "SECTION 5: weak_ptr\n";
    std::weak_ptr<Res> w = s1;
    std::cout << "  count=" << s1.use_count() << " expired=" << w.expired() << "\n";
    if (auto locked = w.lock()) std::cout << "  locked " << locked->name() << "\n";
    s1.reset();                      // give up ownership
    std::cout << "  expired=" << w.expired() << "\n";

    std::cout << "END OF MAIN\n";
    return 0;
}
