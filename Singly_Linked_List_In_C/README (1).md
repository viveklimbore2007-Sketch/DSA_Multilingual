# Singly Linear Linked List in C

A step-by-step implementation of a **Singly Linear Linked List (SLL)** in C. This program demonstrates how to create, insert, delete, display, and count nodes using dynamic memory allocation and pointers.

---

## 1. What is a Singly Linear Linked List?

A singly linear linked list is a linear data structure made up of nodes. Each node contains:

1. `data` – stores the value.
2. `next` – stores the address of the next node.

The first node is accessed through a pointer called `head` (named `first` in the functions below). The last node points to `NULL`, indicating the end of the list.

### Node structure

```c
typedef struct node
{
    int data;
    struct node *next;
} NODE, *PNODE, **PPNODE;
```

### Visual representation

```mermaid
flowchart LR
    H["head"] --> N1["data: 11<br/>next"]
    N1 --> N2["data: 21<br/>next"]
    N2 --> N3["data: 51<br/>next"]
    N3 --> NIL["NULL"]
```

Each node is allocated dynamically using `malloc()` and released using `free()` when deleted.

---

## 2. Understanding the pointer types

| Type | Meaning |
|---|---|
| `NODE` | Alias for `struct node` |
| `PNODE` | Pointer to a node |
| `PPNODE` | Pointer to a pointer to a node |

The `head` pointer stores the address of the first node. Functions that may change which node is first receive its address using `&head`. That is why insertion and deletion functions use `PPNODE`.

For example:

```c
PNODE head = NULL;
InsertFirst(&head, 11);
```

`&head` allows `InsertFirst` to update the original `head` pointer.

---

## 3. Complete program flow

The `main()` function performs operations in this order:

```mermaid
flowchart TD
    A([Start]) --> B["head = NULL"]
    B --> C["InsertFirst: 51, 21, 11"]
    C --> D["Display and Count"]
    D --> E["InsertLast: 101, 111, 121"]
    E --> F["Display and Count"]
    F --> G["InsertAtPos: insert 105 at position 5"]
    G --> H["Display and Count"]
    H --> I["DeleteAtPos: delete position 5"]
    I --> J["Display and Count"]
    J --> K([End])
```

### Step-by-step list changes

**Initially:** `head = NULL` (empty list).

**After three `InsertFirst` calls:**

```text
InsertFirst(&head, 51)
InsertFirst(&head, 21)
InsertFirst(&head, 11)

head -> 11 -> 21 -> 51 -> NULL
```

**After three `InsertLast` calls:**

```text
InsertLast(&head, 101)
InsertLast(&head, 111)
InsertLast(&head, 121)

head -> 11 -> 21 -> 51 -> 101 -> 111 -> 121 -> NULL
```

**After `InsertAtPos(&head, 105, 5)`:**

```text
head -> 11 -> 21 -> 51 -> 101 -> 105 -> 111 -> 121 -> NULL
```

**After `DeleteAtPos(&head, 5)`:**

```text
head -> 11 -> 21 -> 51 -> 101 -> 111 -> 121 -> NULL
```

---

## 4. Operations implemented

### 4.1 InsertFirst

**Purpose:** Add a new node at the beginning of the list.

**How it works:**
1. Allocate memory for a new node using `malloc()`.
2. Store the given value in `newn->data`.
3. Set `newn->next` to `NULL`.
4. If the list is empty, make the new node the first node.
5. Otherwise, connect the new node to the current first node and update `head`.

```mermaid
flowchart TD
    A["Create new node"] --> B["Store data"]
    B --> C{"Is head NULL?"}
    C -- Yes --> D["head = new node"]
    C -- No --> E["new node -> next = head"]
    E --> F["head = new node"]
    D --> G([Done])
    F --> G
```

Example:

```text
Before: head -> 20 -> 30 -> NULL
InsertFirst(10)
After:  head -> 10 -> 20 -> 30 -> NULL
```

### 4.2 InsertLast

**Purpose:** Add a new node at the end of the list.

**How it works:**
1. Allocate and initialize a new node.
2. If the list is empty, make it the first node.
3. Otherwise, start from the first node using `temp`.
4. Move `temp` until `temp->next == NULL`.
5. Connect the last node to the new node.

```text
Before: head -> 10 -> 20 -> NULL
InsertLast(30)
After:  head -> 10 -> 20 -> 30 -> NULL
```

### 4.3 DeleteFirst

**Purpose:** Delete the first node.

The function handles three situations:

- **Empty list:** Return without changing anything.
- **One node:** Free that node and set `head = NULL`.
- **More than one node:** Keep the old first node in `temp`, move `head` to the second node, and free the old first node.

```mermaid
flowchart TD
    A["DeleteFirst"] --> B{"Is list empty?"}
    B -- Yes --> C["Return"]
    B -- No --> D{"Only one node?"}
    D -- Yes --> E["Free head; head = NULL"]
    D -- No --> F["temp = head"]
    F --> G["head = head -> next"]
    G --> H["free(temp)"]
    C --> I([Done])
    E --> I
    H --> I
```

### 4.4 DeleteLast

**Purpose:** Delete the last node.

