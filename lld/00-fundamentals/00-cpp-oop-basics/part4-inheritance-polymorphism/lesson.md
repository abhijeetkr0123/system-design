# Day 0 · Part 4: Inheritance, `virtual`, Interfaces, Polymorphism, Composition

> Goal: write code where **adding a new type = adding a new class**, with no `if/else` on types.
> This is the core skill every LLD round tests ("now add electric vehicles").

---

## 1. Inheritance: "is-a"

```cpp
class Vehicle {                       // base class
public:
    explicit Vehicle(std::string plate) : plate_(plate) {}
    const std::string& plate() const { return plate_; }
private:
    std::string plate_;
};

class Car : public Vehicle {          // Car IS-A Vehicle
public:
    explicit Car(std::string plate) : Vehicle(plate) {}   // call base constructor FIRST
};
```
- `Car` gets everything public from `Vehicle` (`c.plate()` works).
- `Car` **can't** touch `plate_`: private stays private, even to children.
- `protected:` means "private to outsiders, visible to derived classes". Use it rarely;
  prefer giving the base a proper method.
- Always write `public` inheritance (`class Car : public Vehicle`). Other kinds are rare.

**Order:** construction goes base → derived (the foundation before the walls).
Destruction is the reverse: derived → base.

---

## 2. `virtual`: the method chosen at runtime

You'll usually handle objects through a **base reference or pointer**, e.g. a parking lot holding all kinds of vehicles:
```cpp
const Vehicle& v = someCar;
v.wheels();     // which wheels()? Vehicle's or Car's?
```
| In the base | Call through `Vehicle&` / `Vehicle*` runs... |
|---|---|
| `int wheels() const` (not virtual) | **Vehicle's** version: decided at compile time from the *reference type* |
| `virtual int wheels() const` | **Car's** version: decided at runtime from the *real object* |

That runtime choice is **polymorphism**: one call, different behaviour per type.

In the derived class, always write **`override`**:
```cpp
int wheels() const override { return 4; }
```
If the signature doesn't match the base (a typo, missing `const`), `override` turns a silent
bug into a compile error.

---

## 3. Pure virtual, abstract classes, interfaces

```cpp
virtual double hourlyRate() const = 0;   // "= 0" → pure virtual: no body, MUST be overridden
```
- A class with any pure virtual function is **abstract**: you can't create one (`Vehicle v;` ❌).
  It only exists as a base.
- A class with **only** pure virtual functions (plus a virtual destructor) is an **interface**:
```cpp
class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;
    virtual bool pay(double amount) = 0;
};
```
In LLD, interfaces are how you mark **"this part varies"**: payment types, pricing rules,
notification channels.

---

## 4. Virtual destructor: never forget it

```cpp
std::unique_ptr<Vehicle> v = std::make_unique<Car>("KA01");
// v dies → deletes through a Vehicle*
```
If `~Vehicle()` isn't `virtual`, only `~Vehicle` runs and **`~Car` is skipped** (undefined
behaviour: leaks whatever `Car` owned).

> **Rule:** any class meant to be a base gets `virtual ~Base() = default;`. Interviewers check this.

---

## 5. Storing different types together

```cpp
std::vector<std::unique_ptr<Vehicle>> lot;
lot.push_back(std::make_unique<Car>("KA01"));
lot.push_back(std::make_unique<Bike>("KA02"));
for (const auto& v : lot) total += v->hourlyRate() * hours;   // no if/else on type
```
This is why Part 5 mattered: polymorphism needs **pointers or references**, and the
container owns the objects through `unique_ptr`.

**Slicing trap:** `std::vector<Vehicle>`, or passing a `Vehicle` **by value**, copies only the
`Vehicle` part. The `Car` part is sliced off and `virtual` stops working. (With an abstract base,
the compiler refuses outright, which is another reason to keep bases abstract.)

---

## 6. Composition: "has-a", the default choice

```cpp
class Order {
public:
    explicit Order(std::unique_ptr<PaymentMethod> pm) : payment_(std::move(pm)) {}
    bool checkout(double amount) { return payment_->pay(amount); }
private:
    std::unique_ptr<PaymentMethod> payment_;    // Order HAS-A payment method
};
```
| | Inheritance (is-a) | Composition (has-a) |
|---|---|---|
| Relationship | `Car` **is a** `Vehicle` | `Order` **has a** `PaymentMethod` |
| Fixed when? | compile time | can be swapped at runtime |
| Coupling | tight: child depends on base internals | loose: only the interface |

> **"Prefer composition over inheritance."** Inherit only for a genuine is-a relationship with a
> shared interface. To *reuse* code or *vary behaviour*, hold an interface pointer instead.
> (This is exactly the **Strategy pattern**, coming Dec 29.)

Test: *"Is a Stack a Vector?"* No, a stack **has** a vector inside. Inheriting would expose
`insert(middle)` and break the stack's invariant.

---

## 7. The four pillars (interview one-liners)
| Pillar | One line | C++ tool |
|---|---|---|
| **Encapsulation** | object guards its own state | `private`, methods, `const` |
| **Abstraction** | expose *what*, hide *how* | interfaces (pure virtual) |
| **Inheritance** | is-a, reuse an interface | `class D : public B` |
| **Polymorphism** | one call, behaviour by real type | `virtual` + `override` through `B&` / `B*` |

---

## Key terms
- **Base / derived class**, **is-a vs has-a**
- **`virtual`**: runtime dispatch · **`override`**: compiler-checked overriding
- **Pure virtual (`= 0`)**, **abstract class**, **interface**
- **Virtual destructor**, **object slicing**
- **Composition over inheritance**
