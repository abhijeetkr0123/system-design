# Part 5 · Tasks

Write everything in `solution.cpp` in this folder.

## A. examples.cpp
- **Predict** Sections 1, 2 and 4 (write your prediction as a comment at the bottom), then run and compare.
  Watch exactly *when* each `- name` line prints.
- Uncomment the marked line in Section 2, compile, and note in one line *why* it fails.

## B. Quick questions (one line each)
1. After `auto c = std::move(b);`, what does `b` hold, and who deletes the object?
2. A function only needs to print a `Res` held in a `unique_ptr`. What parameter type should it take, and why not `std::unique_ptr<Res>`?
3. When would you choose `shared_ptr` over `unique_ptr`? Give one LLD example of each.

## C. Task 1: Library owns its books
- `Book`: `const` id (auto-generated, like your `Ticket`), `const` title, a `bool issued_` with
  `issue()` / `giveBack()`. Print `+ title` / `- title` in constructor and destructor.
- `Library` **owns** its books: `std::vector<std::unique_ptr<Book>>`.
  - `int addBook(const std::string& title)`: creates the book, returns its id.
  - `Book* findBook(int id)`: **non-owning** pointer, `nullptr` if not found.
  - `std::unique_ptr<Book> removeBook(int id)`: hands ownership back to the caller
    (empty `unique_ptr` if not found).
- `main()`: add 3 books, find one and issue it, find a missing id (handle `nullptr`), remove one and
  keep it in a variable, and let the program end.
- **Predict, then verify:** in what order do the `- title` lines print, and why?
- **Design question (comment):** why does `findBook` return a raw pointer instead of a `unique_ptr`
  or a `shared_ptr`?

## D. Task 2: shared ownership
- A `Document` (prints `+` / `-`) that two `Editor` objects both hold via `std::shared_ptr<Document>`.
- In `main()`: create the document, give it to two editors created in **different scopes**, and print
  `use_count()` after each editor is created and destroyed. Show that the document dies only when
  the **last** owner is gone.
- One-line answer: if `Document` also kept a list of its editors, what type should that list hold, and why?
