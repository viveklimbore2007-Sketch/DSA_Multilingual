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
//==================================== START: Singly Linear Linked List (SignlyLLL) ====================================//
//======================================================================================================================//

template <class T>
class SignlyLLL
{
    private:
        struct Snode<T> * first;
        int iCount;
    
    public:
        SignlyLLL();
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
SignlyLLL<T>::SignlyLLL()
{
    cout<<"Inside constructor of SinglyLLL\n";

    this->first = NULL;
    this->iCount = 0;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::InsertFirst(T No)
{
    struct Snode<T> * newn = NULL;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = NULL;

    newn->next = this->first;
    this->first = newn;

    // One node added
    this->iCount++;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::InsertLast(T No)
{
    struct Snode<T> * newn = NULL;
    struct Snode<T> * temp = NULL;

    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = NULL;

    // Case: list is empty
    if(this->first == NULL)
    {
        this->first = newn;
    }
    else
    {
        temp = this->first;

        // Move temp to the second last node
        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newn;
    }

    // One node added
    this->iCount++;
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::DeleteFirst()
{
    struct Snode<T> * temp = NULL;

    // Case: list is empty
    if(this->first == NULL)
    {
        return;
    }
    // Case: list has only one node
    else if(this->first->next == NULL)
    {
        delete this->first;

        this->first = NULL;
    }
    else
    {
        temp = this->first;
        this->first = this->first->next;

        delete temp;
    }

    // One node removed
    this->iCount--;
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::DeleteLast()
{
    struct Snode<T> * temp = NULL;

    // Case: list is empty
    if(this->first == NULL)
    {
        return;
    }
    // Case: list has only one node
    else if(this->first->next == NULL)
    {
        delete this->first;

        this->first = NULL;
    }
    else
    {
        temp = this->first;

        // Move temp to the second last node
        while(temp->next->next != NULL)
        {
            temp = temp->next;
        }

        delete temp->next;
        temp->next = NULL;
    }

    // One node removed
    this->iCount--;
}

//--------------------------------------------------------------------------
// Singly Linear list : Display starts here
// Prints the data of every node from first to last.
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::Display()
{
    // Case: list is empty
    if(this->first == NULL)
    {
        return;
    }

    struct Snode<T> * temp = this->first;

    // Visit every node until NULL
    while(temp != NULL)
    {
        cout<<"| "<< temp->data << " | -> ";
        temp = temp->next;
    }

    cout<<"NULL\n";
}

//--------------------------------------------------------------------------
// Singly Linear list : Count starts here
// Returns the number of nodes in the list.
//--------------------------------------------------------------------------
template <class T>
int SignlyLLL<T>::Count()
{
    return iCount;
}

//--------------------------------------------------------------------------
// Singly Linear list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::InsertAtPos(T No, int pos)
{
    struct Snode<T> * newn = NULL;
    struct Snode<T> * temp = NULL;

    int i = 0;

    // Check that the position is valid
    if(pos < 1 || pos > this->iCount + 1)
    {
        cout<< "Invalid position.\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        this->InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(pos == this->iCount+1)
    {
        this->InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Snode<T>;

        newn->data = No;
        newn->next = NULL;

        temp = this->first;

        // Move temp to the node just before the position
        for(i = 1; i < pos - 1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        // One node added
        this->iCount++;
    }
}

//--------------------------------------------------------------------------
// Singly Linear list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SignlyLLL<T>::DeleteAtPos(int pos)
{
    int i = 0;

    struct Snode<T> * temp = NULL;
    struct Snode<T> * target = NULL;

    // Case: list is empty
    if(this->first == NULL)
    {
        return;
    }
    
    // Check that the position is valid
    if(pos < 1 || pos > this->iCount)
    {
        cout<<"Invalid position.\n";
        return;
    }

    // First position: reuse the First function
    if(pos == 1)
    {
        this->DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(pos == this->iCount)
    {
        DeleteLast();
    }
    else
    {
        temp = this->first;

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
        this->iCount--;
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
    this->iCount = 0;
    this->first = NULL;
    this->last = NULL;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertFirst(T No)
{
    struct Snode<T> * newn = NULL;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = NULL;

    // Case: list is empty
    if((this->first == NULL)&&(this->last == NULL))
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->next = this->first;
        this->first = newn;
    }
    // Keep the list circular: last points to first
    this->last->next = this->first;
    // One node added
    this->iCount++;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertLast starts here
// Adds a new node at the end of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertLast(T No)
{
    struct Snode<T> * newn = NULL;
    
    // Create a new node
    newn = new struct Snode<T>;

    newn->data = No;
    newn->next = NULL;

    // Case: list is empty
    if((this->first == NULL)&&(this->last == NULL))
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        this->last->next = newn;
        this->last = newn;
    }
    // Keep the list circular: last points to first
    this->last->next = this->first;
    // One node added
    this->iCount++;
}

//--------------------------------------------------------------------------
// Singly Circular list : InsertAtPos starts here
// Adds a new node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: InsertAtPos(T No, int Pos)
{
    struct Snode<T> *newn = NULL;
    struct Snode<T> *temp = NULL;
    int i = 0;

    // Check that the position is valid
    if((Pos <= 0)||(Pos > iCount+1))
    {
        cout<<"Invalid Position";
        return;
    }

    // First position: reuse the First function
    if(Pos == 1)
    {
        this->InsertFirst(No);
    }
    // Last position: reuse the Last function
    else if(Pos == iCount+1)
    {
        this->InsertLast(No);
    }
    else
    {
        // Create a new node
        newn = new struct Snode<T>;

        newn->data = No;
        newn->next = NULL;

        temp = this->first;

        // Move temp to the node just before the position
        for(i = 1; i < Pos - 1; i++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        // One node added
        this->iCount++;
    }
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteFirst starts here
// Removes the first node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteFirst()
{
    struct Snode<T> *temp = NULL;

    // Case: list is empty
    if((this->first == NULL) && (this->last == NULL))
    {
        return;
    }
    // Case: list has only one node
    else if(this->first == this->last)
    {
        delete this->first;
        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        temp = this->first;
        this->first = this->first->next;
        // Keep the list circular: last points to first
        this->last->next = this->first;

        delete temp;
    }
    // One node removed
    this->iCount--;
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteLast starts here
// Removes the last node of the list.
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteLast()
{
    struct Snode<T> *temp = NULL;

    // Case: list is empty
    if((this->first == NULL) && (this->last == NULL))
    {
        return;
    }
    // Case: list has only one node
    else if(this->first == this->last)
    {
        delete this->first;
        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        temp = this->first;

        // Move temp to the second last node
        while(temp->next != this->last)
        {
            temp = temp->next;
        }

        delete temp -> next;
        this->last = temp;
        // Keep the list circular: last points to first
        this->last->next = this->first;
    }
    // One node removed
    this->iCount--;
}

//--------------------------------------------------------------------------
// Singly Circular list : DeleteAtPos starts here
// Removes the node at the given position (counting starts from 1).
//--------------------------------------------------------------------------
template <class T>
void SinglyCLL<T> :: DeleteAtPos(int Pos)
{
    int i = 0;
    struct Snode<T> *temp = NULL;
    struct Snode<T> *target = NULL;

    // Check that the position is valid
    if((Pos <= 0)||(Pos > iCount))
    {
        cout<<"Invalid Position";
        return;
    }

    // First position: reuse the First function
    if(Pos == 1)
    {
        this->DeleteFirst();
    }
    // Last position: reuse the Last function
    else if(Pos == iCount)
    {
        this->DeleteLast();
    }
    else
    {
        temp = this->first;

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
        this->iCount--;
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
    if(this->first == NULL)
    {
        cout<<"List is empty";
        return;
    }

    struct Snode<T> *temp = NULL;
    temp = this->first;

    // Go round the circle exactly once
    do
    {
        cout<<"| "<<temp->data<<" |<->";
        temp = temp->next;
    } while (temp != this->last->next);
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

    this->first = NULL;
    this->last = NULL;
    this->iCount = 0;
}

//--------------------------------------------------------------------------
// Doubly Linear list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyLLL<T>::InsertFirst(T No)
{
    struct Dnode<T> * newn = NULL;

    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = NULL;
    newn->prev = NULL;

    // Case: list is empty
    if(first == NULL && last == NULL)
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
    struct Dnode<T> * newn = NULL;

    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = NULL;
    newn->prev = NULL;

    // Case: list is empty
    if(first == NULL && last == NULL)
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
    if(first == NULL && last == NULL)
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;

        first = NULL;
        last = NULL;
    }
    else
    {
        first = first -> next;
        delete first->prev;

        first->prev = NULL;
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
    struct Dnode<T> * temp = NULL;

    // Case: list is empty
    if(first == NULL && last == NULL)
    {
        return;
    }
    // Case: list has only one node
    else if(first == last)
    {
        delete first;

        first = NULL;
        last = NULL;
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

        last->next = NULL;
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
    if(first == NULL && last == NULL)
    {
        return;
    }

    struct Dnode<T> * temp = first;

    cout<<"NULL <=> ";

    // Visit every node until NULL
    while (temp != NULL)
    {
        cout<<"| "<<temp->data<<" | <=> ";
        temp = temp -> next;
    }
    
    cout<<"NULL\n";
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
    struct Dnode<T> * temp = NULL;
    struct Dnode<T> * target = NULL;
    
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
    struct Dnode<T> * temp = NULL;
    struct Dnode<T> * newn = NULL;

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
        newn->next = NULL;
        newn->prev = NULL;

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
    cout<<"Object created successfully";

    this->iCount = 0;
    this->first = NULL;
    this->last = NULL;
}

//--------------------------------------------------------------------------
// Doubly Circular list : InsertFirst starts here
// Adds a new node at the beginning of the list.
//--------------------------------------------------------------------------
template <class T>
void DoublyCLL<T> :: InsertFirst(T No)
{
    struct Dnode<T> *newn = NULL;
    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = NULL;
    newn->prev = NULL;

    // Case: list is empty
    if((this->first == NULL)&&(this->last == NULL))
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->next = this->first;
        newn->prev = this->last;
        this->first->prev = newn;
        this->first = newn;

    }
    // Keep the list circular: last points to first
    this->last->next = this->first;
    // Backward circular link: first points to last
    this->first->prev = this->last; 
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
    struct Dnode<T> *newn = NULL;
    // Create a new node
    newn = new struct Dnode<T>;

    newn->data = No;
    newn->next = NULL;
    newn->prev = NULL;

    // Case: list is empty
    if((this->first == NULL)&&(this->last == NULL))
    {
        this->first = newn;
        this->last = newn;
    }
    else
    {
        newn->prev = this->last;
        newn->next = this->first;
        this->last->next = newn;

        this->last = newn;
    }
    // Keep the list circular: last points to first
    this->last->next = this->first;
    // Backward circular link: first points to last
    this->first->prev = this->last; 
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
    struct Dnode<T> *newn = NULL;
    struct Dnode<T> *temp = NULL;


    // Check that the position is valid
    if((pos <= 0)||(pos > iCount+1))
    {
        cout<<"Invalid Position";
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
        newn->next = NULL;
        newn->prev = NULL;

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
    if((this->first == NULL)&&(this->last == NULL))
    {
        return;
    }
    // Case: list has only one node
    else if(this->first == this->last)
    {
        delete first;
        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        this->first = this->first->next;
        delete this->first->prev;

        // Backward circular link: first points to last
        this->first->prev = this->last;
        // Keep the list circular: last points to first
        this->last->next = this->first;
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
    if((this->first == NULL)&&(this->last == NULL))
    {
        return;
    }
    // Case: list has only one node
    else if(this->first == this->last)
    {
        delete first;
        this->first = NULL;
        this->last = NULL;
    }
    else
    {
        this->last = this->last->prev;
        delete this->last->next;

        // Keep the list circular: last points to first
        this->last->next = this->first;
        // Backward circular link: first points to last
        this->first->prev = this->last;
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
    struct Dnode<T> *target = NULL;
    struct Dnode<T> *temp = NULL;

    // Check that the position is valid
    if((pos <= 0)||(pos > iCount))
    {
        cout<<"Invalid Position";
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
    if((this->first == NULL) && (this->last == NULL))
    {
        return;
    }

    struct Dnode<T> *temp = NULL;
    temp = this->first;

    // Go round the circle exactly once
    do
    {
        cout<<"| "<<temp->data<<" |<=>";
        temp = temp -> next;
    } while (temp != this->last->next);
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