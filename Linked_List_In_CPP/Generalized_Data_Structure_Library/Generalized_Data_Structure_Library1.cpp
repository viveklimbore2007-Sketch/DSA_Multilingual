#include<iostream>
using namespace std;

//======================================================================================================================//
//================================== Node of Singly Linear and Singly Circular lists ===================================//
//======================================================================================================================//

template <class T>
struct Snode
{
    T data;
    struct Snode<T> *next;
};

//======================================================================================================================//
//==================================== START: Singly Linear Linked List (SinglyLLL) ====================================//
//======================================================================================================================//

template <class T>
class SinglyLLL
{
    private:
        struct Snode<T> * first;
        int iCount;
    
    public:
        SinglyLLL();
        void InsertFirst(T No);
        void InsertLast(T No);
        void DeleteFirst();
        void DeleteLast();
        void Display();
        int Count();
        void InsertAtPos(T No, int pos);
        void DeleteAtPos(int pos);
};

//--------------------------------------------------------------------------
// Singly Linear list : Constructor starts here
// Runs automatically when an object is created. Sets up an empty list.
//--------------------------------------------------------------------------
template <class T>
SinglyLLL<T>::SinglyLLL()
{
    cout<<"Inside constructor of SinglyLLL\n";

    first = nullptr;
    iCount = 0;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::InsertFirst(T No)
{
    struct Snode<T> * newn = nullptr;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = nullptr;

    newn->next = first;
    first = newn;

    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::InsertLast(T No)
{
    struct Snode<T> * newn = nullptr;
    struct Snode<T> * temp = nullptr;

    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = nullptr;

    // Case: list is empty
    if(first == nullptr)
    {
        first = newn;
    }
    else
    {
        temp = first;

        // Move temp to the last node
        while(temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newn;
    }

    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::DeleteFirst()
{
    struct Snode<T> * temp = nullptr;

    // Case: list is empty
    if(first == nullptr)
    {
        return;
    }
    // Case: list has only one node
    else if(first->next == nullptr)
    {
        delete first;

        first = nullptr;
    }
    else
    {
        temp = first;
        first = first->next;

        delete temp;
    }

    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::DeleteLast()
{
    struct Snode<T> * temp = nullptr;

    // Case: list is empty
    if(first == nullptr)
    {
        return;
    }
    // Case: list has only one node
    else if(first->next == nullptr)
    {
        delete first;

        first = nullptr;
    }
    else
    {
        temp = first;

        // Move temp to the second last node
        while(temp->next->next != nullptr)
        {
            temp = temp->next;
        }

        delete temp->next;
        temp->next = nullptr;
    }

    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Singly Linear list : Display starts here
// Prints the data of every node from first to last.
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::Display()
{
    // Case: list is empty
    if(first == nullptr)
    {
        return;
    }

    struct Snode<T> * temp = first;

    // Visit every node until nullptr
    while(temp != nullptr)
    {
        cout<<"| "<< temp->data << " | -> ";
        temp = temp->next;
    }

    cout<<"nullptr\n";
}

//--------------------------------------------------------------------------
// Singly Linear list : Count starts here
// Returns the number of nodes in the list.
//--------------------------------------------------------------------------
template <class T>
int SinglyLLL<T>::Count()
{
    return iCount;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::InsertAtPos(T No, int pos)
{
    struct Snode<T> * newn = nullptr;
    struct Snode<T> * temp = nullptr;

    int i = 0;

    // Check that the position is valid
    if(pos < 1 || pos > iCount + 1)
    {
        cout<< "Invalid position.\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(pos == iCount+1)
    {
        InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Snode<T>;

        newn->data = No;
        newn->next = nullptr;

        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < pos - 1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        // One node added
        iCount++;
    }
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyLLL<T>::DeleteAtPos(int pos)
{
    int i = 0;

    struct Snode<T> * temp = nullptr;
    struct Snode<T> * target = nullptr;

    // Case: list is empty
    if(first == nullptr)
    {
        return;
    }
    
    // Check that the position is valid
    if(pos < 1 || pos > iCount)
    {
        cout<<"Invalid position.\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(pos == iCount)
    {
        DeleteLast();
    }
    else
    {
        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < pos-1; i++)
        {
            temp = temp->next;
        }

        // Remember the node which we want to delete
        target = temp->next;
        
        temp->next = temp->next->next;
        delete target;

        // One node removed
        iCount--;
    }
}

//======================================================================================================================//
//=================================== START: Singly Circular Linked List (SinglyCLL) ===================================//
//======================================================================================================================//

template <class T>
class SinglyCLL
{
    private:
        struct Snode<T> *first;
        struct Snode<T> *last;
        int iCount;

    public:
        SinglyCLL();
        void InsertFirst(T No);
        void InsertLast(T No);
        void InsertAtPos(T No, int Pos);
        void DeleteFirst();
        void DeleteLast();
        void DeleteAtPos(int pos);
        void Display();
        int Count();
};

//--------------------------------------------------------------------------
// Singly Circular list : Constructor starts here
// Runs automatically when an object is created. Sets up an empty list.
//--------------------------------------------------------------------------
template <class T>
SinglyCLL<T> :: SinglyCLL()
{
    iCount = 0;
    first = nullptr;
    last = nullptr;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertFirst(T No)
{
    struct Snode<T> * newn = nullptr;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = nullptr;

    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        first = newn;
        last = newn;
    }
    else
    {
        newn->next = first;
        first = newn;
    }
    // Keep the list circular: last points to first
    last->next = first;
    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertLast(T No)
{
    struct Snode<T> * newn = nullptr;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = nullptr;

    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        first = newn;
        last = newn;
    }
    else
    {
        last->next = newn;
        last = newn;
    }
    // Keep the list circular: last points to first
    last->next = first;
    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertAtPos(T No, int Pos)
{
    struct Snode<T> *newn = nullptr;
    struct Snode<T> *temp = nullptr;
    int i = 0;

    // Check that the position is valid
    if((Pos <= 0)||(Pos > iCount+1))
    {
        cout<<"Invalid Position\n";
        return;
    }

    // First position: reuse the First function
    if(Pos == 1)
    {
        InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(Pos == iCount+1)
    {
        InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Snode<T>;

        newn->data = No;
        newn->next = nullptr;

        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < Pos - 1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        // One node added
        iCount++;
    }
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteFirst()
{
    struct Snode<T> *temp = nullptr;

    // Case: list is empty
    if((first == nullptr) && (last == nullptr))
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        temp = first;
        first = first->next;
        // Keep the list circular: last points to first
        last->next = first;

        delete temp;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteLast()
{
    struct Snode<T> *temp = nullptr;

    // Case: list is empty
    if((first == nullptr) && (last == nullptr))
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        temp = first;

        // Move temp to the second last node
        while(temp->next != last)
        {
            temp = temp->next;
        }

        delete temp -> next;
        last = temp;
        // Keep the list circular: last points to first
        last->next = first;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteAtPos(int Pos)
{
    int i = 0;
    struct Snode<T> *temp = nullptr;
    struct Snode<T> *target = nullptr;

    // Check that the position is valid
    if((Pos <= 0)||(Pos > iCount))
    {
        cout<<"Invalid Position\n";
        return;
    }

    // First position: reuse the First function
    if(Pos == 1)
    {
        DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(Pos == iCount)
    {
        DeleteLast();
    }
    else
    {
        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < Pos - 1; i++)
        {
            temp = temp->next;
        }

        // Remember the node which we want to delete
        target = temp->next;

        temp->next = temp->next->next;

        delete target;

        // One node removed
        iCount--;
    }
}

//--------------------------------------------------------------------------
// Singly Circular list : Display starts here
// Prints the data of every node from first to last.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: Display()
{
    // Case: list is empty
    if(first == nullptr)
    {
        cout<<"List is empty\n";
        return;
    }

    struct Snode<T> *temp = nullptr;
    temp = first;

    // Go round the circle exactly once
    do
    {
        cout<<"| "<<temp->data<<" |->";
        temp = temp->next;
    } while (temp != last->next);
    cout<<"\n";
    
}

//--------------------------------------------------------------------------
// Singly Circular list : Count starts here
// Returns the number of nodes in the list.
//--------------------------------------------------------------------------
template <class T>
int SinglyCLL<T> :: Count()
{
    return iCount;
}

//======================================================================================================================//
//==================================================== START: Stack ====================================================//
//======================================================================================================================//

template <class T>
class Stack
{
    private:
        struct Snode<T> *first;
        int iCount;
    public:
        Stack();
        void push(T iNo);
        T pop();
        void Display();
        int Count();
};

//--------------------------------------------------------------------------
// Stack : Constructor created
// Runs automatically when object is created
//--------------------------------------------------------------------------

template <class T>
Stack<T> :: Stack()
{
    cout<<"Stack object gets created Successfully\n";
    
    first = nullptr;
    iCount = 0;
}

//--------------------------------------------------------------------------
// Stack : Push operation starts here
// Adds new element at the top of stack
//--------------------------------------------------------------------------

template <class T>
void Stack<T> :: push(T No)
{
    struct Snode<T> *newn = nullptr;

    newn = new Snode<T>;

    newn->data = No;
    newn->next = nullptr;

    newn->next = first;
    first = newn;

    iCount++;
}

//--------------------------------------------------------------------------
// Stack : Pop operation starts here
// Removes top element of stack and returns that value
//--------------------------------------------------------------------------

template <class T>
T Stack<T> :: pop()
{
    T iRet;
    struct Snode<T> *temp = nullptr;

    if(first == nullptr)
    {
        cout<<"Stack is empty\n";
        return T();
    }
    else
    {
        iRet = first->data;

        temp = first;
        first = first -> next;
        delete temp;

        iCount--;

        return iRet;
    }
}

//--------------------------------------------------------------------------
// Stack : Display operation starts here
// Displays all the elements present in stack
//--------------------------------------------------------------------------

template <class T>
void Stack<T> :: Display()
{
    struct Snode<T> * temp = nullptr;

    temp = first;

    while(temp != nullptr)
    {
        cout<<temp->data<<"\n";
        temp = temp->next;
    }

    cout<<endl;
}

//--------------------------------------------------------------------------
// Stack : Count operation starts here
// Counts the total number of elements presents in stack
//--------------------------------------------------------------------------

template <class T>
int Stack<T> :: Count()
{
    return iCount;
}

//======================================================================================================================//
//==================================================== START: Queue ====================================================//
//======================================================================================================================//

template<class T>
class Queue
{
    private:
        int iCount;
        struct Snode<T> *first;

    public:
        Queue();
        void Enqueue(T iNo);
        T Dequeue();
        void Display();
        int Count();
};

template<class T>
Queue<T> ::Queue()
{
    cout<<"Queue object gets created successfully\n";
    iCount = 0;
    first = nullptr;
}
template<class T>
void Queue<T> :: Enqueue(T iNo)
{
    struct Snode<T> *newn = nullptr;
    struct Snode<T> *temp = nullptr;

    newn = new struct Snode<T>;

    newn -> Data = iNo;
    newn -> next = nullptr;

    if(first == nullptr)
    {
        first = newn;
    }
    else
    {
        temp = first;

        while(temp -> next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newn;
    }

    iCount++;
}

template<class T>
T Queue<T> :: Dequeue()
{
    struct Snode<T> *temp = nullptr;
    T iRet = T();

    if(first == nullptr)
    {
        cout<<"Queue is Empty";
        return T();
    }

    else
    {
        iRet = first->Data;
        temp = first;
        first = first -> next;
        delete temp;

        iCount--;
        return iRet;
    }
}
template<class T>
void Queue<T> :: Display()
{
    struct Snode<T> *temp = nullptr;
    temp = first;

    while(temp != nullptr)
    {
        cout<<"| "<<temp->Data<<" | \n";
        temp = temp -> next;
    }

    cout<<"\n";
}

template<class T>
int Queue<T> :: Count()
{
    return iCount;
}

//======================================================================================================================//
//=============================== START: Node and Doubly Linear Linked List (DoublyLLL) ================================//
//======================================================================================================================//

template <class T>
struct Dnode
{
    T data;
    struct Dnode<T> *next;
    struct Dnode<T> *prev;
};

template <class T>
class DoublyLLL
{
    private:
        struct Dnode<T> * first;
        struct Dnode<T> * last;
        int iCount;

    public:
        DoublyLLL();
        void InsertFirst(T No);
        void InsertLast(T No);
        void DeleteFirst();
        void DeleteLast();
        void Display();
        int Count();
        void DeleteAtPos(int pos);
        void InsertAtPos(T No, int pos);
};

//--------------------------------------------------------------------------
// Doubly Linear list : Constructor starts here
// Runs automatically when an object is created. Sets up an empty list.
//--------------------------------------------------------------------------
template <class T>
DoublyLLL<T>::DoublyLLL()
{
    cout<<"Inside constructor of DoublyLLL\n";

    first = nullptr;
    last = nullptr;
    iCount = 0;
}

//--------------------------------------------------------------------------
// Doubly Linear list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::InsertFirst(T No)
{
    struct Dnode<T> * newn = nullptr;

    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = nullptr;
    newn->prev = nullptr;

    // Case: list is empty
    if(first == nullptr && last == nullptr)
    {
        first = newn;
        last = newn;

        
    }
    else
    {
        newn->next = first;
        first->prev = newn;

        first = newn;
    }

    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Doubly Linear list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::InsertLast(T No)
{
    struct Dnode<T> * newn = nullptr;

    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = nullptr;
    newn->prev = nullptr;

    // Case: list is empty
    if(first == nullptr && last == nullptr)
    {
        first = newn;
        last = newn;
    }
    else
    {
        last->next = newn;
        newn->prev = last;
        last = newn;
    }

    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Doubly Linear list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::DeleteFirst()
{
    // Case: list is empty
    if(first == nullptr && last == nullptr)
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;

        first = nullptr;
        last = nullptr;
    }
    else
    {
        first = first -> next;
        delete first->prev;

        first->prev = nullptr;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Doubly Linear list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::DeleteLast()
{
    struct Dnode<T> * temp = nullptr;

    // Case: list is empty
    if(first == nullptr && last == nullptr)
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;

        first = nullptr;
        last = nullptr;
    }
    else
    {
        temp = first;

        // Move temp to the second last node
        while(temp -> next != last)
        {
            temp = temp -> next;
        }

        delete last;
        last = temp;

        last->next = nullptr;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Doubly Linear list : Display starts here
// Prints the data of every node from first to last.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::Display()
{
    // Case: list is empty
    if(first == nullptr && last == nullptr)
    {
        return;
    }

    struct Dnode<T> * temp = first;

    cout<<"nullptr <=> ";

    // Visit every node until nullptr
    while (temp != nullptr)
    {
        cout<<"| "<<temp->data<<" | <=> ";
        temp = temp -> next;
    }
    
    cout<<"nullptr\n";
}

//--------------------------------------------------------------------------
// Doubly Linear list : Count starts here
// Returns the number of nodes in the list.
//--------------------------------------------------------------------------
template <class T>
int DoublyLLL<T>::Count()
{
    return iCount;
}

//--------------------------------------------------------------------------
// Doubly Linear list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::DeleteAtPos(int pos)
{
    struct Dnode<T> * temp = nullptr;
    struct Dnode<T> * target = nullptr;
    
    int i = 0;
    
    // Check that the position is valid
    if(pos < 1 || pos > iCount)
    {
        cout<<"Invalid position\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(pos == iCount)
    {
        DeleteLast();
    }
    else
    {
        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < pos-1; i++)
        {
            temp = temp -> next;
        }

        // Remember the node which we want to delete
        target = temp -> next;

        temp->next = target->next;
        temp->next->prev = temp;

        delete target;

        // One node removed
        iCount--;
    }
}

//--------------------------------------------------------------------------
// Doubly Linear list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::InsertAtPos(T No, int pos)
{
    struct Dnode<T> * temp = nullptr;
    struct Dnode<T> * newn = nullptr;

    int i = 0;

    // Check that the position is valid
    if(pos < 1 || pos > iCount+1)
    {
        cout<<"Invalid position\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(pos == iCount+1)
    {
        InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Dnode<T>;

        newn->data = No;
        newn->next = nullptr;
        newn->prev = nullptr;

        temp = first;

        // Move temp to the node just before the position
        for(i = 1; i < pos -1; i++)
        {
            temp = temp -> next;
        }

        newn->next = temp -> next;
        temp->next->prev = newn;

        temp->next = newn;
        newn->prev = temp;

        // One node added
        iCount++;
    }
}

//======================================================================================================================//
//=================================== START: Doubly Circular Linked List (DoublyCLL) ===================================//
//======================================================================================================================//

template <class T>
class DoublyCLL
{
    private:
        int iCount;
        struct Dnode<T> *first;
        struct Dnode<T> *last;

    public:
        DoublyCLL();
        void InsertFirst(T NO);
        void InsertLast(T NO);
        void InsertAtPos(T NO, int pos);
        void DeleteFirst();
        void DeleteLast();
        void DeleteAtPos(int pos);
        void Display();
        int Count();
};

//--------------------------------------------------------------------------
// Doubly Circular list : Constructor starts here
// Runs automatically when an object is created. Sets up an empty list.
//--------------------------------------------------------------------------
template <class T>
DoublyCLL<T> :: DoublyCLL()
{
    cout<<"Object created successfully\n";

    iCount = 0;
    first = nullptr;
    last = nullptr;
}

//--------------------------------------------------------------------------
// Doubly Circular list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyCLL<T> :: InsertFirst(T No)
{
    struct Dnode<T> *newn = nullptr;
    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = nullptr;
    newn->prev = nullptr;

    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        first = newn;
        last = newn;
    }
    else
    {
        newn->next = first;
        newn->prev = last;
        first->prev = newn;
        first = newn;

    }
    // Keep the list circular: last points to first
    last->next = first;
    // Backward circular link: first points to last
    first->prev = last; 
    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Doubly Circular list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyCLL<T> :: InsertLast(T No)
{
    struct Dnode<T> *newn = nullptr;
    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = nullptr;
    newn->prev = nullptr;

    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        first = newn;
        last = newn;
    }
    else
    {
        newn->prev = last;
        newn->next = first;
        last->next = newn;

        last = newn;
    }
    // Keep the list circular: last points to first
    last->next = first;
    // Backward circular link: first points to last
    first->prev = last; 
    // One node added
    iCount++;
}

//--------------------------------------------------------------------------
// Doubly Circular list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void DoublyCLL<T> :: InsertAtPos(T No, int pos)
{
    int i = 0;
    struct Dnode<T> *newn = nullptr;
    struct Dnode<T> *temp = nullptr;


    // Check that the position is valid
    if((pos <= 0)||(pos > iCount+1))
    {
        cout<<"Invalid Position\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(pos == iCount+1)
    {
        InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Dnode<T>;

        newn->data = No;
        newn->next = nullptr;
        newn->prev = nullptr;

        temp = this -> first;

        // Move temp to the node just before the position
        for(i = 1; i < pos-1; i++)
        {
            temp = temp -> next;
        }

        newn->next = temp -> next;
        newn->prev = temp;

        temp->next->prev = newn;
        temp->next = newn;

        // One node added
        iCount++;
    }
}

//--------------------------------------------------------------------------
// Doubly Circular list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template<class T>
void DoublyCLL<T> :: DeleteFirst()
{
    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        first = first->next;
        delete first->prev;

        // Backward circular link: first points to last
        first->prev = last;
        // Keep the list circular: last points to first
        last->next = first;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Doubly Circular list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template<class T>
void DoublyCLL<T> :: DeleteLast()
{
    // Case: list is empty
    if((first == nullptr)&&(last == nullptr))
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        last = last->prev;
        delete last->next;

        // Keep the list circular: last points to first
        last->next = first;
        // Backward circular link: first points to last
        first->prev = last;
    }
    // One node removed
    iCount--;
}

//--------------------------------------------------------------------------
// Doubly Circular list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template<class T>
void DoublyCLL<T> :: DeleteAtPos(int pos)
{
    int i = 0;
    struct Dnode<T> *target = nullptr;
    struct Dnode<T> *temp = nullptr;

    // Check that the position is valid
    if((pos <= 0)||(pos > iCount))
    {
        cout<<"Invalid Position\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(pos == iCount)
    {
        DeleteLast();
    }
    else
    {

        temp = this -> first;

        // Move temp to the node just before the position
        for(i = 1; i < pos-1; i++)
        {
            temp = temp -> next;
        }

        // Remember the node which we want to delete
        target = temp->next;

        temp -> next = temp->next->next;        //temp -> next = target->next;
        temp->next->prev = temp;

        delete target;

        // One node removed
        iCount--;
    }
}

//--------------------------------------------------------------------------
// Doubly Circular list : Display starts here
// Prints the data of every node from first to last.
//--------------------------------------------------------------------------
template <class T>
void DoublyCLL<T> :: Display()
{
    // Case: list is empty
    if((first == nullptr) && (last == nullptr))
    {
        return;
    }

    struct Dnode<T> *temp = nullptr;
    temp = first;

    // Go round the circle exactly once
    do
    {
        cout<<"| "<<temp->data<<" |<=>";
        temp = temp -> next;
    } while (temp != last->next);
    cout<<"\n";
}

//--------------------------------------------------------------------------
// Doubly Circular list : Count starts here
// Returns the number of nodes in the list.
//--------------------------------------------------------------------------
template <class T>
int DoublyCLL<T> :: Count()
{
    return iCount;
}

//--------------------------------------------------------------------------
// Program execution starts here (only SinglyCLL is tested below)
//--------------------------------------------------------------------------
int main()
{
    SinglyCLL<int> sobj;
    int iRet = 0;
    
    sobj.InsertFirst(51);
    sobj.InsertFirst(21);
    sobj.InsertFirst(11);

    sobj.Display();
    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    sobj.InsertLast(101);
    sobj.InsertLast(111);
    sobj.InsertLast(121);

    sobj.Display();
    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    sobj.InsertAtPos(105, 5);
    
    sobj.Display();
    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    return EXIT_SUCCESS;
}
