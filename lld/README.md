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

> **Revised Dec 23** (lost days to an emergency + Part 1 ran long). Lessons from Part 3 on are
> leaner: fewer pauses, 2–3 tasks. Fundamentals + patterns finish **Dec 31**; real problems start **Jan 1**.

### Phase 1 — Fundamentals (Dec 15 → Dec 27)
| Date | Topic | Folder |
|---|---|---|
| Dec 15–22 | ✅ Part 1: classes & objects · Part 2 lesson: constructors, destructors, lifetime, RAII | `00-fundamentals/00-cpp-oop-basics` |
| Dec 23 | Part 2 tasks 1–3 | `00-cpp-oop-basics/part2-object-lifetime` |
| Dec 24 | Part 3: `const` & `static` (½ day) · Part 5: smart pointers & ownership (½ day) | `00-cpp-oop-basics` |
| Dec 25 | **Part 4 + Day 1 merged**: inheritance, `virtual`, interfaces, polymorphism, composition | `00-cpp-oop-basics`, `01-oop-cpp` |
| Dec 26 | Class relationships & UML, `enum class`, `optional` (½ day) · SOLID part 1: SRP, OCP, LSP (½ day) | `02-modern-cpp`, `03-relationships-uml`, `04-solid` |
| Dec 27 | SOLID part 2: ISP, DIP, DI · **Mini machine coding #1** (timed 60 min): Library Management, learning layering by doing it | `04-solid`, `problems/00-library` |

### Phase 2 — Design Patterns + Concurrency (Dec 28 → Dec 31)
| Date | Topic |
|---|---|
| Dec 28 | Strategy, Factory (simple + factory method), Builder |
| Dec 29 | Singleton (thread-safe), Observer, State |
| Dec 30 | Decorator, Command (others like Adapter, Facade, Chain of Responsibility, Template Method are learned inside problems) |
| Dec 31 | Concurrency basics: `thread`, `mutex`, `lock_guard`, `condition_variable` · **Mini machine coding #2** (timed 75 min): Vending Machine |

### Phase 3 — Machine Coding Problems (Jan 1 → Jan 25)
One problem per day, **timed 90 min**, then review + refactor + notes (~22 problems).
**HLD side slot starts Jan 1** (~1–1.5 h/day): fundamentals first, then classic designs. See `hld/README.md`.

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
- HLD: 1–2 mock designs.
- Start applying (line up referrals and update your resume from ~mid-Jan so interviews land in Feb).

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
