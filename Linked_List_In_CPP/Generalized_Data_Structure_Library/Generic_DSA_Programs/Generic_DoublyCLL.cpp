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

template <class T>
DoublyCLL<T> :: DoublyCLL()
{
    cout<<"Object created successfully\n";

    iCount = 0;
    first = nullptr;
    last = nullptr;
}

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

template <class T>
int DoublyCLL<T> :: Count()
{
    return iCount;
}

int main()
{
    int iRet = 0;
    DoublyCLL<int> dobj;

    dobj.InsertFirst(51);
    dobj.InsertFirst(21);
    dobj.InsertFirst(11);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    dobj.InsertLast(101);
    dobj.InsertLast(111);
    dobj.InsertLast(121);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    dobj.InsertAtPos(105,5);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    dobj.DeleteAtPos(5);

    dobj.Display();

    iRet = dobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    return EXIT_SUCCESS;
}