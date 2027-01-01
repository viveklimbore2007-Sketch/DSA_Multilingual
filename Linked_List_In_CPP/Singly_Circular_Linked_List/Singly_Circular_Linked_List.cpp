#include<iostream>
using namespace std;

#pragma pack(1)
struct node
{
    int data;
    struct node *next;
};

typedef struct node NODE;
typedef struct node *PNODE;

#pragma pack(1)
class SinglyCL
{
    public:
        int iCount;
        PNODE first;
        PNODE last;

        SinglyCL()
        {
            cout<<"Object created successfully\n";
            first = NULL;
            last = NULL;
            iCount = 0;
        }
    
    void InsertFirst(int iNo)
    {
        PNODE newn = NULL;

        newn = new NODE;

        newn->data = iNo;
        newn->next = NULL;

        if((first == NULL) && (last == NULL))           //if LL is empty 
        {
            first = newn;
            last = newn;
        }
        else                                        //if LL has 1 or more than 1 node
        {
            newn->next = first;
            first = newn;

        }

        last -> next = first;
        iCount++;
        
    }

    void InsertLast(int iNo)
    {
        PNODE newn = NULL;

        newn = new NODE;

        newn->data = iNo;
        newn->next = NULL;

        if((first == NULL) && (last == NULL))           //if LL is empty 
        {
            first = newn;
            last = newn;
        }
        else
        {
            last -> next = newn;
            last = newn;
        }

        last -> next = first;                       //This line will run in last  
        iCount++;   

    }
    void InsertAtPos(int iNo, int iPos)
    {
        int i = 0;
        PNODE newn = NULL;
        PNODE temp = NULL;

        if((iPos <= 0) || (iPos > iCount+1))
        {
            cout<<"Invalid Position";
            return;
        }

        if(iPos == 1)
        {
            InsertFirst(iNo);
            return;
        }
        else if(iPos == iCount+1)
        {
            InsertLast(iNo);
            return;
        }
        else
        {
            newn = new NODE;
            newn->data = iNo;
            newn->next = NULL;

            temp = first;
            for (i = 1; i < iPos-1; i++)
            {
                temp = temp->next;
            }
            newn->next = temp->next;    
            temp->next = newn;

            iCount++;
        }
        
    }

    void DeleteFirst()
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
            PNODE temp = NULL;
            temp = first;
            
            first = first->next;
            delete temp;
            last->next = first;

            iCount--;
        }
        
    }

    void DeleteLast()
    {
        if((first == NULL)&&(last == NULL))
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
            PNODE temp = NULL;
            temp = first;

            while(temp->next != last)
            {
                temp = temp->next;
            }
            delete last;
            last = temp;
            last->next = first;

            iCount--;
        }
        
    }

    void DeleteAtPos(int iPos)
    {
        int i = 0;
        PNODE target = NULL;
        if((iPos <= 0)||(iPos > iCount))
        {

        cout<<"Invalid position\n";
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
            PNODE temp = NULL;

            temp = first;

            for(i = 1; i < iPos-1; i++)
            {
                temp = temp -> next;
            }

            target = temp->next;
            temp -> next = target -> next;
            delete target;

            iCount--;
        }
    }


    void Display()
    {
        PNODE temp = NULL;
        if((first == NULL)||(last == NULL))
        {
            return;
        }

        temp = first;

        do
        {
            cout<<"| "<<temp->data<<" |->";
            temp = temp->next;
        } while (temp != last->next);
        cout<<"\n";
        
    }

    int Count()
    {
        return iCount;
    }

    ~SinglyCL()
    {
        while(first != NULL)
        {
            DeleteFirst();
        }
    }

};


int main()
{
    
    SinglyCL obj;
    int iRet = 0;
    obj.InsertFirst(51);
    obj.InsertFirst(21);
    obj.InsertFirst(11);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : \n"<<iRet;

    obj.InsertLast(101);
    obj.InsertLast(111);
    obj.InsertLast(121);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet;

    obj.InsertAtPos(105, 5);

    obj.Display();

    iRet = obj.Count();
    cout<<"Number of nodes are : "<<iRet;

    return EXIT_SUCCESS;

}