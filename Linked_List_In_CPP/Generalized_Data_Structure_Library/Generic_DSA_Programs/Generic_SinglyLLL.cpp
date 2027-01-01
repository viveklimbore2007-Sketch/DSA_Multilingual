#include<iostream>
using namespace std;

template <class T>          //Structure
struct Snode
{
    T data;
    struct Snode<T> *next;
};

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

template <class T>
SinglyLLL<T>::SinglyLLL()
{
    cout<<"Inside constructor of SinglyLLL\n";

    first = nullptr;
    iCount = 0;
}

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

template <class T>
int SinglyLLL<T>::Count()
{
    return iCount;
}

template <class T>
void SinglyLLL<T>::InsertAtPos(T No, int pos)
{
    struct Snode<T> * newn = nullptr;
    struct Snode<T> * temp = nullptr;

    int i = 0;

    if(first == nullptr)
    {
        return;
    }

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

int main()
{


    return EXIT_SUCCESS;
}