# 🧠 Player–Skill Management System (C++)

A console-based C++ program that simulates a **player–skill relationship management system**, using dynamic data structures (linked lists and adjacency connections).

---

## ⚙️ Overview

This project implements a small RPG-style data manager where you can:

- ➕ Add or remove **Players** and **Skills**  
- 🔗 Assign (select) or remove (deselect) skills to/from players  
- 🔍 Search for specific players or skills  
- 📜 Display lists:
  - All players
  - All skills
  - Skills owned by a specific player
  - Players who have a certain skill
  - Full summary (all players + all their skills)

---

## 🧩 Features & Structure

| File | Description |
|------|--------------|
| `main.cpp` | Entry point; runs the main menu |
| `source.cpp` | Core function implementations |
| `header.h` | Structs, typedefs, and function declarations |
| `main.exe` *(optional)* | Compiled Windows binary |

---

## 🧠 Data Structures

- **Doubly linked list** for Players and Skills  
- **Linked connections** (`cNode`) to represent which skills each player has  
- Structs for nested attributes:
  - `Player` → includes nested `Status` (HP, MP, INT, etc.)
  - `Skill` → includes nested `Requirement` (level, MP, INT)

---

## 🧰 How to Compile

### 🪟 Windows (MinGW)
```bash
g++ main.cpp -o main.exe
./main.exe
