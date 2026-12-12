# Academic Competition Registration System - CS212 Final Project (Team 102)

A console program in C++ for registering teams in an academic competition. The organizer adds teams with their
members, registers each team in a competition category, verifies the registered teams in the order they came,
cancels registrations, and can undo the last cancellation.

All data structures are written by us (no STL containers): **Stack, Queue, Linked List and BST**.
The code is C++17 and uses only `<iostream>` and `<string>`, like the labs.

## Team

| Name | ID | Section | Part |
|------|----|---------|------|
| Pola Antonios Boshra Eshak Tony (Team Leader) | 200072146 | K1 | Menu, integration, Bubble Sort and Binary Search - `main.cpp`, `sortsearch.h` |
| Al-Shaymaa Ezzat Mohamed Sallouma | 200069198 | K1 | Stack (cancellations and undo) - `cancels.h` |
| Omar Mustafa Sayed Mustafa | 200068601 | K2 | BST (team lookup by ID) - `teams.h` |
| Mohamed Ali Ibrahim Mahmoud Hassan | 200071933 | K2 | Linked List (categories and teams) - `registrations.h` |
| Razan Mohamed Khairy Abdel-Maksoud Ibrahem | 200067675 | K2 | Circular Queue (teams awaiting verification) - `verify.h` |

## How to build and run (Visual Studio)

1. Open `CompetitionRegistration.sln`.
2. Choose `Debug` and `x64`.
3. Build > Build Solution (Ctrl+Shift+B).
4. Debug > Start Without Debugging (Ctrl+F5).

The exe is created in `out\x64\Debug\CompetitionRegistration.exe`.
The project uses toolset v145 (VS 2026). With an older Visual Studio: Project > Properties > General > Platform Toolset.

## Menu

| Option | What it does | Data structure |
|--------|--------------|----------------|
| 1 - 5 | Add, search, update members, delete team, display (inorder / preorder / postorder) | BST |
| 6 - 9 | Register a team in a category, cancel, search and display registrations | Linked List |
| 10 | Display registrations sorted by category | Bubble Sort |
| 11 | Find all the teams in a category | Binary Search |
| 12 - 14 | Verify next team, display queue, show next team | Circular Queue |
| 15 - 16 | Undo last cancellation, display cancellations | Stack |
| 17 | Summary (count of every structure) | all |
| 0 | Exit | |

Normal use: add team (1) -> register (6) -> verify (12) -> cancel (7) -> undo (15).

## Rules

- Every number must be the whole line (spaces after it are OK). `17abc`, `17.5` or `1 2` are refused and asked again.
  A wrong line is skipped to its end, even a very long one, so nothing from it is read as the next input.
- Team IDs are positive and unique. A team has 1 to 5 members. Names and categories are one word.
- Names and categories are saved in one form (`rOBOTICS` -> `Robotics`), so `ROBOTICS` and `Robotics` are the same category.
- A team can be registered in one category only. A category has at most 3 teams. At most 100 registrations.
- A new registration is "Pending" and joins the verification queue (5 places). Verify takes the team at the front (FIFO).
- A registration cannot be cancelled while the team is waiting for verification.
- A team cannot be deleted while it is registered, or while a cancellation of this team is in the stack
  (so undo can never give an old registration to a new team with the same ID).
- Cancelling pushes the team and its category on the stack. Undo looks at the top (peek) and puts the registration back
  as "Verified". It is refused if the team is registered again, the list is full or the category is full.
  The cancellation is popped in both cases, so the next undo can work.
- The stack keeps the last 10 cancellations. When it is full, the oldest one is removed to make room.
- If the input ends (EOF) the program exits safely.

## Files

```
Source_Code/   main.cpp, teams.h, registrations.h, verify.h, cancels.h, sortsearch.h (808 lines)
Tests/         10 input files, their real outputs and test_cases.md (69 cases)
Screenshots/   01-16 and 22 program screenshots (cmd), 17-21 Visual Studio, code/ the code images used in the report
               (inputs for 01-16 and 22 are in Tests/screenshot_inputs)
Report/        project report (Word)
Individual_Submissions/  txt file for each student
```

Run a test (cmd): `out\x64\Debug\CompetitionRegistration.exe < Tests\test1_teams_bst_input.txt`

## Limitations

- Verification queue capacity: 5 teams.
- Cancellation stack capacity: 10 records. When the stack is full, the oldest cancellation record is removed
  (it cannot be undone any more).
- Maximum registrations per category: 3. Maximum registrations: 100. Maximum team members: 5.
- Category names are typed by the user (there is no fixed list). Letter case does not matter:
  `robotics`, `ROBOTICS` and `Robotics` are saved as `Robotics`.
- Names and categories must be one word.
- A team that has a cancellation in the stack cannot be deleted. It can be deleted after its record leaves the stack
  (undo refused, or the record removed as the oldest when the stack is full).
- Undo works only for cancellations (not for team changes).
- The BST is not balanced, so in the worst case (IDs added in order) search is O(n).
- Data is not saved to a file.
