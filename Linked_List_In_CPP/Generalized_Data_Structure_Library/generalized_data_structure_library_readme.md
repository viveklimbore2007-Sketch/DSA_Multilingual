<div align="center">

<!-- HERO HEADER -->
<h1>🧬 Generalized Data Structure Library</h1>
<p><strong>A type-agnostic, zero-STL, template-based C++ library implementing 6 core linear data structures from scratch.</strong></p>

<!-- BADGES -->
<p>
  <img src="https://img.shields.io/badge/Language-C%2B%2B11%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Paradigm-OOP%20%26%20Generic%20Templates-blueviolet?style=for-the-badge" alt="Generic Templates" />
  <img src="https://img.shields.io/badge/Structures-6%20Linear%20DS-2ea44f?style=for-the-badge" alt="6 Data Structures" />
  <img src="https://img.shields.io/badge/Dependencies-Zero%20STL%20Containers-orange?style=for-the-badge" alt="Zero STL" />
  <img src="https://img.shields.io/badge/License-MIT-informational?style=for-the-badge" alt="MIT License" />
</p>

<p>
  <a href="#-why-this-library">Why This Library?</a> •
  <a href="#-the-6-data-structures-visual-guide">Visual Guide</a> •
  <a href="#-time-complexity-matrix">Complexity</a> •
  <a href="#-quick-start">Quick Start</a> •
  <a href="#-repository-layout">Structure</a>
</p>

</div>

---

## ✨ Why This Library?

Most beginner data-structure code only works for `int`. This library takes it a step further by combining **C++ Templates (`template <class T>`)**, **Object-Oriented Encapsulation**, and **manual heap memory management (`new` / `delete`)** so a single clean implementation powers *any* data type—`int`, `double`, `char`, `string`, or custom objects—with **zero reliance on `std::list`, `std::stack`, or `std::queue`**.

| Feature | What It Means For You |
| :--- | :--- |
| 🧩 **100% Generic (`template <class T>`)** | Write once, store anything (`int`, `float`, `char`, `std::string`, structs). |
| 🔒 **Encapsulated OOP Design** | Internal pointers (`first`, `last`) and node counters (`iCount`) stay `private`. |
| ⚡ **Raw Pointer & Heap Mastery** | Explicit `new` / `delete` management with constructor initialization to `nullptr`. |
| ♻️ **Shared Node Architecture** | Just 2 reusable node structs (`Snode<T>` and `Dnode<T>`) power all 6 structures. |
| 🛡️ **Safe Boundary Handling** | Guards against empty lists, single-node deletes, and out-of-range positions. |

---

## 🧱 Core Architecture: Two Reusable Nodes

Every data structure in this library is built on top of two lightweight, self-referential generic node templates:

```mermaid
flowchart LR
    subgraph S["Snode&lt;T&gt; — Used by SinglyLLL, SinglyCLL, Stack, Queue"]
        direction LR
        SD["<b>T data</b>"] --- SN["<b>next *</b>"]
    end

    subgraph D["Dnode&lt;T&gt; — Used by DoublyLLL, DoublyCLL"]
        direction LR
        DP["<b>prev *</b>"] --- DD["<b>T data</b>"] --- DN["<b>next *</b>"]
    end
```

<details>
<summary><strong>👀 Click to peek at the C++ node definitions</strong></summary>

```cpp
// Singly Node (1 link)
template <class T>
struct Snode
{
    T data;
    struct Snode<T> *next;
};

// Doubly Node (2 links)
template <class T>
struct Dnode
{
    T data;
    struct Dnode<T> *next;
    struct Dnode<T> *prev;
};
```

</details>

---

## 🗺️ The 6 Data Structures: Visual Guide

> 💡 **GitHub renders every diagram below natively as a crisp, scalable vector graphic.**

### 1. Singly Linear Linked List (`SinglyLLL`)
> **One-way chain** — Each node points forward to the next; the last node terminates at `nullptr`.

```mermaid
flowchart LR
    H(("first")) --> A["11 | ●"] --> B["21 | ●"] --> C["51 | ●"] --> N["nullptr"]
    style H fill:#1f6feb,stroke:#58a6ff,color:#fff
    style N fill:#30363d,stroke:#8b949e,color:#c9d1d9
```

* **🌍 Real-Life Analogy:** **A Treasure Hunt** — Every clue only points you to the *next* clue. You start at clue #1 and follow the chain forward until you reach the end.
* **Best For:** Dynamic sequences where you frequently insert/remove at the front and only need forward traversal.

---

### 2. Singly Circular Linked List (`SinglyCLL`)
> **Closed one-way loop** — The `last` node's `next` pointer wraps back around to `first`.

```mermaid
flowchart LR
    H(("first")) --> A["11 | ●"] --> B["21 | ●"] --> C["51 | ●"] --> A
    T(("last")) --> C
    style H fill:#1f6feb,stroke:#58a6ff,color:#fff
    style T fill:#8957e5,stroke:#d2a8ff,color:#fff
```

* **🌍 Real-Life Analogy:** **A Repeat-One-Way Music Playlist** — When the final track ends, playback seamlessly jumps straight back to track #1.
* **Best For:** Round-robin CPU scheduling, turn-based multiplayer loops, and continuous buffers.

---

### 3. Doubly Linear Linked List (`DoublyLLL`)
> **Two-way chain** — Every node tracks both its `prev` and `next` neighbors.

