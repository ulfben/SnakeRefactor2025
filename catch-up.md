# Individual catch-up exercise — Snake refactoring

This assignment is for students who missed the first Snake workshop session. Complete the first session's work on your own and submit your review report in Studium **before the second workshop session begins**. You’ll continue working on Snake individually in that session.

## Build and review the starter

Get the [Snake starter](README.md#set-up-and-play-the-original) from this repository. Open `Claudius.slnx` in Visual Studio 2026, select **Debug | x64**, and press **F5**. Use the **Desktop development with C++** workload.

If you downloaded the source ZIP, commit the starting code as-is in a local Git repository. If you cloned the repository, the starting code is already committed. Play the original. Try turning, eating an apple, hitting a wall, and closing the window. You’ll repeat these checks after refactoring.

Spend about 30 minutes reviewing the code. Start at `main()` and follow setup, the game loop, and shutdown. Follow at least one path into the gameplay code. Record what you find before you edit.

## Write your review report

This workshop is your first practice run for the final refactoring assignment. You’ll review an existing codebase, identify problems in its implementation and design, and apply Modern C++ best practices to address them.

The report takes the place of the whiteboard discussion in Session 1. **Use what we’ve covered in the first three weeks of Modern C++ to evaluate the code.** Connect each finding to a specific idea from the course and explain why it matters in this game.

Include at least one finding about resource ownership or lifetime and look for issues elsewhere in the code as well. Two-step initialization, hard-to-use interfaces, poorly chosen types or algorithms, and unnecessary complexity are good places to look.

For each finding, include:

- The file and function, with a short code excerpt where it helps.
- What the problem is and why it matters in this game.
- What you would change. Cite the relevant guideline, course reading, or library documentation where it supports your reasoning.

The report can include issues you plan to tackle in the second session.

## Complete the window refactoring from Session 1

Give the SDL window a scoped C++ owner. The constructor takes the window settings, calls `SDL_CreateWindow`, and throws with the message from `SDL_GetError()` if creation fails. Handle the exception in `main()`. Release the window in the destructor with `SDL_DestroyWindow`. Decide explicitly which copy and move operations the owner supports.

Keep the renderer failure check and make sure the renderer still gets destroyed before the window on normal exit. Trace what happens to the window if renderer creation fails. Build, play, and close the game again. **Commit the window ownership patch before making another change.**

[SDL2 window creation](https://wiki.libsdl.org/SDL2/SDL_CreateWindow) · [SDL2 window destruction](https://wiki.libsdl.org/SDL2/SDL_DestroyWindow) · [C++ Core Guidelines R.1](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rr-raii)

## Submit and continue in the second session

Upload your review report as **one PDF** to this assignment before the second workshop session. Include the commit ID for your window refactor and a sentence about what you checked after the change.

Bring your working copy and review notes to the second session. Use your findings to continue refactoring on your own and submit your own workshop PDF.
