# Rabin's Profiler — Refactoring Workshop

*A two-session workshop in [Modern C++ Best Practices](https://www.uu.se/en/study/course?query=5SD818) at Uppsala University, Campus Gotland.*

Practise reviewing legacy C code, identifying code smells, and planning and carrying out a refactor that brings an old API and implementation closer to Modern C++. We start by reviewing and improving the profiler's implementation, then continue with its caller-facing API in the second session.

## Steve Rabin and the profiler

Steve Rabin worked as a game AI programmer, contributed to the *Game Programming Gems* books and edited the *AI Game Programming Wisdom* series. He went on to help build Nintendo's CPU profiling tools. His [2026 GDC biography](https://schedule.gdconf.com/speaker/rabin-steve/20199) describes his work on game performance and development tools at Electronic Arts.

![Covers from the Game Programming Gems book series](game_programming_gems.jpg)

In the first *Game Programming Gems* volume, published in 2000, Rabin wrote about a small C profiler that measures where a game spends its time in each frame. The starter is adapted from that example. The article explains what the numbers mean and why the profiler was designed the way it was.

**Original reading:** Steve Rabin, “Real-Time In-Game Profiling,” *Game Programming Gems*, Charles River Media, 2000, pp. 120–130. [Article listing](https://gameenginegems.com/gemsdb/author.php?id=73).

## Set up the starter

1. Fork this repository and clone your fork, or download the source ZIP from the **Code** menu and extract it. Open `Rabin2026.slnx` in Visual Studio 2026 with **Desktop development with C++** installed.
2. Select **Debug | x64** and press **F5**. Expect compiler and C++ Core Check warnings from the starter. Let the demo print a few frames and check that you see `Main Game Loop` and `Graphics`. Stop it with **Shift+F5**.
3. If you cloned the repository, the starting code is already committed. If you downloaded the ZIP, commit the unmodified starter before editing. Use Visual Studio or PowerShell as described below.

**Visual Studio.** Choose **Git → Create Git Repository** and select **Local only**. Use the folder containing `Rabin2026.slnx`. If the starter files still appear in **View → Git Changes**, enter `Import Rabin profiler starter` and choose **Commit All**. [Microsoft’s guide to creating a local repository](https://learn.microsoft.com/en-us/visualstudio/version-control/git-create-repository?view=visualstudio#work-with-local-repos)

**PowerShell.** Open PowerShell in the folder containing `Rabin2026.slnx` and run these commands.

```powershell
git init
git add .
git commit -m "Import Rabin profiler starter"
```

![Profiler demo showing two frames with the Main Game Loop and Graphics samples](starter-output.png)

*Example output from the starter. The sample names and nesting should stay recognisable as you refactor. The measured timings and percentages will vary.*

## AI during this workshop

**[AI:0](https://0rwx.com/) for the review, whiteboard discussion, and first refactor.** Turn off AI completions and read the code yourself. Reading unfamiliar code, working out what it does, and explaining why a particular smell matters are the skills we’re practising. Do your first refactor by hand so you also get to turn one of your findings into a working change.

**Optional after your first refactoring commit · [AI:w](https://0rwx.com/).** You may ask a coding agent to implement one small refactor from your own review. Write down the problem and the intended change first, then give the agent that task. Read the diff, build and run it yourself, and commit only changes you can explain. Note what the AI contributed and what you checked.

## Part 1 — Individual review

Skim `Rabin2026.cpp` to understand how the profiler is used. Concentrate on `profile.h` and `profile.cpp`. Keep a list of findings in your notes and include the file and function for each one.

Write a few lines for each finding.

- **What smell, issue, or risk do you see?** Use concepts from the course, such as interface design, ownership, invariants, clean code, and Modern C++ idioms.
- **Why does it matter here?** Connect it to readability, maintainability, safety, correctness, performance, or how clearly the code expresses its intent.
- **How might you improve it?** Add a short note if you have an idea.

### Prioritise issues that matter for this course

- **API expressivity and correctness.** Look at the arguments and return types in `profile.h`. What does the caller pass in? Which parameters carry results? Could a different type or signature make the function easier to use correctly?
- **Simplifying control flow.** Can you tell what each loop does, how it advances, and when it stops? Check what happens with an empty collection or when all the sample slots are in use.
- **Strengthening invariants and types.** What needs to stay true about the profiler’s data? Where does the implementation rely on a separate flag, counter, or convention to keep track of it?
- **Clarifying ownership and lifetime.** Who owns the data? Which values are only needed inside a loop, which belong to the current frame, and which belong to the profiler’s history?
- **Improving readability and structure.** Are the functions a reasonable length for what they do? Where does a function switch from one job to another? Look for variables declared long before they get a useful value.

## Part 2 — Group debrief

Bring one finding to the whiteboard. We’ll collect one list for the header and one for the implementation. Show where the smell occurs and explain why it matters. Choose one change from the shared list or your own review that you can finish today.

## Part 3 — Refactor

1. **Start from working code.** Build and run the profiler before you edit. Check the behaviour you’re about to change.
2. **Pick one problem.** Read the original implementation and its call sites until you can explain what the code does. Before changing or removing a line, work out what job it does and what behaviour your refactor needs to preserve.
3. **Make that one change, then build and run again.** Check the behaviour you touched and confirm that the profiler still reports the expected sample names, nesting, and structure. The measured percentages will vary.
4. **Commit once it builds and runs correctly.** Use **Git Changes → Commit All** in Visual Studio or `git commit -am "Describe the change"` in PowerShell. Give the commit a message that says what changed. Then pick your next problem.

A red squiggle is a prompt to read the diagnostic and work out what broke. If changing a character array to `std::string` makes a `strcpy` call invalid, trace what the call copies and where that value is used. Make sure the new code still puts the right value there.

## Session 2 — Caller-facing API and further refactoring

Bring your review notes, your first refactoring commit and one remaining issue. Start by reviewing the profiler from its caller's perspective. What must be set up before a sample can be recorded? How do callers know which profiling calls must be paired?

Continue through your findings using the same review, refactor, build, run and commit cycle. Work on an issue that improves the public interface or reduces the implementation's complexity, and check that the resulting profiler still reports the expected sample structure.

## Learning outcomes and the final assignment

- **Review unfamiliar C++ code.** Identify concrete problems in an interface or implementation and explain their consequences using ideas from the course.
- **Explain your design choices.** Reason about what types and interfaces express, who owns the data, how long values live, and when a standard container or algorithm would make the code clearer or safer.
- **Make and check a focused refactor.** Apply a Modern C++ practice to a real finding, check that the profiler still behaves as intended, and record the change in Git.

This is the same kind of work you’ll do in the final assignment. Find the issues that matter, explain your reasoning with evidence, and show that the changes you choose to make address the problems you identified. [Course syllabus](https://www.uu.se/en/study/syllabus?query=51136)

## Previous edition

The 2025 tag preserves the completed classroom refactoring example from the previous edition for comparison after the workshop.

## Credits

* **Profiler:** original C code by Steve Rabin, published in “Real-Time In-Game Profiling,” *Game Programming Gems* (2000), pp. 120–130. The starter retains the original copyright notices.
* **Workshop brief:** Ulf Benjaminsson.
