# Day 0 · Part 2 — Constructors, Destructors & Object Lifetime

> Same rule as Part 1: at every 🧠 **Pause**, stop and answer before reading on.

---

## 1. The problem Part 1 left you with

Your `Student` from Task 4:
```cpp
Student s;                 // name_ = "Not Set Yet", marks_ = 0
s.setName("Ram");          // ...hopefully someone remembers to call this
```
Between those two lines, `s` exists **without a real name**. If someone forgets `setName`,
you have a nameless student forever. The placeholder hides the problem.

What we want: **it should be impossible to create a `Student` without a valid name.**
An object should be **valid from the moment it is born**. That's what constructors give you.

---

## 2. Constructor: code that runs automatically when an object is created

```cpp
class Student {
public:
    Student(std::string name, int marks) {      // ← constructor
        name_ = name;
        marks_ = marks;
        std::cout << "Student " << name_ << " created\n";
    }
private:
    std::string name_;
    int marks_;
};

Student s("Ram", 85);     // constructor runs RIGHT HERE, automatically
```

Rules of a constructor:
| Rule | Detail |
|---|---|
| Name | **Exactly the class name** |
| Return type | **None**, not even `void` |
| When it runs | Automatically, once, when the object is created. You never call it yourself. |
| Purpose | Put the object into a **valid** starting state |

🧠 **Pause:** In `TreeNode* n = new TreeNode(5);`, which part triggers the constructor, and
what is `x` inside it?

---

## 3. Default constructor, and the trap when you write your own

A **default constructor** takes **no arguments**: `Student s;` uses it.

- If you write **no constructor at all**, the compiler quietly generates a default one for you.
  That's why `Student s;` worked in Part 1.
- **The moment you write any constructor yourself, the compiler stops generating it.**

```cpp
class Student {
public:
    Student(std::string name, int marks) { ... }
};

Student a("Ram", 85);   // ✅
Student b;              // ❌ COMPILE ERROR: no default constructor
```

For `Student` that error is **exactly what we want**: nobody can create a nameless student
any more. The compiler now enforces your design.

If you *do* want a no-argument version as well, write it yourself, or ask the compiler to
generate it:
```cpp
Student() = default;
```

---

## 4. Overloading: several constructors

A class can have several constructors with **different parameter lists**. The compiler picks
the one that matches the arguments.

```cpp
class Point {
public:
    Point() { x_ = 0; y_ = 0; }                 // Point p;
    Point(int x, int y) { x_ = x; y_ = y; }     // Point p(3, 4);
private:
    int x_, y_;
};
```
The same is true for ordinary methods. Same name with different parameters is called
**overloading**.

---

## 5. Member initializer list: the proper way to initialize

This is the `: val(x), left(nullptr), right(nullptr)` from `TreeNode`:

```cpp
TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
//               └────────── initializer list ──────────┘  └ empty body
```

Compare two ways of writing the same constructor:
```cpp
// (A) assignment inside the body
Student(std::string name, int marks) {
    name_ = name;          // name_ was ALREADY created empty, now overwritten
    marks_ = marks;
}

// (B) initializer list ✅
Student(std::string name, int marks) : name_(name), marks_(marks) {}
//                                     name_ is created WITH the value directly
```

**Why (B) is preferred:**
1. **Initialization vs assignment.** All members are created *before* the body `{ }` runs.
   With (A), each member is first created with a default value, then overwritten. (B)
   creates it with the right value in one step.
2. **Some members can ONLY use (B).** A `const` member, or a reference member (`Show& show_`),
   can't be assigned after it's created. They must be initialized in the list.
3. **It's what interviewers expect** in modern C++.

### ⚠️ Order trap
Members are initialized in the order they are **declared in the class**, *not* the order
you write them in the list.
```cpp
class Box {
    int width_;          // declared 1st → initialized 1st
    int area_;           // declared 2nd
public:
    Box(int w) : area_(w * w), width_(w) {}   // list order is misleading; -Wall warns (-Wreorder)
};
```
That's harmless here, but if `area_(width_ * width_)` relied on `width_`, and `width_` were
declared *after* `area_`, it would read garbage. **Rule:** write the list in declaration order.

---

## 6. What if the constructor receives invalid data?

`setMarks` could `return false`. **A constructor has no return type**, so it can't return
`false`. How does it refuse?

It **throws an exception**: it stops creation and signals the error to the caller.
```cpp
#include <stdexcept>

Student(std::string name, int marks) : name_(name), marks_(marks) {
    if (name.empty())
        throw std::invalid_argument("name must not be empty");
    if (marks < 0 || marks > 100)
        throw std::invalid_argument("marks must be 0..100");
}
```
If it throws, **the object is never created**. There is no half-built, invalid `Student`.
The invariant holds from birth.

The caller handles it with `try` / `catch`:
```cpp
try {
    Student s("", 50);                  // throws
    std::cout << "never printed\n";
} catch (const std::invalid_argument& e) {
    std::cout << "Could not create: " << e.what() << "\n";   // e.what() = the message
}
```
- `try { ... }`: "attempt this code".
- `throw`: "something is wrong. Stop and jump to the matching `catch`."
- `catch (...)`: "if that kind of error was thrown, handle it here."

> If nobody catches an exception, the program terminates. Always catch where you can
> handle the error.

You'll learn exceptions in more depth on Day 2. This is enough for constructors.