```mermaid
flowchart LR
    N1["nullptr"] <--> A["● | 11 | ●"] <--> B["● | 21 | ●"] <--> C["● | 51 | ●"] <--> N2["nullptr"]
    style N1 fill:#30363d,stroke:#8b949e,color:#c9d1d9
    style N2 fill:#30363d,stroke:#8b949e,color:#c9d1d9
```

* **🌍 Real-Life Analogy:** **Web Browser History** — Hit **Back** (`prev`) to return to the previous page, or **Forward** (`next`) to step ahead, stopping at the ends.
* **Best For:** Undo/redo history, text editor navigation, and bidirectional traversal.

---

### 4. Doubly Circular Linked List (`DoublyCLL`)
> **Bidirectional ring** — `last->next` connects to `first`, and `first->prev` connects to `last`.

```mermaid
flowchart LR
    A["● | 11 | ●"] <--> B["● | 21 | ●"] <--> C["● | 51 | ●"] <--> A
    style A fill:#238636,stroke:#3fb950,color:#fff
    style B fill:#1f6feb,stroke:#58a6ff,color:#fff
    style C fill:#8957e5,stroke:#d2a8ff,color:#fff
```

* **🌍 Real-Life Analogy:** **Photo Carousel / App Switcher** — Swipe right from the last item to wrap to the first, or swipe left from the first item to wrap to the last.
* **Best For:** Circular carousels, LRU caches, and $O(1)$ insertion/deletion at both ends.

---

### 5. Stack (`Stack`)
> **LIFO (Last In, First Out)** — Both `push` and `pop` happen exclusively at the top (`first`).

```mermaid
flowchart TB
    Top(("Top / first")) --> A["51   ← push() / pop()"]
    A --> B["21"]
    B --> C["11"]
    C --> N["nullptr"]
    style Top fill:#da3633,stroke:#f85149,color:#fff
    style N fill:#30363d,stroke:#8b949e,color:#c9d1d9
```

* **🌍 Real-Life Analogy:** **A Stack of Plates / Undo (`Ctrl+Z`)** — The last plate you place on top is always the first one you lift off.
* **Best For:** Expression evaluation, backtracking, function call frames, and Undo history.

---

### 6. Queue (`Queue`)
> **FIFO (First In, First Out)** — New elements enter at the rear (`Enqueue`) and exit from the front (`Dequeue`).

```mermaid
flowchart LR
    Out["Dequeue() ◀"] --- A["11"] --> B["21"] --> C["51"] --- In["◀ Enqueue()"]
    style Out fill:#d29922,stroke:#e3b341,color:#000
    style In fill:#238636,stroke:#3fb950,color:#fff
```

* **🌍 Real-Life Analogy:** **A Ticket Counter Line** — First person to arrive gets served first; newcomers line up at the back.
* **Best For:** Printer job queues, task scheduling, BFS traversal, and buffering streams.

---

## ⏱️ Time Complexity Matrix

| Data Structure | `InsertFirst` / `push` | `InsertLast` / `Enqueue` | `DeleteFirst` / `pop` / `Dequeue` | `DeleteLast` | `InsertAtPos` / `DeleteAtPos` | `Count` |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`SinglyLLL`** | $O(1)$ | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **`SinglyCLL`** | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)$ | $O(n)$ | $O(1)$ |
| **`DoublyLLL`** | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)^*$ | $O(n)$ | $O(1)$ |
| **`DoublyCLL`** | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)$ | $O(1)$ |
| **`Stack`** | $O(1)$ | — | $O(1)$ | — | — | $O(1)$ |
| **`Queue`** | — | $O(n)^*$ | $O(1)$ | — | — | $O(1)$ |

<sub><sup>$^*$ Can be optimized to $O(1)$ by stepping directly via `last = last->prev` in `DoublyLLL` and tracking a `last` (rear) pointer in `Queue`.</sup></sub>

---

## 📁 Repository Layout

```text
generalized-data-structures/
├── README.md
├── Generalized_Data_Structure_Library.cpp   # Merged library (all 6 DS in one file)
└── generic/                                 # Standalone generic implementations
    ├── singly_linear_ll.cpp
    ├── singly_circular_ll.cpp
    ├── doubly_linear_ll.cpp
    ├── doubly_circular_ll.cpp
    ├── stack.cpp
    └── queue.cpp
```

---

## 🚀 Quick Start

### 1️⃣ Clone & Compile
```bash
git clone https://github.com/<your-username>/generalized-data-structures.git
cd generalized-data-structures

g++ Generalized_Data_Structure_Library.cpp -o ds_library
./ds_library
```

### 2️⃣ Use Any Data Type You Want
```cpp
int main()
{
    SinglyCLL<int>    numbers;   // Integers
    DoublyLLL<char>   letters;   // Characters
    Stack<double>     prices;    // Floating-point numbers
    Queue<string>     tasks;     // Strings

    numbers.InsertFirst(51);
    numbers.InsertFirst(21);
    numbers.InsertFirst(11);
    numbers.Display();           // | 11 |->| 21 |->| 51 |->

    return EXIT_SUCCESS;
}
```

---

## 🛠️ Known Quick Fix (Before Compiling `Queue`)

In `Generalized_Data_Structure_Library1_3.cpp`, the `Queue` methods (`Enqueue`, `Dequeue`, `Display`) reference `->Data` (capital **D**), while the shared `Snode<T>` struct declares `data` (lowercase **d**). Change those 3 references to `->data` and the entire library compiles cleanly.

---

<div align="center">

### ⭐ Found this helpful?
If this library helped you understand pointers, templates, or data structures, drop a **star** on the repo!

<sub>Built with C++ Templates &amp; Raw Pointers • Zero STL Containers</sub>

</div>