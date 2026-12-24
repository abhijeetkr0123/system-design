# Day 0 · Part 2 — Quiz + Tasks

## A. Predictions (from `examples.cpp`)
Write the **complete output of Sections 2, 3, 4, 5 and 7, line by line and in order**,
before running. Order is the whole point of this part.
Bonus: Section 8 has a trap. What prints **after** `SECTION 8: leaving main`?

```
Section 2:

+ A
+ B
inner scope ending
-B
outer scope ending
- A


Section 3:

+X
+Y
+Z
-Z
-Y
-X


Section 4:

+HEAP
+STACK
-STACK
after the scope
-HEAP
after delete


Section 5:

Student Ram created
Student Ram destroyed
caught : marks must be 0...100


Section 7:

open "data.txt"
processing done
close "data.txt"

open "data.txt"
error! returning early
close "data.txt"

Section 8 (bonus):

+LAST
-LAST 

Mismatches + why:
```

Then uncomment `payStrict(700);` in Section 6, compile, and note the key line of the error.

## B. Quiz: your own words
1. What problem do constructors solve that default member initializers + setters can't?
2. You add `Student(std::string name, int marks)` to a class. Why does `Student s;` stop
   compiling? Is that good or bad for `Student`?
3. Initializer list vs assigning in the body: give two reasons to prefer the list.
4. A constructor gets invalid data. Why can't it `return false`, and what does it do instead?
   What happens to the object?
5. What does `explicit` prevent? Give an example of the bug it stops.
6. When does a stack object's destructor run? A heap object's?
7. What is a memory leak? Give the smallest code example you can.
8. Explain RAII in one sentence, and say why the early `return` in Section 7 didn't leak.

## C. Coding tasks
Create your own `solution.cpp` in this folder. Rules:
- Use **initializer lists** in every constructor.
- Mark every single-parameter constructor **`explicit`**.
- No `"Not Set Yet"`-style placeholders. Objects must be valid from birth.

**Task 1: Student v2**
- Constructor takes `name` and `marks`. Invalid name or marks → **throw** `std::invalid_argument`
  with a clear message.
- `Student s;` must **not** compile.
- Keep `setMarks` (returns `bool`) and the getters.
- In `main()`, use `try`/`catch` to show: one valid student, one with an empty name, one
  with marks 101. Each failure must be caught and its message printed, and the program
  must keep running after each one.

**Task 2: Temperature**
- `Temperature` holds a value in Celsius. Invariant: never below absolute zero (-273.15).
- One-parameter constructor (so: `explicit`), throws on invalid values.
- `double celsius() const`, `double fahrenheit() const` (F = C × 9/5 + 32).
- Write a free function `void printTemp(Temperature t)`. Show in a comment that
  `printTemp(36.6);` does not compile, and why.

**Task 3: Lifetime tracer, predict first**
- Write a class `Tracer` (your own version) that prints when it's constructed and destroyed.
- In `main()`, create: one at the top of `main`, two inside a nested `{ }` scope, one with
  `new` (and `delete` it at the right time), and one inside a helper function you call.
- **Before running**, write your predicted output as a comment at the bottom of the file.
  Then run and compare.

**Task 4 (bonus): RAII seat hold**, LLD-flavoured
- `Show` has `totalSeats` (set by constructor) and booked count, with `bool hold(int)` and
  `void release(int)`.
- `SeatHold` is an RAII class: its constructor takes a `Show&` and a count and holds the
  seats. Its destructor releases them **unless** `confirm()` was called.
- Demonstrate: a hold that's confirmed (seats stay booked), and one that goes out of scope
  unconfirmed (seats come back).
- Hint: a reference member (`Show& show_`) can **only** be set one way. Which?

## When you're done
Say **"review part 2"** with your Section A predictions and quiz answers.
