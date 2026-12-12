# Test Cases - Academic Competition Registration System (Team 102)

Run a test from the project folder (cmd):

```
out\x64\Debug\CompetitionRegistration.exe < Tests\test1_teams_bst_input.txt
```

The real output of each run is saved in the matching `_output.txt` file.
The "Actual result" column is taken from these saved outputs.
Types: **Normal**, **Empty**, **Boundary** (one item, first/last, full), **Invalid** (wrong, duplicate or missing input), **Integration**.

| # | Test | Type | Input (menu option) | Expected result | Actual result | Pass/Fail |
|---|------|------|---------------------|-----------------|---------------|-----------|
| 1 | Display teams when BST is empty | Empty | 5 | "No teams" | "No teams" | Pass |
| 2 | Add teams 50,30,70,20,40,60,99 | Normal | 1 (ID, count, names) | All 7 added | "Team added" 7 times | Pass |
| 3 | Members count 0 and 6 | Boundary | 1 -> 80, count 0 / 6 | "Members must be from 1 to 5" | "Members must be from 1 to 5" twice | Pass |
| 4 | Duplicate team ID | Invalid | 1 -> 30 | "This ID already exists" | "This ID already exists" | Pass |
| 5 | Letters / negative ID | Invalid | 1 -> abc, -5 | "Invalid input", then "ID must be positive" | "Invalid input, enter a number", "ID must be positive" | Pass |
| 6 | Inorder / Preorder / Postorder | Normal | 5 | Inorder 20..99 sorted, preorder starts 50, postorder ends 50 | Inorder 20,30,40,50,60,70,99; preorder starts 50; postorder ends 50 | Pass |
| 7 | Names saved in one form | Normal | 1 -> ali, sara, omar | Saved as Ali, Sara, Omar | "Members (3): Ali, Sara, Omar" | Pass |
| 8 | Search team found / not found | Normal / Invalid | 2 -> 40, 2 -> 500 | Team shown / "Team not found" | Team 40 shown / "Team not found" | Pass |
| 9 | Update members (ID key unchanged) | Normal | 3 -> 30, 3 names | Members changed, ID same | "Team updated", "Team: 30  Members (3): Mona, Hany, Samy" | Pass |
| 10 | Delete leaf (20), two children (70), root (50) | Boundary | 4 -> 20, 70, 50 | Inorder still sorted: 30,40,60,99 | "Team deleted" 3 times; inorder 30,40,60,99; new root 60 | Pass |
| 11 | Delete / update missing team | Invalid | 4 -> 500, 3 -> 500 | "Team not found" | "Team not found" | Pass |
| 12 | Display / search / sort / category search on empty list | Empty | 9, 8 -> 10, 10, 11 | Safe messages | "No registrations" / "This team is not registered" | Pass |
| 13 | Register a team | Normal | 6 -> 10, programming | Added to list and queue | "Team 10 registered in Programming, waiting for verification" | Pass |
| 14 | Register a missing team | Invalid | 6 -> 99 | "Team not found" | "Team not found" | Pass |
| 15 | Register the same team twice | Invalid | 6 -> 10 again | Refused | "Team is already registered" | Pass |
| 16 | Display registrations (traversal) | Normal | 9 | 3 records, status Pending | 3 records, "Total registrations: 3" | Pass |
| 17 | Search registration | Normal | 8 -> 20 | Record shown | "Team: 20  Category: Robotics  Status: Pending" | Pass |
| 18 | Delete a team that is registered | Invalid | 4 -> 10 | Refused | "Team is registered, cancel the registration first" | Pass |
| 19 | Cancel a team that is not registered | Invalid | 7 -> 99, 7 -> 40 | Refused | "This team is not registered" | Pass |
| 20 | Delete middle, first and last node | Boundary | 7 -> 20, 10, 30 | List stays linked, then empty | Total 2, then 1, then "No registrations" | Pass |
| 21 | Delete team after its registration is cancelled | Invalid | 4 -> 10 | Refused, its cancellation is in the stack | "Team has a cancellation in the history, cannot delete" | Pass |
| 22 | Category name in any letter case | Normal | 6 -> math, robotics, ROBOTICS | Saved as Math / Robotics | "registered in Math", "registered in Robotics" | Pass |
| 23 | Category full (3 teams) | Boundary | 6 -> 6, robotics | Refused | "Category Robotics is full (3 teams)" | Pass |
| 24 | Bubble Sort by category | Normal | 10 | Ai, Math, Programming x2, Robotics x3 | Sorted list in that order, same-category order kept | Pass |
| 25 | Binary Search: category with 3 teams | Normal | 11 -> robotics | All 3 teams shown | Teams 1, 3, 5; "Teams in Robotics: 3 of 3" | Pass |
| 26 | Binary Search: category with 1 team | Boundary | 11 -> math | 1 team shown | "Teams in Math: 1 of 3" | Pass |
| 27 | Binary Search: category not found | Invalid | 11 -> chess | "No teams in Chess" | "No teams in Chess" | Pass |
| 28 | Category with two words | Invalid | 11 -> Data Science | Refused | "Please enter one word only" | Pass |
| 29 | Verify / display / next on empty queue | Empty | 12, 13, 14 | Safe message | "No teams waiting for verification" 3 times | Pass |
| 30 | Queue full (5 teams) | Boundary | 6 x5, then 6 | 6th registration refused | "Front -> 1 2 3 4 5 <- Rear", "Waiting: 5 of 5", "Verification queue is full, verify teams first" | Pass |
| 31 | Next team (front) | Normal | 14 | Team 1 shown, not removed | "Next team to verify:" Team 1 (Pending) | Pass |
| 32 | Cancel while waiting for verification | Invalid | 7 -> 1 | Refused | "Team is waiting for verification, cannot cancel" | Pass |
| 33 | FIFO verification + circular wraparound | Normal | 12, 12, 6 -> 6, 13 | 1 then 2 verified; queue 3 4 5 6 | "Team 1 is verified", "Team 2 is verified", "Front -> 3 4 5 6 <- Rear" | Pass |
| 34 | Verify until the queue is empty | Boundary | 12 x5 | All Verified, then empty message | Teams 3,4,5,6 verified, then "No teams waiting for verification" | Pass |
| 35 | Undo / display on empty stack | Empty | 15, 16 | "Nothing to undo" / "No cancellations" | "Nothing to undo" / "No cancellations" | Pass |
| 36 | Cancellations in the stack (LIFO) | Normal | 7 -> 1, 7 -> 3, 16 | Team 3 on top | "Team 3 cancelled from Robotics" first, "Cancellations: 2 of 10" | Pass |
| 37 | Undo last cancellation twice | Normal | 15, 15, 9 | Team 3 back, then team 1 back | "Team 3 is back in Robotics", "Team 1 is back in Math" | Pass |
| 38 | Undo refused: team registered again | Invalid | 7 -> 2, 6 -> 2, 15 | Refused, removed from history | "Cannot undo, team 2 is registered again" + "This cancellation is removed from the history" | Pass |
| 39 | Undo refused: category full | Boundary | 7 -> 1, Math filled by 2,4,5, 15 | Refused | "Cannot undo, category Math is full" | Pass |
| 40 | Delete a team, then undo its cancellation | Invalid | 7 -> 3, 4 -> 3, 15 | Delete refused, undo works | "Team has a cancellation in the history, cannot delete", then "Team 3 is back in Robotics" | Pass |
| 41 | History stack full (10) | Boundary | 7 eleven times | 11th cancel works, oldest removed | "History is full, the oldest cancellation is removed", "Cancellations: 10 of 10" | Pass |
| 42 | Undo after the stack was full | Normal | 15, 8 -> 11 | Team 11 back (top), team 1 is gone | "Team 11 is back in Physics"; team 1 "not registered"; "Cancellations in history: 9" | Pass |
| 43 | Delete a team whose cancellation is still in the stack | Invalid | 4 -> 2 | Refused | "Team has a cancellation in the history, cannot delete" | Pass |
| 44 | Delete a team after its cancellation left the full stack | Boundary | 4 -> 1 | Team deleted (its record was removed as the oldest) | "Team deleted", "Teams: 10" | Pass |
| 45 | Full workflow: add -> register -> next -> verify -> search | Integration | test7 | Team goes through BST, list and queue | Team 10 shown with "Status: Verified" | Pass |
| 46 | Cancel -> stack -> undo -> list | Integration | 7, 16, 15, 9 | Registration back in the list | "Team 10 is back in Programming", "Total registrations: 1" | Pass |
| 47 | Cancel -> delete team -> undo | Integration | 7, 4, 15 | Delete refused, undo brings the team back | "Team has a cancellation in the history, cannot delete", "Team 10 is back in Programming", summary 1 team, 1 registration | Pass |
| 48 | Invalid menu choice / letters | Invalid | 99, x | "Invalid Choice" / "Invalid input" | "Invalid Choice" / "Invalid input, enter a number" | Pass |
| 49 | Exit | Normal | 0 | Memory freed, "Goodbye" | "Goodbye" | Pass |
| 50 | Number with letters after it | Invalid | menu -> 17abc | Whole line refused | "Invalid input, enter a number", then summary for 17 | Pass |
| 51 | Decimal / two numbers / spaces after number | Invalid | 17.5, 1 2, "17   " | 17.5 and 1 2 refused, 17 with spaces accepted | "Invalid input" for both, summary shown | Pass |
| 52 | Integer overflow | Invalid | 99999999999 | Refused, asks again | "Invalid input, enter a number" | Pass |
| 53 | ID with letters | Invalid | 1 -> 5x | Refused, asks again | "Invalid input", then count asked | Pass |
| 54 | Member name with two words | Invalid | 1 -> "Ali Hassan" | Refused, team not added | "Please enter one word only", then "No teams" | Pass |
| 55 | Members count 2.5 | Invalid | 1 -> 2.5 | Refused, asks again | "Invalid input", then team added with 2 members | Pass |
| 56 | Update with a two-word name | Invalid | 3 -> "Ali Samy" | Refused, data not changed | "Please enter one word only", team still Ali, Sara | Pass |
| 57 | Same category in other letter case | Normal | 6 -> robotics, ROBOTICS, 11 -> rObOtIcS | One category "Robotics" | "Teams in Robotics: 2 of 3" | Pass |
| 58 | Very long line: 1000 letters then 7 | Invalid | menu -> aaa...a7 | Whole line refused, 7 is not run | One "Invalid input", then summary for 17 | Pass |
| 59 | Very long line: 1500 letters | Invalid | menu -> 1500 letters | One message only | One "Invalid input", then the list for 9 | Pass |
| 60 | Input ends without 0 (EOF) | Boundary | file ends with 17abc | Program exits safely | "Goodbye" | Pass |
| 61 | 100 registrations | Boundary | 6 x100 | All registered | "Registrations: 100" | Pass |
| 62 | 101st registration | Boundary | 6 | Refused before asking anything | "Registration list is full (100)" | Pass |
| 63 | Undo when the list is full | Boundary | 7 -> 1, 6 -> 101, 15 | Refused | "Cannot undo, the registration list is full" | Pass |
| 64 | Binary Search on 100 records | Normal | 11 -> groupab, groupbh | 3 teams / 1 team | "Teams in Groupab: 3 of 3", "Teams in Groupbh: 1 of 3" | Pass |
| 65 | Delete a team that has a cancellation in the stack | Invalid | 7 -> 10, 4 -> 10 | Refused | "Team has a cancellation in the history, cannot delete" | Pass |
| 66 | Add a new team with the same ID | Invalid | 1 -> 10 | "This ID already exists" | "This ID already exists" | Pass |
| 67 | Undo after the refused delete | Integration | 15, 2 -> 10 | The original team 10 (Ali) is back in Math | "Team 10 is back in Math", "Members (1): Ali", "Status: Verified" | Pass |
| 68 | Delete after the cancellation left the stack (undo refused) | Boundary | 7 -> 10, Math filled by 20,30,40, 15, 4 -> 10 | Undo refused and removed, then delete works | "Cannot undo, category Math is full", then "Team deleted" | Pass |
| 69 | Reuse the team ID after the delete | Integration | 1 -> 10 (hany), 15, 2 -> 10 | New team added, nothing to undo, not registered | "Team added", "Nothing to undo", "Members (1): Hany", "Not registered in any category" | Pass |

Test files: test1 = 1-11, test2 = 12-21, test3 = 22-28, test4 = 29-34, test5 = 35-40, test6 = 41-44, test7 = 45-49, test8 = 50-60, test9 = 61-64, test10 = 65-69.

Not testable from the menu: `pop()` / `peekStack()` on an empty stack and `dequeue()` / `queueFront()` on an
empty queue. The menu checks `isStackEmpty()` / `isQueueEmpty()` first, so these messages are only safety checks.
The same for "Cannot undo, team X was deleted" in `undoCancel()`: a team that has a cancellation in the stack
cannot be deleted (cases 21, 40, 43, 47, 65), so this check is kept only for safety.
