# Project Name: "Gaming Tournament Lobby" (Project No. 54)

# Section and Time
Section: D, Sunday 3:00 - 5:00, CRN: 7236

# Team Members
1) Anas Ahmed Osama Atiyah Emam (200066474)
2) Omar Alaa Abdelshafe Ali Sayed (200066691)
3) Abdelrahman Ahmad Abdelrahman Ibrahim Ghareeb (200067698)
4) Shehab Loai Mahmoud Mohamed Dokash (200075873)
5) Omar Fawzi Abdul_Fattah Abdul Ghaffar El Shafie (200076858)

# Project Description
It is an application that manages players and teams in a gaming tournament.
You can register a new player, manage teams, record match results, and display player rankings.

# Project Objectives
1) Manage player information efficiently
2) Organize players waiting for matches
3) Manage teams and their members
4) Record and manage match results
5) Practice searching, sorting, insertion, and deletion operations

# What We Used in the Project
We used only what we learned in our university course:

1) Stack: stores match results using the class `LinkedStack`. It follows the LIFO (Last In First Out) principle and allows the user to view recent results and undo the latest match result.

2) Queue: organizes players waiting for matches using the class `LinkedQueue`. It follows the FIFO (First In First Out) principle.

3) Linked List: stores the player IDs of each team using the class `TeamMembers`. It supports insertion, deletion, searching, and displaying team members.

4) Binary Search Tree (BST): stores and searches player information using unique player IDs, using the class `PlayerBST`. It supports insertion, deletion, searching, and tree traversal.

5) Sorting: `showLeaderboard()` sorts the players by wins using insertion sort.

# Menu (Our Features)
1 Register player, 2 Delete player, 3 Search by ID, 4 Update player name,
5 Display all players, 6 Join waiting queue, 7 Leave waiting queue, 8 Show waiting queue,
9 Play next match, 10 Show recent results, 11 Undo last result, 12 Add player to a team,
13 Remove player from a team, 14 Search player in a team, 15 Show team members, 16 Leaderboard, 17 Show lobby status,
18 Move player to another team, 0 Exit

# Specific Details
The whole program is one file: `Source_Code/source_code.cpp`.
The four structures are written by hand (no std::stack, std::queue, std::list, std::map).
Libraries used: `<iostream>` only. Player names are stored in fixed-size char arrays.

# Project Structure
CS212_Gaming_Tournament_Lobby/
  Source_Code/              source_code.cpp
  Tests/Tests_TC01-TC17/    test inputs (TCxx_name.txt) and saved outputs (TCxx_name_output.txt)
  README.md
  Project_Documentation (.docx and .pdf)

## How to Compile and Run
1) Make sure you have a C++ compiler (G++) installed.
2) Open a terminal inside the `Source_Code` folder and run:

**Windows:**
Compile:
g++ -std=c++11 source_code.cpp -o lobby.exe
Run the program:
.\lobby.exe

**Linux and macOS:**
Compile:
g++ -std=c++11 source_code.cpp -o lobby
Run the program:
./lobby

# Limits
- At most 50 players and 4 teams (Red, Blue, Green, Yellow). A name has at most 29 characters. Player IDs are from 1 to 99999.
- The BST is not self-balancing. IDs inserted in sorted order make it a chain, and search becomes O(n).
- The leaderboard uses insertion sort, O(n^2). This is fine for at most 50 players.
- Undo only reverses the win/loss counters; it does not put the two players back in the queue.
- Data is kept in memory only and is lost when the program exits.

# Big-O Summary
Operation                                                Cost
1) Stack push, pop, peek                                 O(1)
2) Queue enqueue, dequeue, front                         O(1)
3) Queue removeValue (from the middle)                 O(n)
4) Linked list insert (at the head)                      O(1)
5) Linked list remove, search                            O(n)
6) BST insert, search, remove                            O(log n) average, O(n) worst case
7) BST traversals                                        O(n)
8) Leaderboard (insertion sort)                          O(n^2) worst case

# Tests
The project has 17 test cases (TC01 to TC17) in the `Tests/Tests_TC01-TC17` folder.
Each test has an input file (TCxx_name.txt) and the saved output (TCxx_name_output.txt).

**File**                                    **What it tests**
TC01_register_display.txt               Register players and display them
TC02_duplicate_id.txt                   Duplicate ID is rejected
TC03_invalid_menu_input.txt             Invalid menu input (text, out of range)
TC04_empty_name.txt                     Empty name is rejected
TC05_empty_structures.txt               All structures empty
TC06_search_by_id.txt                   Search by ID (found / not found)
TC07_update_name.txt                    Update player name
TC08_match_needs_two_players.txt        Match needs at least 2 players
TC09_queue_match_undo.txt               Queue (FIFO), match, results stack, undo
TC10_queue_join_leave.txt               Duplicate join / leave queue
TC11_teams.txt                          Teams: add, move, search, display members, remove
TC12_bst_delete_traversals.txt          BST deletion (two children) and traversals
TC13_delete_cascade.txt                 Delete player removes from queue and team
TC14_boundary_ids.txt                   Boundary IDs (0, 1, 99999, 100000)
TC15_leaderboard_sort.txt               Leaderboard sorted by wins
TC16_max_capacity.txt                   Maximum capacity (50 players)
TC17_name_length.txt                    Name length limit (29 characters)

# To run a test (from inside the Source_Code folder):
Command Prompt (cmd):
lobby.exe < ..\Tests\Tests_TC01-TC17\TC01_register_display.txt

PowerShell:
cmd /c "lobby.exe < ..\Tests\Tests_TC01-TC17\TC01_register_display.txt"

Linux / macOS:
./lobby < ../Tests/Tests_TC01-TC17/TC01_register_display.txt

To save the output (PowerShell):
cmd /c "lobby.exe < ..\Tests\Tests_TC01-TC17\TC01_register_display.txt > ..\Tests\Tests_TC01-TC17\TC01_register_display_output.txt"

# Validation
The program checks user input to prevent invalid menu choices, incorrect player IDs, empty names, names that are too long, and invalid team numbers.
If a player is registered with an ID that already exists, the program shows: `Cannot register: ID <id> already exists.`

# Conclusion
This project demonstrates the practical use of fundamental data structures. It contains a Stack, a Queue, a Linked List, and a Binary Search Tree in one application to manage a gaming tournament lobby.