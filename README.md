# Snake Refactoring Workshop

*A two-session workshop in [Modern C++ Best Practices](https://www.uu.se/en/study/course?query=5SD818) at Uppsala University, Campus Gotland.*

The starting point is a first-year student's Snake game, running on an old in-house Claudius engine using SDL2. This workshop uses real legacy code to practise code review, resource ownership and careful, verifiable refactoring.

Your task is to take an existing codebase and raise it to modern C++ standards. Look for code smells, poor interfaces, unsafe patterns, and unnecessary complexity. Improve the code step by step while keeping the game working as before. You’ll work with an assigned partner and use Git throughout both sessions.

## Session 1 — Code review and resource ownership

### Set up and play the original

Fork this repository and clone your fork, or download the source ZIP from the **Code** menu and extract it. Open `Claudius.slnx` in Visual Studio 2026 with **Desktop development with C++** installed. Select **Debug | x64** and press **F5**. Ask for help early if the build or launch fails.

The project uses the Visual Studio 2026 v145 toolset and the **Latest** C++ language mode. It copies the bundled SDL2 runtime next to the executable in Build/x64/Debug. Use the arrow keys to steer and close the game with the window’s close button.

If you downloaded the ZIP, create a local Git repository and commit the starting code as-is. If you cloned the repository, the starting code is already committed. Do *not* enable "treat warnings as errors" yet - it will grind you to a halt at first. Turn it on once most code is your own. Play the game together. Try turning, eating an apple, hitting a wall, and closing the window. Keep those checks for later.

### Review the code in pairs for 30 minutes

Start at `main()` and follow the program flow. One of you navigates the code while the other asks questions and records findings. Feel free to swap roles occasionally. Keep a shared list of TODOs with a file or function name and a sentence about why the issue matters. Leave the source as-is during this pass.

Look for unclear resource ownership, two-step initialization, hard-to-use interfaces, types with unnecessary state, long functions, duplicated logic, and features the game may never use. Include at least one finding about resource ownership or lifetime.

### We collect the class findings at the whiteboard for 15 minutes

Each pair shares its main findings.

### First refactoring — give the window a RAII owner

Trace the window from creation through its uses to destruction. What happens if window creation succeeds and renderer creation fails?

- **Acquire in the constructor.** The owner takes the window settings and calls `SDL_CreateWindow` itself. If SDL returns null, throw with the message from `SDL_GetError()`. Handle the exception in `main()` so startup can report the error and exit cleanly.
- **Release in the destructor.** Use `SDL_DestroyWindow` and ensure each acquired window is destroyed exactly once. Keep the renderer failure check. The renderer must still be destroyed before the window on normal exit.
- **Decide on the special members.** Delete or implement copy construction, copy assignment, move construction, and move assignment according to the ownership you want the type to support.

Agree on the change together and swap roles while making it. Build, play, and close the game again. Both partners should be able to explain their copy and move decisions and what happens on normal exit, on window creation failure, and on renderer creation failure.

**Make sure you commit the window ownership patch before you make another change!**

[SDL2 window creation](https://wiki.libsdl.org/SDL2/SDL_CreateWindow) · [SDL2 window destruction](https://wiki.libsdl.org/SDL2/SDL_DestroyWindow) · [C++ Core Guidelines R.1](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rr-raii)

### If you finish early

Give the **SDL renderer** a RAII owner next. Apply the same constructor, destructor, and copy and move decisions. The renderer uses the window, so check that the window outlives the renderer.

Then pick a small change from your review. For example, check who submits textures for drawing before deciding what can go from `main()`. Look at whether a named algorithm would express the self-collision check more clearly. Or use **Find All References** to investigate a piece of suspected dead code. Build, play, and commit each change on its own, with a clear commit message and, ideally, a cited source that supports the refactoring decision.

## Session 2 — Further refactoring

Pick up where you left off. Finish the window owner if needed, give the renderer an owner, and then use your findings from Session 1 to improve the rest of the codebase. Choose a substantial issue and write down the problem, the change you want to make, and how you’ll check it.

- **Types and interfaces.** Look at what a body segment stores. What varies from one segment to another? What can be shared or worked out when needed? Look for setup steps callers have to remember and types that permit states the game has no use for.
- **Simplify implementations.** `Player::Update()` uses four direction branches and two arrays to move the snake. How much of that code does the game actually need?
- **Engine code.** Pick an input, drawing, or startup path and trace it. What does the player actually see or do that depends on it? Decide how much of the path Snake needs.

Keep working through your findings in focused commits. You can delete code or replace a whole implementation if you can express what the game needs more simply.

## Document and submit your refactorings

Keep a shared Google Doc while you work. Export it to PDF and submit **one PDF per pair in Studium by the announced deadline**.

Include both partners’ names, a clickable link to your **public GitHub repository**, and a brief entry for **each refactoring you completed**. For each entry, explain the problem, describe what you changed, and cite a reference that supports the decision. A specific C++ Core Guideline, a course reading, or the library documentation can support your reasoning.

Ideally your Git history already tells the full story. If so, simply paste the commit log into the PDF.

## Tips to stay sane

### 0) A Note on “Bad Code”

When you find questionable code, stay respectful. Code often looks strange or naive because:

- the author was focused on shipping on time
- refactors were half done
- deadlines crushed quality
- different skill levels, different time constraints

This code was written, and kindly donated, by an earlier version of one of our own students. It was created during the first year of their studies. For context: the student graduated in 2022, wrote a bachelor thesis on virtual pets, and submitted three games to that year’s Gotland Game Conference, earning two jury spotlight awards. Since then, they have worked at several studios in Europe and China and completed a Master of Science in Game Design & Technology.

It’s easy to form opinions about code, but remember: we all start somewhere. This project is early work from one of our own students, and today is your chance to practice the same growth. Bring the same curiosity, discipline, and teamwork that this student demonstrated, and you’ll get far. In school and in life.

### 1) Make commits clean and intentional

Before you start a task, decide what the commit message will be. Stick to that one task. Resist the urge to fix random side issues. Use TODOs instead.

### 2) Avoid “hamburger refactors”

Don’t try to fix 19 things in one commit.

- “Make a RAII Texture2D wrapper” is a good commit.
- “Rewrite everything to RAII” is not.

### 3) The game must run before every commit

Every rollback point must compile and run cleanly.

### 4) When stuck: stop

If you're spending more than ten minutes without being able to compile. Take a break. Then roll back to a working state and try something different.

### 5) Ask for Help Early

If you encounter C++ madness:

- Ask ChatGPT after 5% sanity drop.
- Ask Ulf (or ask in the room) after 20%.

If no one is free, rollback and try a different part of the code until help arrives.

## Learning outcomes and the final assignment

This is the kind of work you’ll do in the final assignment. You’ll read an existing codebase, decide which problems matter, refactor in small steps, check the behaviour, and explain your decisions with references.

In this workshop you practise these course outcomes:

- Explain ownership and object lifetimes, and apply RAII and the Rule of Five.
- Use standard-library containers, iterators, and named algorithms where they express the job clearly.
- Use types and interfaces that make intent clear and help prevent mistakes.
- Choose and explain how to signal and handle failures.
- Check that your changes preserve behaviour. Use a unit test where you can isolate a rule worth testing.
- Evaluate code quality and support your judgement with literature, documentation, the Core Guidelines, or static analysis.

[Modern C++ Best Practices course syllabus](https://www.uu.se/en/study/syllabus?query=51136)

## Additional materials

- [Individual catch-up exercise](catch-up.md) for students who miss the first session.
- The 2025 tag preserves the completed classroom refactoring example from the previous edition for comparison after the workshop.

## Credits

* **Snake game:** written by a former student during their first year. Used with permission. Thanks for helping out!
* **Claudius:** the in-house engine the game runs on.
* **Workshop brief:** Ulf Benjaminsson.
* **SDL2:** bundled with its [copying notice](External/SDL2/include/SDL_copying.h).
