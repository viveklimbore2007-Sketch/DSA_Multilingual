#include<iostream>
using namespace std;

#pragma pack (1)
struct node 
{
    int data;
    struct node *next;
    struct node *prev;
};

typedef struct node NODE;
typedef struct node* PNODE;

#pragma pack (1)
class DoublyLL
{
    public:
        PNODE first;
        int iCount;

        DoublyLL()
        {
            cout<<"Object of singlyLL get's created successfully"<<endl;
            first = NULL;
            iCount = 0;
        }

        void InsertFirst(int iNo)
        {
            PNODE newn = NULL;

            newn = new NODE;

            newn->data = iNo;
            newn->next = NULL;
            newn->prev = NULL;

            if(first == NULL)
            {
                first = newn;
            }
            else
            {
                newn -> next = first;
                first -> prev = newn;
                first = newn;
            }
            iCount++;
        }

        void InsertLast(int iNo)
        {
            PNODE newn = NULL;
            PNODE temp = NULL;
            
            newn = new NODE;

            newn->next = NULL;
            newn->prev = NULL;
            newn->data = iNo;

            if(first == NULL)
            {
                first = newn;
            }
            else
            {
               temp = first;
               while(temp -> next != NULL)
                {
                    temp = temp -> next;
                }
                temp->next = newn;
                newn->prev = temp;
            }
            iCount++;
        }

        void InsertAtPos(int iNo, int iPos)
        {
            PNODE temp = NULL;
            PNODE newn = NULL;
            int i = 0;

            if((iPos <= 0) || (iPos > iCount + 1))
            {
                cout<<"Invalid position";
                return;
            }

            if(iPos == 1)
            {
                InsertFirst(iNo);
            }
            else if(iPos == iCount + 1)
            {
                InsertLast(iNo); 
            }
            else
            {
                temp = first;
                newn = new NODE;

                newn->next = NULL;
                newn->data = iNo;

                for(i = 1; i < iPos - 1; i++)
                {
                    temp = temp -> next;
                }

                newn -> next = temp -> next;
                temp -> next -> prev = newn;            //$
                temp -> next = newn;
                newn -> prev = temp;                    //$

                iCount++;
            }
            
        }

        void DeleteFirst()
        {
            PNODE temp = NULL;

            if(first == NULL)
            {
                return;
            }
            else if(first->next == NULL)
            {
                delete first;
                first = NULL;
                iCount--;
            }
            else
            {
                temp = first;

                first = first -> next;
                first -> prev = NULL;

                delete temp;

                iCount--;
            }
        }

        void DeleteLast()
        {
            PNODE temp = NULL;

            if(first == NULL)
            {
                return;
            }
            else if(first->next == NULL)
            {
                delete first;
                first = NULL;
                iCount--;
            }
            else
            {
                temp = first;

                while(temp -> next -> next != NULL)
                {
                    temp = temp -> next;
                }

                delete temp -> next;
                temp -> next = NULL;

                iCount--;
            }
        }

        void DeleteAtPos(int iPos)
        {
            PNODE target = NULL;
            PNODE temp = NULL;
            int i = 0;

            if((iPos <= 0) || (iPos > iCount))
            {
                cout<<"Invalid position";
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
                temp = first;

                for(i = 1; i < iPos - 1; i++)
                {
                    temp = temp -> next;
                }

                target = temp -> next;
                temp -> next = temp -> next -> next;
                temp -> next -> prev = temp;
                delete target;

                iCount--;
            }
        }

        void Display()
        {
            PNODE temp = NULL;

            temp = first;

            while(temp != NULL)
            {
                cout<<"| "<<temp->data<<" | <=> ";
                temp = temp -> next;
            }
            cout<<"\n";
        }

        int Count()
        {
            int iCount = 0;
            PNODE temp = NULL;

            temp = first;

            while(temp != NULL)
            {
                iCount++;
                temp = temp -> next;
            }
            cout<<"\n";

            return iCount;
        }
};

int main()
{
    DoublyLL obj;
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

    obj.InsertAtPos(105, 5);
    obj.Display();
    iRet = obj.Count();

    cout<<"Number of nodes are : "<<iRet<<endl;

    obj.DeleteAtPos(5);
    obj.Display();
    iRet = obj.Count();

    cout<<"Number of nodes are : "<<iRet<<endl;


    return EXIT_SUCCESS;
}