#include<iostream>
using namespace std;

template <class T>
struct Snode
{
    T data;
    struct Snode<T> *next;
};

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

template <class T>
SinglyCLL<T> :: SinglyCLL()
{
    iCount = 0;
    first = nullptr;
    last = nullptr;
}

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

template <class T>
int SinglyCLL<T> :: Count()
{
    return iCount;
}

int main()
{
    SinglyCLL<int> sobj;
    int iRet = 0;

    sobj.InsertFirst(51);
    sobj.InsertFirst(51);
    sobj.InsertFirst(51);

    sobj.Display();

    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    sobj.InsertLast(101);
    sobj.InsertLast(111);
    sobj.InsertLast(121);

    sobj.Display();

    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    sobj.InsertAtPos(105,5);

    sobj.Display();

    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    sobj.DeleteAtPos(5);

    sobj.Display();

    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;
    
    return EXIT_SUCCESS;
}