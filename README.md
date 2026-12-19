# Refactoring Workshop: Snake Clone (Claudius Engine, SDL)

**Project:** A first year student's clone of Snake, running on the in-house Claudius engine (SDL-based)

**Goal:** Improve the code quality **without changing behaviour**.

## 1. Purpose

Your task is to take an existing C++ codebase and raise it to modern standards. This means improving clarity, correctness, structure, and safety while keeping the game working exactly as before.

You will:

* Analyse the code through the lens of Modern C++ and clean code practices.
* Identify code smells, poor APIs, unsafe patterns, unnecessary complexity, and outdated idioms.
* Refactor step by step, improving structure and expressiveness.
* Back up your decisions with authoritative sources (Core Guidelines, Stroustrup, cppreference, course literature, conference talks, etc).

Relevant concepts include interface design, RAII, Rule of Zero/Six, the Law of Demeter, range-for, algorithms, const correctness, noexcept, and more.

You will work **in pairs**, using **git** throughout the day.

## 2. High-Level Workflow

### Step 0: Setup

* Adjust project settings according to course guidelines (C++ version, warnings, etc).
* Create a local git repo.
* Commit the starting code as-is.

Do **not** enable “treat warnings as errors” yet. Turn it on once most of the code is your own.

### Step 1: Read the Code (Don’t Touch It Yet)

Start at `main()` and follow the program flow.
Use IDE navigation like Ctrl+click.

Your job: **add TODOs everywhere**.

Mark anything suspicious:

* code smells
* suspicious APIs
* bad type choices
* unclear ownership
* duplicated logic
* inconsistent naming
* two-step or manual init sequences
* long or overly complex functions/classes
* unsafe patterns or error-prone logic

Make sure you’ve at least glanced at every file.

### Step 2: Discuss Findings

We meet briefly and compare notes.
This aligns your mental model with the group and helps you approach the refactor from multiple angles.

### Step 3: Begin Refactoring — Start Small

Start with low-risk improvements:

* remove unused code
* split long functions
* rename things for clarity
* simplify trivial control flow

This is not busywork. Touching the code slowly “loads” the architecture into your head and makes the harder problems easier later.

At this point:
**do not optimise anything.**
If something is inefficient, mark it with TODO and move on.


### Step 4: Move to Deeper Structural Improvements

Once you’re comfortable, start tackling the bigger issues:

* resource management (RAII)
* consistent and expressive types
* clean interface design
* correct const/noexcept usage
* replace raw loops with algorithms
* remove two-step initialization
* reduce global state
* clarify ownership and lifetimes

Continue committing in clean, focused increments. Every commit message should state what it fixes.

## Learning Outcomes

These are the intended learning outcomes from the course syllabus. Highlighted items are the most relevant for this workshop.

### Knowledge and Comprehension

* **identify and explain idiomatic resource and object lifecycle management in C++**, such as RAII and the Rule of Five
* discuss the design rationales behind STL containers, iterators, and algorithms
* discuss principles of Strong Typing and how it improves correctness and expressivity
* explain advantages and disadvantages of various error handling mechanisms

### Skills and Abilities

* **use stack-based resource management and implement the Rule of Five**
* use unit testing to ensure functionality and robustness
* **use functions, named algorithms, custom types, and STL types to increase expressivity and correctness**
* apply exceptions, assertions, `optional`, and `expected` for error handling

### Evaluation and Analysis

* **evaluate code quality (semantic accuracy, safety, correctness, testability, error handling, performance) with reference to literature, static analysis, documentation, or the Core Guidelines**


## Tips to Stay Sane

### 0) A Note on “Bad Code”

When you find questionable code, stay respectful. Code often looks strange or naive because:

* the author prioritzed shipping on time
* refactors may have been interrupted
* deadlines may have crushed quality
* different skill levels, different time constraints

This code was written, and kindly donated, by an earlier version of one of our own students. It was created during the first year of their studies. For context: the student graduated in 2022, wrote a bachelor thesis on virtual pets, and submitted three games to that year’s Gotland Game Conference, earning two jury spotlight awards. Since then, they have worked at several studios in Europe and China and completed a Master of Science in Game Design & Technology.

It’s easy to form opinions about code, but remember: we all start somewhere. This project is early work from one of our own students, and today is your chance to practice the same growth. Bring the same curiosity, discipline, and teamwork that this student demonstrated, and you’ll get far. In school and in life.

---

### 1) Make commits clean and intentional

Before you start a task, decide what the commit message will be.
Stick to that one task.
Add TODOs instead of fixing unrelated issues.

---

### 2) Avoid “hamburger refactors”

Don’t cram many unrelated changes into one commit.
Good: *Make a RAII wrapper for Texture2D*
Bad: *Rewrite all resource code to RAII*

---

### 3) The game must run before every commit

Every rollback point must compile and run.

---

### 4) When stuck: stop

If you spend more than ten minutes without being able to compile:
take a break, roll back to a working state, and try something else.

---

### 5) Ask for Help Early

If you encounter C++ madness:

* Ask an AI after a 5% sanity drop.
* Ask Ulf or someone in the room after 20%
* Roll back and switch tasks if no help is available immediately.

## Credits

* **Snake game:** written by a former student during their first year. Used with permission. Thanks for helping out!
* **Claudius:** the in-house engine the game runs on.
* **Workshop brief:** Ulf Benjaminsson.
