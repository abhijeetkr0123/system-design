# Day 0 · Part 3 — `const` and `static` (lean)

Two keywords that turn "code that works" into "code an interviewer trusts".
- **`const`** = *"this won't change"*. The compiler enforces your promise.
- **`static`** = *"this belongs to the class, not to any one object"*.

---

## PART A — `const`

### 1. `const` variables
```cpp
const int MAX_SEATS = 100;
MAX_SEATS = 200;              // ❌ compile error
```
Use named constants instead of magic numbers: `if (marks > MAX_MARKS)` reads better than
`if (marks > 100)`.

### 2. Passing parameters: value vs `&` vs `const&`
You already met this in DSA (`vector<int>& nums`). Here's the full rule:

| Signature | What happens | Use when |
|---|---|---|
| `void f(std::string s)` | **Copies** the argument | Small, cheap types: `int`, `double`, `bool`, `char` |
| `void f(std::string& s)` | No copy. `f` **can modify** the caller's object | You *intend* to modify it |
| `void f(const std::string& s)` | No copy. `f` **cannot modify** it | ✅ **Default for objects**: strings, vectors, your classes |

```cpp
void printTemp(const Temperature& t);   // no copy, and the caller's object is safe
```
Copying a `std::string` or `std::vector` means allocating and copying every element. For your
own classes it means running the copy constructor (see `examples.cpp`, Section 1).
`const&` avoids that and promises the caller you won't touch their object.

> In an LLD round, passing `std::string` / `std::vector` / your own objects **by value** for
> no reason is a visible smell. Use `const&`.

### 3. `const` member functions: the one that bites
```cpp
class Temperature {
public:
    double celsius() const { return celsius_; }   // ← const AFTER the parameter list
    void   set(double c)   { celsius_ = c; }      // not const: it modifies
};
```
`const` after a method means: **"this method does not modify the object."** Inside it, every
member is read-only. Writing `celsius_ = 5;` there is a compile error.

**Why it matters:** through a `const` object or a `const&`, you may call **only `const`
methods**.
```cpp
void printTemp(const Temperature& t) {
    std::cout << t.celsius();      // ✅ only if celsius() is marked const
}
```
If `celsius()` is *not* marked `const`, that line fails to compile, because the compiler can't be sure
`celsius()` won't modify `t`. This is the #1 surprise when people start using `const&`.

**Rule:** mark every method that doesn't change the object `const`: getters, `area()`,
`fahrenheit()`, `isFree()`... In interviews this is called **const-correctness**.

### 4. `const` data members: values that never change after birth
```cpp
class Ticket {
public:
    Ticket(int id, std::string vehicle) : id_(id), vehicle_(vehicle) {}
private:
    const int id_;               // fixed for the object's whole life
    const std::string vehicle_;
};
```
- Must be set in the **initializer list** (Part 2: you can't assign a `const` later).
- **LLD use:** IDs, creation timestamps, a vehicle's plate number. Things that must never change.

### 5. Returning `const&` from getters
```cpp
const std::string& name() const { return name_; }
```
- `const std::string&` avoids copying the string on every call, and the caller can't modify it.
- ⚠️ Never return a **non-const** reference to private data (`std::string& name()`). It gives
  callers a back door to change it, and encapsulation is gone.
- Returning `const&` to a member is safe because the member lives as long as the object.
  Never return a reference to a **local** variable (it's dangling, from Part 2).

---

## PART B — `static`

### 6. `static` data members: one copy shared by all objects
A normal member exists **once per object**. A `static` member exists **once per class**.
```cpp
class Order {
public:
    Order() : id_(nextId_++) {}          // each new order takes the next id
    int id() const { return id_; }
private:
    inline static int nextId_ = 1;       // ONE counter shared by every Order (C++17: inline)
    const int id_;                       // each Order's own id
};

Order a, b, c;    // a.id()=1, b.id()=2, c.id()=3
```
```
class Order:  nextId_ = 4     ← shared, only one exists
objects:      a{id_=1}  b{id_=2}  c{id_=3}
```
**LLD use: auto-generated IDs** for tickets, orders, bookings, users. You'll write this in
almost every machine coding problem.

*(`inline static` lets you initialize it inside the class. Before C++17 you had to define it
separately outside the class: `int Order::nextId_ = 1;`.)*

### 7. `static` member functions: no object needed
```cpp
class Order {
public:
    static int totalCreated() { return nextId_ - 1; }
};

std::cout << Order::totalCreated();   // called on the CLASS with ::, no object needed
```
- They have **no `this`**, because they aren't called on an object.
- So they can only use **static** members. Touching `id_` inside is a compile error. Whose
  `id_` would it be?
- **LLD use:** ID generators, counters, factory functions (`Vehicle::create(...)`, Week 2), and
  `Singleton::getInstance()` (Week 2).

### 8. `static` local variable: survives between calls
```cpp
int nextTicketNumber() {
    static int n = 0;     // initialized ONCE, the first time; keeps its value afterwards
    return ++n;
}
// 1, 2, 3, ...
```
It's not on the stack page: it lives for the whole program. You'll see it again in the
thread-safe **Singleton** (Week 2).

---

## Key terms
| Term | Meaning |
|---|---|
| `const` variable | Can't be changed after initialization |
| `const T&` parameter | No copy, and the function can't modify it. The default for objects. |
| `const` member function | Promises not to modify the object. Callable on `const` objects / `const&`. |
| Const-correctness | Marking everything that doesn't change as `const` |
| `const` data member | Fixed for the object's life, set in the initializer list |
| `static` data member | One shared copy per class |
| `static` member function | Called as `Class::f()`, has no `this`, uses only static members |
| `static` local | Initialized once, lives for the whole program |

Next: `examples.cpp` (predict Sections 1 and 3), then `tasks.md`.
