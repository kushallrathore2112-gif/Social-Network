# Social Network Connection Finder

A simple C program that lets you build a small social network and explore
connections between people.

The program uses names as user accounts and friendships as two-way
connections. For example, if Alice is friends with Bob, the program knows that
Bob is also friends with Alice.

## Table of Contents

- [Project Overview](#project-overview)
- [Why This Project Is Useful](#why-this-project-is-useful)
- [Features](#features)
- [How the Program Works](#how-the-program-works)
- [How to Build and Run](#how-to-build-and-run)
- [Complete Menu Guide](#complete-menu-guide)
- [Easy Example: Trying the Program](#easy-example-trying-the-program)
- [Friend Suggestions Explained](#friend-suggestions-explained)
- [Shortest Connection Explained](#shortest-connection-explained)
- [Friend Groups Explained](#friend-groups-explained)
- [Input Rules](#input-rules)
- [Project Structure](#project-structure)
- [Main Data Structures](#main-data-structures)
- [Limitations](#limitations)
- [Future Improvements](#future-improvements)

---

## Project Overview

The **Social Network Connection Finder** is a console-based application written
in C. A user can:

1. Add people to the network.
2. Create friendships.
3. Remove friendships.
4. View the network.
5. Find the shortest connection between two people.
6. Identify separate friend groups.
7. Receive friend suggestions.

The program does not need a database or internet connection. Everything is
stored temporarily in computer memory and is removed when the program exits.

---

## Why This Project Is Useful

This project demonstrates how a real social network can represent people and
their relationships.

It is useful for learning:

- C programming
- Structures and pointers
- Linked lists
- Dynamic memory allocation
- Breadth-first search
- Depth-first search
- Sorting and ranking
- Menu-based program design
- Recursive functions

In simple terms, a social network is a collection of people and the
connections between them. This is a common example of a **graph**, where:

- Each person is a **node** or **vertex**.
- Each friendship is an **edge** or **connection**.

---

## Features

| Feature | Simple Explanation |
| --- | --- |
| Add user | Adds a person to the network |
| Add friendship | Connects two existing people |
| Remove friendship | Removes a connection between two people |
| Show network | Displays every person and their friends |
| Find shortest connection | Finds the smallest number of friendship links between two people |
| Show friend groups | Finds groups that are not connected to each other |
| Suggest friends | Finds people with mutual friends and ranks them |

### Friendship Behavior

Friendships are always **two-way**.

```text
Alice -- Bob
```

This means both of the following are true:

- Alice is friends with Bob.
- Bob is friends with Alice.

---

## How the Program Works

The program repeats the following steps:

1. Display a menu.
2. Ask the user to enter a number.
3. Perform the selected operation.
4. Display the result.
5. Display the menu again.

The program stops when the user chooses **0**.

---

## How to Build and Run

### Requirements

You need:

- A C compiler, such as GCC or Clang
- A terminal or command prompt

### Build the Program

Open a terminal inside the project folder and run:

```sh
clang -std=c11 -Wall -Wextra -pedantic program.c -o program
```

If Clang is not installed but GCC or `cc` is available, use:

```sh
gcc -std=c11 -Wall -Wextra -pedantic program.c -o program
```

or:

```sh
cc -std=c11 -Wall -Wextra -pedantic program.c -o program
```

### Run the Program

On macOS or Linux:

```sh
./program
```

On Windows, if the executable is named `program.exe`, run:

```sh
program.exe
```

---

## Complete Menu Guide

| Choice | Menu Name | What It Does |
| --- | --- | --- |
| `1` | Add user | Creates a new person |
| `2` | Add friendship | Creates a two-way friendship |
| `3` | Remove friendship | Removes an existing friendship |
| `4` | Show network | Prints the network using text |
| `5` | Find shortest connection | Uses BFS to find the shortest path |
| `6` | Show friend groups | Uses DFS to find separate groups |
| `7` | Suggest friends | Suggests people who are not direct friends but share mutual friends |
| `0` | Exit | Frees allocated memory and closes the program |

---

## Easy Example: Trying the Program

Suppose you want to create this network:

```text
Alice -- Bob -- Carol
  \              /
   -------- David
```

### Step 1: Add the People

Choose **1** and enter these names one at a time:

```text
Alice
Bob
Carol
David
```

### Step 2: Add Friendships

Choose **2** and enter two names for each friendship.

For example:

```text
First user: Alice
Second user: Bob
```

Now repeat for:

- Alice and David
- Bob and Carol
- Carol and David

### Step 3: View the Network

Choose **4** to show the list:

```text
Alice -> Bob David
Bob -> Alice Carol
Carol -> Bob David
David -> Alice Carol
```

The exact order of friends may differ because they are stored in a linked list,
but the connections will be correct.

### Step 4: Find a Shortest Connection

Choose **5**, then enter:

```text
From user: Alice
To user: Carol
```

One result could be:

```text
Shortest connection: Alice -> Bob -> Carol
Degree of separation: 2
```

`Degree of separation: 2` means there are two friendship links between Alice
and Carol.

---

## Friend Suggestions Explained

Choose menu option **7** and enter a person’s name.

The program searches for people who:

- Are not the same person.
- Are not already friends with the selected person.
- Have at least one mutual friend.

The suggestions are ordered from **most mutual friends** to **fewest mutual
friends**. If two suggestions have the same number of mutual friends, the
program lists names in alphabetical order.

### Example

```text
Alice is friends with Bob and Carol.

David is friends with Bob.
Eve is friends with Bob and Carol.
```

If suggestions are requested for Alice:

- Eve has 2 mutual friends: Bob and Carol.
- David has 1 mutual friend: Bob.

The result will therefore show Eve before David.

---

## Shortest Connection Explained

Menu option **5** uses **Breadth-First Search**, or **BFS**.

BFS is used because it checks people in levels:

1. Direct friends.
2. Friends of friends.
3. Friends of those people.
4. And so on.

This makes BFS find the shortest possible connection in a social network.

The program also keeps a parent for every person it finds. The parent records
how a person was reached. It uses this information to print the complete path.

If no path exists, the program prints:

```text
No connection found.
```

---

## Friend Groups Explained

Menu option **6** uses **Depth-First Search**, or **DFS**.

DFS follows one connection at a time as far as it can before returning to
other connections.

The program uses DFS to find all people who belong to one connected group.
People who are not reachable from that group are placed in a separate group.

### Example

```text
Group 1: Alice Bob Carol
Group 2: David Eve
```

These two groups are disconnected. There is no friendship path from a person
in one group to a person in the other.

---

## Input Rules

- Names must contain 1 to 50 characters.
- Extra leading or trailing spaces are removed.
- Letter case is preserved:
  - `Alice` and `alice` are two different names.
- Duplicate names are not allowed.
- A person cannot become their own friend.
- A friendship can only be created between users that exist.
- An existing friendship cannot be added twice.
- Removing an unknown friendship is not allowed.
- A friendship can be removed without deleting either person.
- Input longer than the program’s name limit is rejected.

---

## Project Structure

```text
Social Network/
├── program.c
├── program
├── README.md
└── .gitignore
```

| File | Purpose |
| --- | --- |
| `program.c` | Contains all program code |
| `program` | Compiled executable, if built |
| `README.md` | Project documentation |
| `.gitignore` | Lists files Git should ignore |

---

## Main Data Structures

### FriendNode

Each friend is stored in a linked-list node:

```c
typedef struct FriendNode
{
    int user_index;
    struct FriendNode *next;
} FriendNode;
```

`user_index` points to another person, and `next` points to the next friend in
the linked list.

### User

Each person has a name and a linked list of friends:

```c
typedef struct
{
    char name[MAX_NAME_LENGTH + 1];
    FriendNode *friends;
} User;
```

### FriendSuggestion

Suggestions include the user index and the number of mutual friends:

```c
typedef struct
{
    int user_index;
    int mutual_friend_count;
} FriendSuggestion;
```

Together, these structures form an **adjacency list**:

```text
Alice -> Bob -> David
Bob   -> Alice -> Carol
Carol -> Bob -> David
David -> Alice -> Carol
```






