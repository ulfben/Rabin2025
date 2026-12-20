# Rabin Profiler (2025)

## Purpose
Practice reviewing legacy C code, identifying code smells, and planning and executing a refactor that brings an old API and implementation up to modern C++ quality.

![game_programming_gems](game_programming_gems.jpg)

Steve Rabin is an AI Game Programmer who contributed many articles to the *Game Programming Gems* series. He was also an editor for several of the books, and later created the *AI Game Programming Wisdom* anthology series.  
Today he is the principal software architect at Nintendo of America.

Back in 2001 he contributed a Gem containing a simple profiler: a small piece of C code used to measure where a game spent time during a frame.  
It is roughly 220 lines of C, and in this workshop we will port it to Modern C++.

---

## Part 1 — Individual Review (45 minutes)

1. Download `Rabin_Profiler_2025.zip`, build, and run it (under Week 3 on the course site).
2. Create a Git repository and commit the unmodified starting code.
3. Skim `Rabin.cpp` to understand the intended behavior, but focus your attention on `Profiler.h` and `Profiler.cpp`.

### Your task for the next 45 minutes

Read the code carefully and add `// TODO:` comments wherever you spot something that should be improved.

For each TODO, describe:

- **What smell, issue, or risk you notice**  
  Use concepts from the course: interface design, ownership, invariants, clean code principles, and modern C++ idioms.

- **Why it matters**  
  Connect it to readability, maintainability, safety, correctness, performance, or expressivity.

- **Optionally: how it might be improved**  
  No full rewrite required – just your reasoning.

### Prioritize issues that matter for this course

Focus on:

- API expressivity and correctness  
- Simplifying control flow  
- Strengthening invariants and types  
- Clarifying ownership and lifetime  
- Improving readability and structure  

Capture your observations directly in the code, or in a Google Doc with syntax highlighting.  
You will bring these notes into the group discussion.

---

## Part 2 — Group Debrief (15–20 minutes)

We gather as a group and collect findings.  
The goal is to identify the *common* problems and agree on a shared list of target improvements.

---

## Part 3 — Refactor (remainder of the workshop)

Using your notes and the group’s shared list, refactor the profiler toward modern C++.  
You do not need to fix everything. Focus on meaningful improvements that demonstrate course concepts.

---

## Credits

* **Profiler:** original C code by Steve Rabin, published in *Game Programming Gems* (2000). Included here for teaching.
* **Workshop brief:** Ulf Benjaminsson.
