#include<iostream>
using namespace std;

template<class T>
struct Snode
{
    T Data;
    struct Snode<T> *next;
};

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
    printf("Queue object gets created successfully\n");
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
    T iRet = 0;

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

int main()
{
    int iRet = 0;
    Queue<int> obj;

    obj.Enqueue(11);
    obj.Enqueue(21);
    obj.Enqueue(51);
    obj.Enqueue(101);
    obj.Enqueue(111);
    obj.Enqueue(121);

    obj.Display();
    iRet = obj.Count();
    cout<<"Number of elements are : "<<iRet<<endl;

    iRet = obj.Dequeue();
    obj.Display();
    cout<<"Removed Elements are : "<<iRet<<endl;

    iRet = obj.Dequeue();
    obj.Display();
    cout<<"Removed Elements are : "<<iRet<<endl;

    return EXIT_SUCCESS;
}