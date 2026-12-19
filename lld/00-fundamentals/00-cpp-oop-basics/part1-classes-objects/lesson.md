# Day 0 · Part 1 — Classes and Objects (from zero)

> Go in order. When you see 🧠 **Pause**, stop and answer in your head before reading on.

---

## 1. You have already used this without knowing it

Every LeetCode tree problem has this at the top:

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};
```

That's a **class**. `TreeNode` bundles **data** (`val`, `left`, `right`) under one name.
In DSA you used it only as a data container. In LLD, a class is much more than that.

---

## 2. Class vs object

| Term | Meaning | Analogy |
|---|---|---|
| **Class** | A *blueprint*: describes what data something has and what it can do | Architect's house plan |
| **Object** (instance) | A *real thing* built from that blueprint, with its own data | An actual house built from the plan |

```cpp
class Car {             // blueprint (no car exists yet)
    // ...
};

Car a;                  // object #1
Car b;                  // object #2: separate memory, separate data
```

One class → many objects. Changing `a`'s data does **not** change `b`'s.

🧠 **Pause:** In LeetCode, if you create 5 `TreeNode`s, how many classes and how many objects exist?

---

## 3. What goes inside a class: members

A class has two kinds of **members**:

| Kind | Also called | Represents | Example |
|---|---|---|---|
| **Data member** | field, attribute, state | What the object *knows* | `speed_`, `fuel_` |
| **Member function** | method, behavior | What the object *can do* | `accelerate()`, `refuel()` |

```cpp
class Car {
public:
    void accelerate(int by) { speed_ += by; }   // member function
    int speed() { return speed_; }              // member function

private:
    int speed_ = 0;                             // data member, starts at 0
};
```

- `int speed_ = 0;` is a **default member initializer**: every new `Car` starts with speed 0.
- The trailing `_` is a naming convention for data members (common in Google-style C++).
  It makes `speed_` (member) easy to tell apart from `speed` (a local variable or parameter).
- **Don't forget the `;` after the closing `}` of a class.** It's a classic compile error.

Using an object: use `.` to reach its members:

```cpp
Car c;
c.accelerate(30);
std::cout << c.speed();   // 30
```

If you have a **pointer** to an object, use `->` (same as `node->left` in DSA):

```cpp
Car* p = &c;
p->accelerate(10);        // same as (*p).accelerate(10)
```

---

## 4. Access specifiers: who is allowed to touch what

| Specifier | Who can access |
|---|---|
| `public` | Anyone |
| `private` | Only the class's own member functions |
| `protected` | The class + classes that inherit from it (Part 4) |

```cpp
Car c;
c.accelerate(30);   // ✅ public
c.speed_ = -500;    // ❌ COMPILE ERROR: speed_ is private
```

### Why would we *block* access? This is the core of OOP.

Imagine `speed_` were public. Anyone, anywhere in a 10,000-line codebase, could write
`c.speed_ = -500;` and your car is now in an **impossible state**.

If it's `private`, the **only** way to change speed is through methods the class controls,
so the class can **validate**:

```cpp
void accelerate(int by) {
    if (by <= 0) return;   // reject nonsense
    speed_ += by;
}
```

A rule that must *always* be true about an object (like "speed is never negative") is
called an **invariant**. `private` + validating methods = the class guarantees its invariants.
This idea is called **encapsulation**, and you will see it in every LLD round.

> 💡 A compile error from accessing `private` data is not a nuisance. It's the compiler
> protecting your design.

🧠 **Pause:** For a `BankAccount`, what invariant would you protect? Which methods would
change the balance?

---

## 5. `class` vs `struct`: the only real difference

In C++, they are **almost identical**. The only difference is the **default** access:

| | Default access (if you write nothing) |
|---|---|
| `struct` | `public` |
| `class` | `private` |

```cpp
struct A { int x; };   // x is public
class  B { int x; };   // x is private
```

(Inheritance defaults differ the same way; Part 4 covers that.)

**Convention used by most interviewers:**
- `struct` → plain bundle of data, no rules to protect (like `TreeNode`, a `Point {x, y}`).
- `class` → an object with behavior and invariants (`BankAccount`, `ParkingLot`).

---

## 6. Defining methods outside the class

For long methods you can **declare** inside and **define** outside using `ClassName::`:

```cpp
class Car {
public:
    void accelerate(int by);   // declaration only
private:
    int speed_ = 0;
};

void Car::accelerate(int by) {   // definition; `Car::` says "this belongs to Car"
    if (by > 0) speed_ += by;
}
```

`::` is the **scope resolution operator**. In machine coding rounds, a single file with
methods written inside the class is perfectly fine and faster.

---

## 7. The `this` pointer

Inside a member function, `this` is a **pointer to the object the method was called on**.

```cpp
Car a, b;
a.accelerate(10);   // inside accelerate, this == &a
b.accelerate(20);   // inside accelerate, this == &b
```

That's how one function body knows *whose* `speed_` to change: `speed_` really means
`this->speed_`.

### Three practical uses

**(a) Name clash between parameter and member** (if you don't use the `_` convention):
```cpp
class Car {
    int speed;
public:
    void setSpeed(int speed) { this->speed = speed; }   // this->speed = member
};
```

**(b) Method chaining**: return the object itself so calls can be chained:
```cpp
class Car {
public:
    Car& accelerate(int by) { speed_ += by; return *this; }   // *this = the object
private:
    int speed_ = 0;
};

c.accelerate(10).accelerate(20).accelerate(5);   // speed_ = 35
```
`Car&` means "return a **reference** to this same car", not a copy. (If you returned
`Car` instead of `Car&`, each call would act on a *copy*. Try it in the examples.)

**(c) Passing yourself to another object**: e.g. `parkingSpot.assign(this)`. You'll see
this in LLD problems later.

🧠 **Pause:** In `c.accelerate(10).accelerate(20)`, which object does the second call run on?

---

## 8. Getters, setters, and the LLD mindset

Beginners write this for every field:
```cpp
int getSpeed();  void setSpeed(int s);
```
A public setter with no validation is just a public field with extra steps. The
invariant is gone again.

**LLD mindset:** don't ask *"what data does it have?"*. Ask *"what can it **do**?"*

| ❌ Data-centric | ✅ Behavior-centric |
|---|---|
| `account.setBalance(account.getBalance() - 100)` | `account.withdraw(100)` |
| `spot.setOccupied(true)` | `spot.park(vehicle)` |

Getters for reading are fine. Setters should be rare and must validate.

---

## Key terms (you must be able to say these in your own words)

| Term | One-line meaning |
|---|---|
| Class | Blueprint describing data + behavior |
| Object / instance | A concrete thing created from a class |
| Data member | A variable stored inside each object |
| Member function / method | A function that belongs to the class and acts on an object |
| Access specifier | `public` / `private` / `protected`: who may access a member |
| Invariant | A rule about an object's state that must always hold |
| Encapsulation | Hiding data behind methods so the class protects its invariants |
| `this` | Pointer to the object the current method was called on |
| `::` | Scope resolution: "this name belongs to that class" |

---

## Next
1. Open `examples.cpp`. **Predict the output of each section before running it.**
2. Then do `tasks.md`.
