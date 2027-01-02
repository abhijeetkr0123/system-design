# Day 1 Exercise — Notification System (45 min, timed)

Write `solution.cpp` in this folder. It must compile with:
`g++ -std=c++17 -Wall -Wextra -o solution solution.cpp`

## Requirements
1. A `User` has id, name, email, phone, and a set of preferred channels.
2. Channels: **Email**, **SMS**, **Push**. Each sends a message differently (just print).
3. `NotificationService::notify(userId, message)` sends the message through **all of the
   user's preferred channels**.
4. A message can be **formatted** before sending: plain, or uppercase "URGENT" style.
   The format is chosen per call.
5. If a user has no channels, or the user doesn't exist → handle gracefully (no crash).
6. A demo `main()` showing at least 3 users and both formats.

## Constraints (this is what's being tested)
- Adding a **WhatsApp** channel must require **only a new class** + registering it —
  no edits inside `NotificationService`.
- No public data fields on `User`.
- No `if/else` or `switch` on channel type anywhere.
- Every base class has a virtual destructor; every override uses `override`.
- No raw `new` / `delete`.

## Self-check before you send it to me
- [ ] Where would WhatsApp go? Point to the exact lines.
- [ ] Which pillar does each class demonstrate?
- [ ] Is anything owned by two places? Why `unique_ptr` vs `shared_ptr`?

When done, tell me "review day 1" and I'll review it like a machine coding interviewer.