🧠 **Pause:** Why can't a constructor just print "invalid marks" and carry on, the way your
`setMarks` did?

---

## 7. `explicit`: block surprise conversions

A constructor with **one parameter** also acts as a hidden **conversion** from that type:
```cpp
class Wallet {
public:
    Wallet(int balance) : balance_(balance) {}
private:
    int balance_;
};

void pay(Wallet w) { ... }

pay(500);    // ✅ compiles! C++ silently does pay(Wallet(500))
```
Did the caller *mean* to create a whole new wallet from the number 500? Almost certainly
not. This kind of silent conversion causes real bugs.

Mark single-argument constructors `explicit` to forbid it:
```cpp
explicit Wallet(int balance) : balance_(balance) {}

pay(500);            // ❌ compile error, good
pay(Wallet(500));    // ✅ the caller must say it explicitly
```
**Rule:** make every one-parameter constructor `explicit` unless you *want* the conversion.
Interviewers look for this.

---

## 8. Destructor: code that runs automatically when an object dies

```cpp
class Student {
public:
    ~Student() {                    // ← destructor: ~ + class name
        std::cout << "Student " << name_ << " destroyed\n";
    }
};
```
| Rule | Detail |
|---|---|
| Name | `~` followed by the class name |
| Parameters / return | **None** |
| How many | **Exactly one** per class |
| When it runs | Automatically, when the object's lifetime ends |
| Purpose | **Clean up**: free memory, close files, release locks |

For a class that only holds `int`s and `std::string`s, you don't need to write one.
`std::string` cleans up after itself. You write a destructor when your object **holds a
resource** that must be released.

---

## 9. Object lifetime: when exactly does an object die?

### Stack objects (normal variables): die at the end of their scope `}`
```cpp
int main() {
    Student a("A", 50);              // A constructed
    {
        Student b("B", 60);          // B constructed
    }                                // B destroyed here, at the end of its { }
    std::cout << "middle\n";
}                                    // A destroyed here
```
Output:
```
Student A created
Student B created
Student B destroyed
middle
Student A destroyed
```
- **Scope** = the `{ }` block a variable is declared in.
- Several objects in the same scope are destroyed in **reverse** order of creation (last
  in, first out, like a stack). That's where the name comes from.

### Heap objects (`new`): live until you `delete` them
```cpp
Student* p = new Student("C", 70);   // constructed; lives on the HEAP
// ... the end of the scope does NOT destroy it. Only `p` (the pointer) disappears.
delete p;                            // destructor runs NOW, memory is freed
```
| | Stack (`Student s(...)`) | Heap (`new Student(...)`) |
|---|---|---|
| Created by | Declaring a variable | `new` |
| Destroyed | Automatically at the end of scope | **Only** when you call `delete` |
| Forget to clean up? | Impossible | **Memory leak**: the destructor never runs |
| `delete` twice? | n/a | **Crash / undefined behaviour** |

This is exactly why LeetCode linked-list solutions leak memory: they `new` nodes and never
`delete` them. Fine for LeetCode, not fine in an LLD round.

🧠 **Pause:** A function does `Student* p = new Student("D", 80);` and returns without
`delete`. Does `D`'s destructor ever run? What has been lost?

---

## 10. RAII: let the destructor do the cleanup

**RAII** stands for *Resource Acquisition Is Initialization*. The name is awkward but
the idea is simple:

> **Acquire** a resource in the **constructor**. **Release** it in the **destructor**.
> Then cleanup happens automatically when the object goes out of scope, even if you
> `return` early or an exception is thrown.

```cpp
class FileHandle {
public:
    explicit FileHandle(std::string path) : path_(path) {
        std::cout << "open " << path_ << "\n";      // acquire
    }
    ~FileHandle() {
        std::cout << "close " << path_ << "\n";     // release, guaranteed
    }
private:
    std::string path_;
};

void process() {
    FileHandle f("data.txt");     // opened
    if (somethingWrong) return;   // early return → f's destructor STILL runs → closed
    // ...
}                                 // normal exit → closed
```
You can't forget to close it. Every C++ resource manager works this way:
`std::string`, `std::vector`, `std::lock_guard` (Week 2), and smart pointers (Part 5).

**Why LLD cares:** "hold a seat for 10 minutes then release it", "lock the parking spot
while booking", "close the connection". These are all RAII-shaped problems.

---

## Key terms

| Term | One-line meaning |
|---|---|
| Constructor | Runs automatically at creation and makes the object valid from birth |
| Default constructor | Takes no arguments. Generated only if you write no constructor. |
| Overloading | Same name, different parameter lists |
| Initializer list | `: member(value)`. Initializes members directly, before the body runs. |
| `explicit` | Stops a one-parameter constructor from converting silently |
| Exception / `throw` | How a constructor refuses invalid input: the object is never created |
| `try` / `catch` | Where the caller handles a thrown exception |
| Destructor | `~Name()`. Runs automatically at end of life and cleans up. |
| Scope | The `{ }` block. Stack objects die at its closing brace. |
| Stack vs heap | Automatic lifetime vs manual (`new` / `delete`) lifetime |
| Memory leak | A heap object that is never `delete`d |
| RAII | Acquire in the constructor, release in the destructor, so cleanup is automatic |

---

## Next
1. `examples.cpp`: predict **every** section's output before running. Lifetime is all about
   *order*, so predictions matter even more here.
2. `tasks.md`.
