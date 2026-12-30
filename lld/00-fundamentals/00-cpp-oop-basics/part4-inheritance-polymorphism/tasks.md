# Part 4 · Tasks

## A. examples.cpp
- **Predict** Sections 1, 2 and 3 (as a comment at the bottom), then run and compare.
  Hint for Section 2: which methods are `virtual`?
- Also predict: what prints after `END OF MAIN`, and why?
- Uncomment the line in Section 4, compile, and note in one line why it fails.
- **Break it (2 experiments, then undo each):**
  1. Remove `virtual` from `~Vehicle()` and `override` from `~Car()` / `~Bike()`. Run Section 3.
     Which line disappears? Why is that dangerous?
  2. In `Bike`, rename `wheels` to `wheel` (keep `override`). Compile. What does `override` save you from?

## B. Quick questions (one line each)
1. What decides which `wheels()` runs through a `Vehicle&`: the reference type or the real object? What changes that?
2. Why can't you store a `Car` in `std::vector<Vehicle>`, and what do you use instead?
3. `Order` and `PaymentMethod`: inheritance or composition? Why?

## C. Task 1: payments (solution.cpp in this folder)
- Interface `PaymentMethod` with `pay(double amount)` returning `bool`, and `name()`.
- Three implementations: `CardPayment` (fails if amount > its limit, set in the constructor),
  `UpiPayment` (always succeeds), `WalletPayment` (has a balance, fails if insufficient, deducts on success).
- `Order` **has-a** payment method (owns it) and has `checkout(double amount)`, which prints
  success/failure with the method's `name()`.
- `main()`: three orders, one per payment type, including at least one failure.
- **Constraint:** no `if/else` or `switch` on payment type anywhere.
- **Comment:** to add `NetBanking`, which lines/files change?

## D. Task 2: Day 1 notification system (timed, 45 min)
Do the exercise in `../../01-oop-cpp/exercise.md` (solution in that folder). It combines everything:
encapsulation, interfaces, polymorphism, composition and `unique_ptr`.
(`01-oop-cpp/README.md` is optional extra reading; this lesson covers the same ideas.)
