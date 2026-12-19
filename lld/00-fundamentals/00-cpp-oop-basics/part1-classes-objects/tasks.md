# Day 0 · Part 1 — Quiz + Tasks

## A. Predictions (from `examples.cpp`)
Before running, write your predicted output for **Sections 3, 4 and 5** here. Then run and
compare. For any section you got wrong, explain *why* in one line.

```
Section 3 prediction:
Section 4 prediction:
Section 5 prediction:
Mismatches + why:
```

## B. Quiz: answer in your own words (no copy-paste from the lesson)
1. Class vs object: explain with an example that is **not** a car or a house.
2. What is an invariant? Give one for a `ParkingSpot`.
3. Why is `private` useful if it only produces compile errors?
4. `struct` vs `class`: what's the actual language difference, and when do you use which?
5. What is `this`, and why can one method body work for many different objects?
6. In Section 5, why did `bc` end with that value? What one-character fix makes it correct?
7. Why is `account.withdraw(100)` better design than
   `account.setBalance(account.getBalance() - 100)`?

## C. Coding tasks
Write everything in **one file you create yourself**: `solution.cpp` in this folder,
with a `main()` that demonstrates each task.
Rules: no public data members in classes; no constructors yet (that's Part 2), so use
default member initializers like `int x_ = 0;`.

**Task 1: Rectangle**
- Private width and height (start at 1).
- `resize(w, h)`: rejects zero/negative values, keeping the old size.
- `area()`, `perimeter()`.
- `scale(factor)`: multiplies both sides; rejects factor <= 0.

**Task 2: Counter with chaining**
- `increment()`, `decrement()`, `reset()`, `value()`.
- Invariant: value never goes below 0.
- Must support: `c.increment().increment().decrement().increment();` → value 2.

**Task 3: BankAccount**
- `deposit(amount)`, `withdraw(amount)`, `balance()`, `transactionCount()`.
- `withdraw` returns `bool`: false if amount invalid or insufficient balance.
- Only **successful** operations count as transactions.
- Show in `main()` at least one failed deposit and one failed withdrawal.

**Task 4: Fix the bad design**
This compiles, but the design is broken:
```cpp
struct Student {
    std::string name;
    int marks;        // valid range: 0..100
};

int main() {
    Student s;
    s.marks = 150;    // nothing stops this
}
```
Redesign it so that invalid marks are **impossible** to store, then answer:
which line(s) in your version enforce the invariant, and what happens now if someone tries
`s.marks_ = 150;`?

## When you're done
Tell me **"review part 1"**. Paste your Section A and B answers in chat (or fill them in
here). I'll review `solution.cpp`: I'll point at problems and ask questions, never give
fixes. You retry until it's right.
