# Day 1 — OOP in C++, the LLD way

You know OOP from college. This lesson covers OOP **as interviewers judge it in LLD**:
each pillar → why it matters in design → C++ mechanics → common mistakes.
Run `examples.cpp` alongside this file.

---

## 1. Encapsulation — protect invariants

**Idea:** an object owns its state and is the only one allowed to change it, through
methods that keep the object *valid*.

```cpp
class BankAccount {
public:
    explicit BankAccount(std::string id) : id_(std::move(id)) {}
    void deposit(double amount) {
        if (amount <= 0) throw std::invalid_argument("amount must be positive");
        balance_ += amount;
    }
    double balance() const { return balance_; }   // read-only access
private:
    std::string id_;
    double balance_ = 0;   // invariant: never negative
};
```

**LLD rule:** fields `private`, behavior `public`. Avoid blind `getX()/setX()` pairs —
a `setBalance()` would let anyone break the invariant. Ask: *what operations does this
object support?* (`deposit`, `withdraw`), not *what fields does it have?*

❌ Mistake: `struct ParkingSpot { bool occupied; }` and services flipping `occupied` directly.
✅ `spot.park(vehicle)` / `spot.unpark()` that validate state.

---

## 2. Abstraction — depend on *what*, not *how*

**Idea:** expose a contract (interface), hide the implementation.

In C++ an interface = class with only **pure virtual** functions + **virtual destructor**:

```cpp
class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;          // ALWAYS virtual dtor in a base class
    virtual bool pay(double amount) = 0;          // pure virtual = "must implement"
    virtual std::string name() const = 0;
};
```

**Why virtual destructor?** If you `delete` a derived object through a base pointer
(which `unique_ptr<Base>` does), without a virtual dtor the derived destructor never
runs → undefined behavior. Interviewers notice this.

---

## 3. Inheritance — "is-a", use sparingly

```cpp
class UpiPayment : public PaymentMethod {
public:
    bool pay(double amount) override { ... }     // `override` = compiler checks the signature
    std::string name() const override { return "UPI"; }
};
```

- Always write `override`. Typos in signatures silently create a new function otherwise.
- Use `final` on classes not meant to be extended.
- Use inheritance for **interface implementation** (very common in LLD).
  Be suspicious of **deep implementation inheritance** (`Vehicle → Car → SportsCar → ...`).

---

## 4. Polymorphism — the engine of extensibility

**Runtime polymorphism**: call through a base pointer/reference, the right derived
method runs (virtual dispatch).

```cpp
void checkout(PaymentMethod& method, double amt) {
    method.pay(amt);   // works for UPI, Card, Wallet, and any FUTURE method
}
```

This is THE most important idea in machine coding: **new behavior = new class**,
existing code untouched (Open/Closed Principle, Day 4).

❌ The anti-pattern interviewers hate:
```cpp
if (type == "UPI") {...} else if (type == "CARD") {...} else if ...
```
✅ Each branch becomes a class implementing an interface.

**Object slicing** — classic C++ trap:
```cpp
std::vector<PaymentMethod> v;   // won't even compile for abstract class
Card c; PaymentMethod p = c;    // if base were concrete: derived part "sliced off"
```
Store polymorphic objects via pointers: `std::vector<std::unique_ptr<PaymentMethod>>`.

---

## 5. Composition over inheritance — "has-a"

**Idea:** build behavior by *holding* objects rather than *being* them.

```cpp
class Order {
    std::unique_ptr<PaymentMethod> payment_;   // Order HAS-A payment method
    std::unique_ptr<DiscountStrategy> discount_;
};
```

Why interviewers prefer it:
- Behavior can be swapped at runtime (`setDiscount(...)`).
- No class explosion: `UpiOrderWithFestiveDiscount` ❌ vs Order + UPI + FestiveDiscount ✅.

**Rule of thumb:** inheritance only for "is-a + implements interface";
everything else → composition.

---

## 6. Dependency injection (preview of Day 5)

Don't `new` your dependencies inside a class; **receive them** through the constructor.

```cpp
class OrderService {
public:
    explicit OrderService(std::shared_ptr<NotificationSender> notifier)
        : notifier_(std::move(notifier)) {}
private:
    std::shared_ptr<NotificationSender> notifier_;
};
```
Now `OrderService` works with Email, SMS, or a fake one for testing — without changes.

---

## Cheat sheet

| Concept | C++ tool | LLD smell if missing |
|---|---|---|
| Encapsulation | `private` fields, behavior methods, validation | public fields, setters everywhere |
| Abstraction | pure virtual interface + virtual dtor | services depend on concrete classes |
| Inheritance | `public` inheritance, `override`, `final` | deep hierarchies, missing `override` |
| Polymorphism | `virtual`, base `&` / `unique_ptr<Base>` | `if/else` / `switch` on type strings |
| Composition | member `unique_ptr<Interface>` | class explosion |
| DI | constructor injection | `new ConcreteX()` inside services |

---

## Your exercise → `exercise.md`
