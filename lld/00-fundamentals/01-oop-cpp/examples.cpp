// Day 1 — all OOP pillars in one small, runnable checkout system.
// Build: g++ -std=c++17 -Wall -Wextra -o examples examples.cpp && ./examples
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ---------- ABSTRACTION: interfaces ----------
class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;
    virtual bool pay(double amount) = 0;
    virtual std::string name() const = 0;
};

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    virtual double apply(double amount) const = 0;
};

class NotificationSender {
public:
    virtual ~NotificationSender() = default;
    virtual void send(const std::string& to, const std::string& msg) = 0;
};

// ---------- INHERITANCE + POLYMORPHISM: implementations ----------
class UpiPayment final : public PaymentMethod {
public:
    explicit UpiPayment(std::string upiId) : upiId_(std::move(upiId)) {}
    bool pay(double amount) override {
        std::cout << "  [UPI] Charged " << amount << " to " << upiId_ << "\n";
        return true;
    }
    std::string name() const override { return "UPI"; }
private:
    std::string upiId_;
};

// ENCAPSULATION: balance can only change through pay()/topUp() which keep it valid.
class WalletPayment final : public PaymentMethod {
public:
    explicit WalletPayment(double balance) : balance_(balance) {}
    bool pay(double amount) override {
        if (amount > balance_) {
            std::cout << "  [Wallet] Insufficient balance (" << balance_ << ")\n";
            return false;
        }
        balance_ -= amount;
        std::cout << "  [Wallet] Paid " << amount << ", left " << balance_ << "\n";
        return true;
    }
    void topUp(double amount) {
        if (amount <= 0) throw std::invalid_argument("top-up must be positive");
        balance_ += amount;
    }
    std::string name() const override { return "Wallet"; }
private:
    double balance_;
};

class NoDiscount final : public DiscountStrategy {
public:
    double apply(double amount) const override { return amount; }
};

class PercentageDiscount final : public DiscountStrategy {
public:
    explicit PercentageDiscount(double pct) : pct_(pct) {
        if (pct < 0 || pct > 100) throw std::invalid_argument("bad percentage");
    }
    double apply(double amount) const override { return amount * (1 - pct_ / 100.0); }
private:
    double pct_;
};

class ConsoleNotifier final : public NotificationSender {
public:
    void send(const std::string& to, const std::string& msg) override {
        std::cout << "  [Notify " << to << "] " << msg << "\n";
    }
};

// ---------- ENCAPSULATED model ----------
class Item {
public:
    Item(std::string name, double price, int qty)
        : name_(std::move(name)), price_(price), qty_(qty) {
        if (price < 0 || qty <= 0) throw std::invalid_argument("invalid item");
    }
    double total() const { return price_ * qty_; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    double price_;
    int qty_;
};

// ---------- COMPOSITION + DEPENDENCY INJECTION ----------
// CheckoutService knows only interfaces. Adding CardPayment or a BOGO discount
// later requires ZERO changes here.
class CheckoutService {
public:
    explicit CheckoutService(std::shared_ptr<NotificationSender> notifier)
        : notifier_(std::move(notifier)) {}

    bool checkout(const std::string& user, const std::vector<Item>& cart,
                  PaymentMethod& payment, const DiscountStrategy& discount) {
        double subtotal = 0;
        for (const auto& item : cart) subtotal += item.total();
        double payable = discount.apply(subtotal);

        std::cout << user << ": subtotal " << subtotal << ", payable " << payable
                  << " via " << payment.name() << "\n";

        bool ok = payment.pay(payable);   // runtime polymorphism
        notifier_->send(user, ok ? "Order placed" : "Payment failed");
        return ok;
    }
private:
    std::shared_ptr<NotificationSender> notifier_;
};

int main() {
    auto notifier = std::make_shared<ConsoleNotifier>();
    CheckoutService service(notifier);

    std::vector<Item> cart{{"Keyboard", 1500, 1}, {"Mouse", 500, 2}};

    // Polymorphic objects stored by pointer (no slicing).
    std::vector<std::unique_ptr<PaymentMethod>> methods;
    methods.push_back(std::make_unique<UpiPayment>("abhi@upi"));
    methods.push_back(std::make_unique<WalletPayment>(1000));

    NoDiscount none;
    PercentageDiscount tenOff(10);

    service.checkout("alice", cart, *methods[0], tenOff);
    service.checkout("bob", cart, *methods[1], none);   // fails: low balance

    // Encapsulation in action: invalid state is rejected.
    try {
        Item bad("Broken", -5, 1);
    } catch (const std::invalid_argument& e) {
        std::cout << "Rejected invalid item: " << e.what() << "\n";
    }
    return 0;
}
