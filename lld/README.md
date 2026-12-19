# LLD & Machine Coding — 7-Week Plan (Dec 15 → Jan 31)

Goal: in a 90–120 min machine coding round, produce **working, modular, extensible C++**
that an interviewer can extend live without you rewriting anything.

---

## How you are evaluated (keep this in mind every single day)

| Criterion | What they look for |
|---|---|
| **Working code** | Runs end-to-end with a demo `main()`. Non-working code ≈ reject. |
| **Modularity** | Models, services, strategies, repositories in separate classes. No god class. |
| **Extensibility** | "Add a new payment type / pricing rule / vehicle type" → new class, not `if-else` edits. |
| **Correct abstractions** | Interfaces where behavior varies; patterns only where they fit. |
| **Edge cases** | Invalid input, not-found, full capacity, concurrent booking. |
| **Readability** | Names, small functions, const-correctness, no magic numbers. |
| **Communication** | Clarify requirements first, state assumptions, explain trade-offs. |

---

## The schedule

### Phase 1 — Fundamentals (Week 1: Dec 15–21)
| Date | Day | Topic | Folder |
|---|---|---|---|
| Dec 15–16 | 0 | **C++ OOP from zero**, 5 parts: classes & objects · object lifetime · const & static · inheritance & polymorphism · ownership & smart pointers | `00-fundamentals/00-cpp-oop-basics` |
| Dec 17 | 1 | OOP in C++ for LLD: encapsulation, abstraction, inheritance, polymorphism, interfaces, composition | `00-fundamentals/01-oop-cpp` |
| Dec 18 | 2+3 | Modern C++ toolkit (`enum class`, `optional`, containers, exceptions; ownership already done in Day 0) + class relationships & UML | `00-fundamentals/02-modern-cpp`, `03-relationships-uml` |
| Dec 19 | 4 | SOLID part 1: SRP, OCP, LSP (before/after code) | `00-fundamentals/04-solid` |
| Dec 20 | 5 | SOLID part 2: ISP, DIP, dependency injection; DRY/KISS/YAGNI | `00-fundamentals/04-solid` |
| Dec 21 | 6+7 | Layering (models / repositories / services / strategies / driver), learned by applying it in **mini machine coding #1** (timed 60 min): Library Management | `problems/00-library` |

### Phase 2 — Design Patterns + Concurrency (Week 2: Dec 22–28)
| Day | Topic |
|---|---|
| 8 | Strategy, Factory (simple + factory method), Abstract Factory |
| 9 | Singleton (thread-safe), Builder, Prototype |
| 10 | Observer, State |
| 11 | Decorator, Adapter, Facade, Proxy, Composite |
| 12 | Command, Chain of Responsibility, Template Method, Iterator |
| 13 | Concurrency in C++: `thread`, `mutex`, `lock_guard`, `condition_variable`, `atomic`, producer–consumer |
| 14 | **Mini machine coding #2** (timed 75 min): Vending Machine (State pattern) |

### Phase 3 — Machine Coding Problems (Weeks 3–6: Dec 29 → Jan 25)
One problem per day, **timed 90 min**, then review + refactor + notes.

| Tier | Problems |
|---|---|
| **Core (must do)** | Parking Lot · Elevator System · Snake & Ladder · Tic-Tac-Toe · Splitwise · BookMyShow · LRU Cache · Rate Limiter |
| **Very common** | Food Delivery (Swiggy/Zomato-like) · Cab Booking · Hotel Booking · Logger Framework · Notification Service · Pub-Sub / Message Queue |
| **Advanced** | Chess · Inventory / Order Management · Digital Wallet · In-memory Key-Value Store (with TTL, transactions) · Task Scheduler · Meeting Room Scheduler · Stack Overflow · Cache with eviction policies (LRU/LFU pluggable) |
| **Concurrency-heavy** | Thread-safe Bounded Blocking Queue · Concurrent Seat Booking · Job Scheduler with worker pool |

### Phase 4 — Interview Simulation (Week 7: Jan 26–31)
- 2 timed mocks per day on **unseen** problems, I play the interviewer (requirement changes mid-round).
- Re-solve your 5 weakest problems from scratch.
- Final revision of `cheatsheet.md`.

---

## Daily routine
1. **Learn** (2–3 h): read the lesson, run the examples, break them, fix them.
2. **Do** (3–4 h): exercise / problem, under a timer.
3. **Review** (1 h): I review your code like an interviewer → you refactor.
4. **Log** (15 min): add 3 bullet points to `cheatsheet.md` — mistakes + insights.

## Machine coding problem template (every problem folder)
```
problems/NN-name/
  requirements.md   # clarified requirements + assumptions (write FIRST, 5–10 min)
  design.md         # entities, relationships, patterns used, class diagram
  main.cpp          # your solution (single file is fine in interviews)
  review.md         # feedback, what to improve
```

## Round strategy (90 min)
| Time | Activity |
|---|---|
| 0–10 | Clarify requirements, list features (must-have vs good-to-have), assumptions |
| 10–20 | Entities, relationships, interfaces, where behavior varies → pattern |
| 20–75 | Code: models → repositories → services → strategies → driver. Keep it compiling. |
| 75–85 | Run demo, handle edge cases |
| 85–90 | Walk through extensibility: "to add X, I add class Y" |

Build / run any file:
```
g++ -std=c++17 -Wall -Wextra -o out main.cpp && ./out
```
