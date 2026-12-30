#include<iostream>
#include<string>
#include<stdexcept>
#include<memory>


class PaymentMethod {

public:

    virtual ~PaymentMethod() = default;
    virtual bool pay(const double amount) = 0;
    virtual const std::string& name() const = 0;

};

class CardPayment : public PaymentMethod {
public:

    explicit CardPayment(double limit) : limit_(limit) {}

    bool pay (const double amount) override {
        return amount <= limit_;
    }

    const std::string& name() const override {
        return name_;
    }

private:
    const double limit_;
    const std::string name_ = "CardPayment";
};


class UpiPayment : public PaymentMethod {
public:

    bool pay(const double) override {
        return true;
    }

    const std::string& name() const override {
        return name_;
    }

private:
    const std::string name_ = "UpiPayment";
};

class WalletPayment : public PaymentMethod {
public:

    explicit WalletPayment(double balance) : balance_(balance) {}

    bool pay(const double amount) override {
        if(amount > balance_) return false;
        balance_ -= amount;
        return true;
    }

    const std::string& name() const override {
        return name_;
    }

private:
    double balance_;
    const std::string name_ = "WalletPayment";
};

class Order {
public:
    explicit Order(std::unique_ptr<PaymentMethod> pm) : payment_(std::move(pm)) {}
    bool checkout(double amount) { 
        bool transaction = payment_->pay(amount); 
        if(transaction) std::cout << "success via " << payment_->name() << "\n";
        else std::cout << "failure via " << payment_->name() << "\n";
        return transaction;
    }
private:
    std::unique_ptr<PaymentMethod> payment_;    // Order HAS-A payment method
};

int main() {
    Order a(std::make_unique<CardPayment>(100000.00));
    Order b(std::make_unique<UpiPayment>());
    Order c(std::make_unique<WalletPayment>(10000.18));

    a.checkout(18922.84);
    b.checkout(5400000.00);
    c.checkout(6000.54);
    c.checkout(3999.78);

    return 0;

}