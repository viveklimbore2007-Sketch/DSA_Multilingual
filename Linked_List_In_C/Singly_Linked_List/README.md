# 🚂 Singly Linked List in C: The One-Way Train

> Each coach knows only the coach **ahead**. No looking back!

```text
  head
   |
   v
+----+---+    +----+---+    +----+---+
| 11 | o-+--->| 21 | o-+--->| 51 | o-+---> NULL
+----+---+    +----+---+    +----+---+
 data next
```

## 🧱 The node
```c
typedef struct node
{
    int data;            // the value
    struct node *next;   // address of the next node
}NODE, *PNODE, **PPNODE;
```
`NODE` is the structure, `PNODE` a pointer to it, and `PPNODE` a pointer to that pointer.

**Why `&head`?** Functions that may change `head` need its address. `Display` and `Count` only read, so they receive a copy. Moving that copy does not move your `head`.

## 🛠 Functions

### ➕ InsertFirst
```text
before:  head -> [21] -> [51] -> NULL
new:             [11]
after:   head -> [11] -> [21] -> [51] -> NULL
```
```c
newn->next = *first;   // 1. new node grabs the old head
*first = newn;         // 2. head moves to new node
```

### ➕ InsertLast
```text
[11] -> [21] -> [51] -> NULL
                 ^ temp stops here (temp->next == NULL)
[11] -> [21] -> [51] -> [101] -> NULL
```
If the list is empty, the new node becomes the head.

### 🎯 InsertAtPos
Valid positions: `1` to `size + 1`. The ends reuse `InsertFirst` and `InsertLast`. For the middle, walk to the node **before** the position:
```text
InsertAtPos(&head, 105, 5)

[11] -> [21] -> [51] -> [101] -> [111] -> [121]
                         temp

step 1:  newn->next = temp->next;     [105] -> [111]
step 2:  temp->next = newn;           [101] -> [105]

[11] -> [21] -> [51] -> [101] -> [105] -> [111] -> [121]
```
⚠️ Swap the two steps and `[105]` ends up pointing to itself, losing the rest of the list.

### ➖ DeleteFirst
```text
before:  head -> [11] -> [21] -> [51]
                  temp
after:   head ----------> [21] -> [51]      free(temp)
```

### ➖ DeleteLast
```text
[11] -> [21] -> [51] -> NULL
         temp    free this
[11] -> [21] -> NULL
```
`temp` stops at the second last node, where `temp->next->next == NULL`.

Both delete functions do nothing on an empty list, and set `head` to `NULL` when removing the only node.

### 🎯 DeleteAtPos
Valid positions: `1` to `size`.
```text
              temp    target
... [51] -> [101] -> [105] -> [111] ...
              |                 ^
              +-----------------+      then free(target)
```

### 👀 Display and 🔢 Count
Both walk from the first node until `NULL`.

## 🎬 Dry run: counting [11] -> [21] -> [51]
| `first` points to | `iCount` |
|---|---|
| 11 | 1 |
| 21 | 2 |
| 51 | 3 |
| `NULL` | loop ends, returns 3 |

## ▶️ Run it
```bash
gcc Singly_Linked_List_Using_C.c -o sll
./sll
```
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

## ⚔️ Singly vs Doubly
| | Singly | Doubly |
|---|---|---|
| Pointers per node | 1 | 2 |
| Directions | forward only | both |
| Memory | less | more |
| Links to update | fewer | more |

## ⏱ Complexity
`InsertFirst` and `DeleteFirst` are O(1). Everything else here is O(n).

## 🧠 Quiz yourself
<details><summary>1. Why does DeleteLast stop at the second last node?</summary>

That node's `next` must become `NULL`, and there is no `prev` pointer to get back to it.
</details>

<details><summary>2. What does InsertAtPos(&head, 5, 0) do?</summary>

Prints `Invalid position` and leaves the list unchanged.
</details>

<details><summary>3. What happens if you lose head?</summary>

You can no longer reach the nodes, so you cannot use or free them.
</details>