**How it works:**
1. If the list is empty, return.
2. If there is only one node, free it and set `head = NULL`.
3. Otherwise, traverse until `temp` reaches the second-last node.
4. Free the last node.
5. Set `temp->next = NULL`.

The loop condition is:

```c
while(temp->next->next != NULL)
{
    temp = temp->next;
}
```

This stops `temp` at the second-last node.

### 4.5 Display

**Purpose:** Print every node's data.

The function starts from the first node and follows `next` until it reaches `NULL`.

```c
while(first != NULL)
{
    printf("| %d | -> ", first->data);
    first = first->next;
}
printf("NULL\n");
```

Example output:

```text
Elements of the linked list are :
| 11 | -> | 21 | -> | 51 | -> NULL
```

### 4.6 Count

**Purpose:** Return the total number of nodes.

**How it works:**
1. Initialize `iCount = 0`.
2. Traverse the list.
3. Increase `iCount` once for each node.
4. Return `iCount` after reaching `NULL`.

```c
int iCount = 0;

while(first != NULL)
{
    iCount++;
    first = first->next;
}
return iCount;
```

`iCount` is a local counter. It is created each time `Count()` is called and does not permanently store the list size.

### 4.7 InsertAtPos

**Purpose:** Insert a new node at a specified position. Positions are **1-based**.

**How it works:**
1. Find the current list size by calling `Count(*first)`.
2. Validate that `iPos` is between `1` and `iSize + 1`.
3. If position is `1`, call `InsertFirst`.
4. If position is `iSize + 1`, call `InsertLast`.
5. Otherwise, move `temp` to the node immediately before the required position.
6. Link the new node into the list.

The important link changes are:

```c
newn->next = temp->next;
temp->next = newn;
```

Example:

```text
Before: 10 -> 20 -> 30 -> 40 -> NULL
InsertAtPos(25, 3)
After:  10 -> 20 -> 25 -> 30 -> 40 -> NULL
```

### 4.8 DeleteAtPos

**Purpose:** Delete the node at a specified 1-based position.

**How it works:**
1. Get the current size using `Count(*first)`.
2. Validate that the position is between `1` and `iSize`.
3. If position is `1`, call `DeleteFirst`.
4. If position is the last position, call `DeleteLast`.
5. Otherwise, move `temp` to the node before the target.
6. Store the target node in `target`.
7. Bypass the target node and free its memory.

Important statements:

```c
target = temp->next;
temp->next = temp->next->next;
free(target);
```

Example:

```text
Before: 10 -> 20 -> 30 -> 40 -> NULL
DeleteAtPos(3)
After:  10 -> 20 -> 40 -> NULL
```

---

## 5. Expected output from the supplied `main()`

The program calls `Display()` and `Count()` after each stage. Its expected output is:

```text
Elements of the linked list are :
| 11 | -> | 21 | -> | 51 | -> NULL
Number of nodes are : 3

Elements of the linked list are :
| 11 | -> | 21 | -> | 51 | -> | 101 | -> | 111 | -> | 121 | -> NULL
Number of nodes are : 6

Elements of the linked list are :
| 11 | -> | 21 | -> | 51 | -> | 101 | -> | 105 | -> | 111 | -> | 121 | -> NULL
Number of nodes are : 7

Elements of the linked list are :
| 11 | -> | 21 | -> | 51 | -> | 101 | -> | 111 | -> | 121 | -> NULL
Number of nodes are : 6
```

---

## 6. Time complexity

Let `n` be the number of nodes in the list.

| Operation | Time complexity | Reason |
|---|---:|---|
| `InsertFirst` | O(1) | Updates the first pointer directly |
| `InsertLast` | O(n) | Traverses to the last node |
| `DeleteFirst` | O(1) | Removes the first node directly |
| `DeleteLast` | O(n) | Traverses to the second-last node |
| `Display` | O(n) | Visits every node |
| `Count` | O(n) | Visits every node |
| `InsertAtPos` | O(n) | Counts and may traverse to the position |
| `DeleteAtPos` | O(n) | Counts and may traverse to the position |

---

## 7. Important concepts practised

- Structures and self-referential structures
- `typedef` and pointer type aliases
- Pointers and pointer-to-pointer (`PPNODE`)
- Dynamic memory allocation with `malloc()`
- Releasing allocated memory with `free()`
- Traversing a linked list
- Inserting and deleting nodes
- Handling empty lists and single-node lists
- Validating positions
- Returning values from functions

---

## 8. How to compile and run

Using GCC:

```bash
gcc Singly_Linked_List.c -o Singly_Linked_List
./Singly_Linked_List
```

On Windows with MinGW:

```bash
gcc Singly_Linked_List.c -o Singly_Linked_List.exe
Singly_Linked_List.exe
```

---

## 9. Learning outcome

By completing this implementation, I practised how a singly linear linked list works internally and how its links are updated during insertion and deletion. The program also demonstrates why pointer-to-pointer parameters are useful when a function needs to modify the original head pointer.

---

**Note:** This README documents the implementation in the supplied `Singly_Linked_List.c` file. It describes the eight operations implemented in that source file.
