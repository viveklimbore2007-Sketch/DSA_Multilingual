#include<iostream>
using namespace std;

template <class T>
struct Snode
{
    T data;
    struct Snode<T> *next;
};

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

template <class T>
Stack<T> :: Stack()
{
    cout<<"Stack object gets created Successfully\n";
    
    first = nullptr;
    iCount = 0;
}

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

template <class T>
int Stack<T> :: Count()
{
    return iCount;
}

int main()
{
    int iRet = 0;
    Stack<int> sobj;

    sobj.push(51);
    sobj.push(21);
    sobj.push(11);
    sobj.push(31);
    sobj.push(24);
    sobj.push(98);
    sobj.push(67);

    sobj.Display();

    iRet = sobj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    iRet = sobj.pop();
    sobj.Display();
    cout<<"Removed Elements are : "<<iRet<<endl;

    iRet = sobj.pop();
    sobj.Display();
    cout<<"Removed Elements are : "<<iRet<<endl;


    return EXIT_SUCCESS;
}