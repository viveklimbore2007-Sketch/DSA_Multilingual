# 🚂 Doubly Linked List in C: The Two-Way Train

> Every coach knows who is **ahead** of it and who is **behind** it.

![Structure of a doubly linked list](images/structure.svg)

## 📚 Contents
[The idea](#-the-idea) · [The node](#-the-node) · [Functions](#-function-tour) · [Walkthrough](#-walkthrough-of-main) · [Run it](#-run-it) · [Examples](#-try-your-own) · [Complexity](#-complexity) · [Improvements](#-things-to-improve)

## 💡 The idea
A linked list is a chain of **nodes** scattered in memory, joined by pointers. In a *doubly* linked list each node points both ways. The first node's `prev` and the last node's `next` are `NULL`.

## 🧱 The node
```c
typedef struct node
{
    int data;            // the value
    struct node *next;   // node ahead
    struct node *prev;   // node behind
}NODE, *PNODE, **PPNODE;
```

| Name | Means | Used for |
|---|---|---|
| `NODE` | `struct node` | `sizeof(NODE)` |
| `PNODE` | `struct node *` | `head`, `temp`, `newn` |
| `PPNODE` | `struct node **` | functions that may change `head` |

**Why a double pointer?** C passes copies. To make `head` itself point somewhere new, a function needs the *address* of `head`, so we call `InsertFirst(&head, 51)`. `Display` and `Count` only read, so they take `PNODE`.

`#pragma pack(1)` removes padding between members. On a typical 64-bit system a node is 20 bytes instead of 24.

The `// $` comments in the source mark the lines that handle `prev`.

## 🛠 Function tour

### ➕ InsertFirst
![InsertFirst](images/insert_first.svg)

Create a node. If the list is empty, it becomes the head. Otherwise:
```c
newn->next = *first;        // new node looks forward to old head
(*first)->prev = newn;      // old head looks back to new node
*first = newn;              // head moves
```

### ➕ InsertLast
![InsertLast](images/insert_last.svg)

Walk to the last node, then link both directions.
```c
while(temp->next != NULL) temp = temp->next;
temp->next = newn;
newn->prev = temp;
```

### 🎯 InsertAtPos
![InsertAtPos](images/insert_pos.svg)

Positions start at **1**. Valid range is `1` to `size + 1`. The two ends reuse `InsertFirst` and `InsertLast`. For the middle, stop at the node *before* the position:
```c
newn->next = temp->next;       // 1. new -> right neighbour
temp->next->prev = newn;       // 2. right neighbour -> back to new
temp->next = newn;             // 3. left neighbour -> new
newn->prev = temp;             // 4. new -> back to left neighbour
```
⚠️ Order matters: if step 3 ran first, you would lose the address of the right neighbour.

### ➖ DeleteFirst
![DeleteFirst](images/delete_first.svg)

Empty list: do nothing. One node: free it and set head to `NULL`. Otherwise move head forward, set the new head's `prev` to `NULL`, and free the old one.

### ➖ DeleteLast
![DeleteLast](images/delete_last.svg)

Same two special cases. Otherwise stop at the **second last** node (`temp->next->next == NULL`), free the node after it, and set `temp->next = NULL`.

### 🎯 DeleteAtPos
![DeleteAtPos](images/delete_pos.svg)

Valid range is `1` to `size`. The ends reuse `DeleteFirst` and `DeleteLast`. For the middle:
```c
target = temp->next;
temp->next = target->next;    // skip over target
temp->next->prev = temp;      // link back
free(target);
```
(Your code writes `temp->next->next`, which does the same thing.)

### 👀 Display and 🔢 Count
Both walk forward until `NULL`. `Display` prints each value; `Count` adds one per node.

## 🎬 Walkthrough of main

| Step | Call | List afterwards | Count |
|---|---|---|---|
| 1 | `InsertFirst` 51, 21, 11 | 11, 21, 51 | 3 |
| 2 | `InsertLast` 101, 111 | 11, 21, 51, 101, 111 | 5 |
| 3 | `InsertAtPos(&head,105,5)` | 11, 21, 51, 101, **105**, 111 | 6 |
| 4 | `DeleteAtPos(&head,5)` | 11, 21, 51, 101, 111 | 5 |

## ▶️ Run it
```bash
gcc Doubly_Linked_List_Using_C.c -o dll
./dll
```
Output:
```text
Elements of the Linked List are : 
NULL <=> | 11 | <=> | 21 | <=> | 51 | <=> NULL
Number of nodes are : 3
Elements of the Linked List are : 
NULL <=> | 11 | <=> | 21 | <=> | 51 | <=> | 101 | <=> | 111 | <=> NULL
Number of nodes are : 5
Elements of the Linked List are : 
NULL <=> | 11 | <=> | 21 | <=> | 51 | <=> | 101 | <=> | 105 | <=> | 111 | <=> NULL
Number of nodes are : 6
Elements of the Linked List are : 
NULL <=> | 11 | <=> | 21 | <=> | 51 | <=> | 101 | <=> | 111 | <=> NULL
Number of nodes are : 5
```

## 🧪 Try your own
Replace the body of `main` with:
```c
PNODE head = NULL;
DeleteFirst(&head);            // empty list: safely does nothing
InsertAtPos(&head,10,5);       // Invalid position
InsertAtPos(&head,10,1);       // 10
InsertAtPos(&head,30,2);       // 10, 30
InsertAtPos(&head,20,2);       // 10, 20, 30
Display(head);
DeleteAtPos(&head,2);          // 10, 30
Display(head);
DeleteLast(&head);             // 10
DeleteFirst(&head);            // empty
Display(head);
return 0;
```
Output:
```text
Invalid position
Elements of the Linked List are : 
NULL <=> | 10 | <=> | 20 | <=> | 30 | <=> NULL
Elements of the Linked List are : 
NULL <=> | 10 | <=> | 30 | <=> NULL
Elements of the Linked List are : 
NULL <=> NULL
```

## ⏱ Complexity
| Operation | Time |
|---|---|
| `InsertFirst`, `DeleteFirst` | O(1) |
| `InsertLast`, `DeleteLast` | O(n) |
| `InsertAtPos`, `DeleteAtPos`, `Count`, `Display` | O(n) |

Each node uses O(1) space, so the list uses O(n). A `tail` pointer would make insertion and deletion at the end O(1).

## 🔧 Things to improve
1. **Memory leak:** `main` ends with 5 nodes still allocated. The OS reclaims them at exit, but it is good practice to free them:
   ```c
   while(head != NULL) DeleteFirst(&head);
   ```
2. **Check `malloc`:** it can return `NULL`. In each insert function add `if(newn == NULL) return;`.
3. **Drop `#pragma pack(1)`** unless you need it: it can leave pointers misaligned, which is slower or faults on some processors.
