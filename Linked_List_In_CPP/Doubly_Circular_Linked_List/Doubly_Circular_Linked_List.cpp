#include<iostream>
using namespace std;

#pragma pack(1)
typedef struct node
{
    int Data;
    struct node *next;
    struct node *prev;
    
}NODE, *PNODE;

#pragma pack(1)
class DoublyCL
{
public:
    int iCount;
    PNODE first;
    PNODE last;

    DoublyCL()
    {
        cout<<"Object created Successfully";
        iCount = 0;
        first = NULL;
        last = NULL;
    }

    void InsertFirst(int iNo)
    {
        PNODE newn = NULL;
        newn = new NODE;
        
        newn->next = NULL;
        newn->prev = NULL;
        newn->Data = iNo;

        if((first == NULL) && (last == NULL))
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

        last->next = first;
        first->prev = last;
        iCount++;
    }

    void InsertLast(int iNo)
    {
        PNODE newn = NULL;
        newn = new NODE;
        
        newn->next = NULL;
        newn->prev = NULL;
        newn->Data = iNo;

        if((first == NULL) && (last == NULL))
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

        last->next = first;
        first->prev = last;

        iCount++;
    
    }

    void InsertAtPos(int iNo, int iPos)
    {
        PNODE newn = NULL;
        PNODE temp = NULL;
        int i = 0;

        if((iPos <= 0) || (iPos > iCount+1))
        {
            cout<<"Invalid Position";
            return;
        }

        if(iPos == 1)
        {
            InsertFirst(iNo);
        }
        else if(iPos == iCount+1)
        {
            InsertLast(iNo);
        }
        else
        {

            newn = new NODE;

            if(newn == NULL)
            {
                cout<<"Memory is not allocated";
                return;
            }

            temp = first;

            newn->next = NULL;
            newn->prev = NULL;
            newn->Data = iNo;

            for(i = 1; i < iPos - 1; i++)
            {
                temp = temp->next;
            }

            newn->next = temp->next;
            newn->prev = temp;

            temp -> next -> prev = newn;
            temp -> next = newn;

            iCount++;

        }
    }

    void DeleteFirst()
    {
        PNODE temp = NULL;

        if((first == NULL) && (last == NULL))
        {
            return;
        }
        else if(first == last)
        {
            delete first;
            first = NULL;
            last = NULL;

            iCount--;
        }
        else
        {
            temp = first;

            first = first -> next;
            delete temp;
            
            last->next = first;
            first -> prev = last;

            iCount--;
        }
    }

    void DeleteLast()
    {
        if((first == NULL) && (last == NULL))
        {
            return;
        }
        else if(first == last)
        {
            delete first;
            first = NULL;
            last = NULL;

            iCount--;
        }
        else
        {
            last = last->prev;
            delete last->next;

            last -> next = first;
            first -> prev = last;

            iCount--;
        }
    }

    void DeleteAtPos(int iPos)
    {

        if((iPos <= 0) || (iPos > iCount))
        {
            cout<<"Invalid Position";
            return;
        }

        if(iPos == 1)
        {
            DeleteFirst();
        }
        else if(iPos == iCount)
        {
            DeleteLast();
        }
        else
        {
            PNODE target = NULL;
            PNODE temp = NULL;
            int i = 0;

            temp = first;

            for(i = 1; i < iPos - 1; i++)
            {
                temp = temp->next;
            }
            target = temp->next;

            temp -> next = temp -> next ->next;
            temp->next->prev = temp;
            delete target;

            iCount--;

        }
    }

    void Display()
    {
        PNODE temp = NULL;

        if((first == NULL) || (last == NULL))
        {
            return;
        }    

        temp = first;

        do
        {
            cout << "| " << temp->Data << " |->";
            temp = temp->next;

        } while (temp != last->next);

        cout<<"\n";
        
    }

    int Count()
    {
    return iCount;
    }

};

int main()
{
    DoublyCL obj;
    int iRet = 0;

    obj.InsertFirst(51);
    obj.InsertFirst(21);
    obj.InsertFirst(11);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;
    obj.InsertLast(101);
    obj.InsertLast(111);
    obj.InsertLast(121);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.InsertAtPos(105,5);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.DeleteAtPos(5);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet<<endl;

    return EXIT_SUCCESS;
}