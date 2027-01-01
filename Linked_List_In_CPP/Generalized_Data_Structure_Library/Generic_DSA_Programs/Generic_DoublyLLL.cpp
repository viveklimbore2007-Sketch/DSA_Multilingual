#include<iostream>
using namespace std;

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

template <class T>
DoublyLLL<T>::DoublyLLL()
{
    cout<<"Inside constructor of DoublyLLL\n";

    first = nullptr;
    last = nullptr;
    iCount = 0;
}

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

template <class T>
int DoublyLLL<T>::Count()
{
    return iCount;
}

int main()
{
    int iRet = 0;
    DoublyLLL<int> dobj;

    dobj.InsertFirst(51);
    dobj.InsertFirst(21);
    dobj.InsertFirst(11);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : ";

    dobj.InsertLast(101);
    dobj.InsertLast(111);
    dobj.InsertLast(121);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : ";

    dobj.InsertAtPos(105,5);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : ";

    dobj.DeleteAtPos(5);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : ";

    return EXIT_SUCCESS;
}