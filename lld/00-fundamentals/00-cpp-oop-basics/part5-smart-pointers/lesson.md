# Day 0 · Part 5: Smart Pointers & Ownership

> Goal: never write `delete` again, and always be able to answer **"who owns this object?"**
> That question comes up in every LLD round (a parking lot owns its spots, a library owns its books, etc.).

---

## 1. The problem with raw `new` / `delete`

```cpp
void process() {
    Ticket* t = new Ticket("AB123");
    validate(*t);          // if this throws...
    delete t;              // ...this line never runs → LEAK
}
```
Raw pointers cause three classic bugs:
| Bug | Cause |
|---|---|
| **Leak** | forgot `delete`, or an exception skipped it |
| **Double delete** | two pointers to the same object, both `delete` it → crash |
| **Dangling** | object deleted, a pointer still used afterwards |

Fix: **RAII** (Part 2). Wrap the pointer in an object whose **destructor** does the `delete`.
That wrapper is a **smart pointer**. Header: `#include <memory>`.

---

## 2. `std::unique_ptr`: exactly one owner

```cpp
auto t = std::make_unique<Ticket>("AB123");   // creates on the heap, t owns it
t->getId();                                   // use it like a pointer
// end of scope → t's destructor deletes the Ticket automatically
```
- **One owner only.** Copying is a compile error, because two owners would mean double delete.
- **Ownership can move** with `std::move`. After moving, the source is empty (`nullptr`).
```cpp
auto a = std::make_unique<Ticket>("AB123");
// auto b = a;              // ❌ compile error: can't copy
auto b = std::move(a);      // ✅ b owns it now, a == nullptr
```
- Zero overhead: same size and speed as a raw pointer.

> **Default choice.** In LLD, reach for `unique_ptr` first.

---

## 3. Passing ownership vs just using

The parameter type tells the reader what the function does with ownership:

| Signature | Meaning |
|---|---|
| `void show(const Ticket& t)` | just **reads** it. No ownership involved. Most common. |
| `void edit(Ticket& t)` | **modifies** it. Still no ownership. |
| `void store(std::unique_ptr<Ticket> t)` | **takes ownership** ("sink"). Caller must `std::move`. |
| `std::unique_ptr<Ticket> make()` | **gives ownership** to the caller (factory). |
| `Ticket* find(int id)` | **non-owning** pointer: "here it is, but I still own it". May be `nullptr`. |

Calling `show` with a smart pointer: `show(*t);` (dereference it, don't hand over the smart pointer).

---

## 4. `std::shared_ptr`: shared ownership

```cpp
auto doc = std::make_shared<Document>("plan");
auto copy = doc;             // ✅ copying allowed, both own it
doc.use_count();             // 2
```
- Keeps a **reference count**. Each copy adds 1, each destroyed copy subtracts 1.
- The object is deleted when the **last** owner goes away.
- Costs more than `unique_ptr` (a counter on the heap, atomic updates).

> Use it only when there's **genuinely no single owner**. "I'm not sure who owns it" is a design smell, not a reason to use `shared_ptr`.

---

## 5. `std::weak_ptr`: observe without owning

The `shared_ptr` trap is a **cycle**:
```cpp
struct Person { std::shared_ptr<Person> friend_; };
// A owns B, B owns A → counts never reach 0 → BOTH leak
```
Fix: make one side a `std::weak_ptr`. It **doesn't increase the count**.
To use it, call `.lock()`, which returns a `shared_ptr` (empty if the object is already gone).

Typical LLD use: Observer pattern, where the subject holds `weak_ptr`s to observers so it doesn't keep them alive.

---

## 6. Decision rule (memorize this)

```
Does this object have ONE clear owner?
├── yes → unique_ptr in the owner. Others get const& / & / raw pointer (non-owning).
└── no, truly shared lifetime → shared_ptr
         └── back-references / observers → weak_ptr
```
And: **never `new`/`delete` by hand.** Use `make_unique` / `make_shared`.

Preview of Part 4: `std::vector<std::unique_ptr<Shape>>` is how you store objects of different
derived classes in one container. You'll use it in almost every machine-coding problem.

---

## Key terms
- **Ownership**: responsibility for deleting an object.
- **Smart pointer**: an RAII object that deletes what it owns.
- **`unique_ptr`**: single owner, move-only.
- **`shared_ptr`**: shared owners, reference counted.
- **`weak_ptr`**: non-owning observer of a `shared_ptr` object; breaks cycles.
- **`std::move`**: "I'm giving this away" (enables the transfer; doesn't move anything by itself).
- **Sink / factory**: a function that takes / gives ownership.
