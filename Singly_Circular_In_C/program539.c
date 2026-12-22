
#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *next;
};

typedef struct node NODE;
typedef struct node* PNODE;
typedef struct node** PPNODE;

// Insert node at beginning
void InsertFirst(PPNODE first, PPNODE last, int iNo)
{
    PNODE newn = NULL;

    newn = (PNODE)malloc(sizeof(NODE));

    if(newn == NULL)
    {
        return;
    }

    newn->data = iNo;
    newn->next = NULL;

    if((*first == NULL) && (*last == NULL))
    {
        *first = newn;
        *last = newn;
    }
    else
    {
        newn->next = *first;
        *first = newn;
    }

    (*last)->next = *first;
}

// Insert node at end
void InsertLast(PPNODE first, PPNODE last, int iNo)
{
    PNODE newn = NULL;

    newn = (PNODE)malloc(sizeof(NODE));

    if(newn == NULL)
    {
        return;
    }

    newn->data = iNo;
    newn->next = NULL;

    if((*first == NULL) && (*last == NULL))
    {
        *first = newn;
        *last = newn;
    }
    else
    {
        (*last)->next = newn;
        *last = newn;
    }

    (*last)->next = *first;
}

// Delete first node
void DeleteFirst(PPNODE first, PPNODE last)
{
    
    if((*first == NULL) && (*last == NULL))
    {
        return;
    }
    else if(*first == *last)
    {
        free(*first);
        *first = NULL;
        *last = NULL;
    }
    else
    {

        *first = (*first) -> next;
        free((*last)->next);                             //
        (*last) -> next = *first;
    }
}

// Delete last node
void DeleteLast(PPNODE first, PPNODE last)
{
    PNODE temp = NULL;
    if((*first == NULL) && (*last == NULL))
    {
        return;
    }
    else if(*first == *last)
    {
        free(*first);
        *first = NULL;
        *last = NULL;
    }
    else
    {
        temp = *first;
        while(temp -> next != *last)
        {
            temp = temp -> next;
        }

        free(*last);

        *last = temp;
        (*last) -> next = *first;
    }
}

// Display linked list
void Display(PNODE first, PNODE last)
{
    //Filter for empty LL
    if((first == NULL) && (last == NULL))               //Issue solved
    {
        return;
    }

    do
    {
        printf("| %d | -> ", first->data);
        first = first->next;
    }while(first != last->next);
    printf("\n");
}

// Count number of nodes
int Count(PNODE first, PNODE last)
{
    int iCount = 0;
    //Filter for empty LL
    if((first == NULL) && (last == NULL))               //Issue solved
    {
        return 0;
    }

    do
    {
        iCount++;
        first = first->next;
    }while(first != last->next);

    return iCount;
}

// Insert node at a particular position
void InsertAtPos(PPNODE first, PPNODE last, int iNo, int iPos)
{
    PNODE temp = NULL;
    PNODE newn = NULL;
    int i = 0;
    int iSize = 0;
    iSize = Count(*first, *last);

    if((iPos <= 0) || (iPos > iSize + 1))
    {
        printf("Invalid Position");
        return;
    }

    if(iPos == 1)
    {
        InsertFirst(first, last, iNo);
    }
    else if(iPos == iSize+1)
    {
        InsertLast(first, last, iNo);
    }
    else
    {
        newn = (PNODE)malloc(sizeof(NODE));

        newn->data = iNo;
        newn->next = NULL;

        temp = *first;

        for(i = 1; i < iPos - 1; i++)
        {
            temp = temp -> next;
        }

        newn -> next = temp -> next;
        temp -> next = newn;

    }
    
}

// Delete node at a particular position
void DeleteAtPos(PPNODE first, PPNODE last, int iPos)
{
    PNODE temp = NULL;
    PNODE target = NULL;
    int i = 0;
    int iSize = 0;
    iSize = Count(*first, *last);

    if((iPos <= 0) || (iPos > iSize))
    {
        printf("Invalid Position");
        return;
    }

    if(iPos == 1)
    {
        DeleteFirst(first, last);
    }
    else if(iPos == iSize)
    {
        DeleteLast(first, last);
    }
    else
    {
       
        temp = *first;

        for(i = 1; i < iPos - 1; i++)
        {
            temp = temp -> next;
        }
        target = temp -> next;
        temp -> next = temp -> next -> next;

        free(target);

    }
}

int main()
{
    PNODE head = NULL;
    PNODE tail = NULL;

    int iRet = 0;

    Display(head, tail);                        //Issue 
    
    iRet = Count(head, tail);

    printf("Number of nodes are : %d\n", iRet);

    InsertFirst(&head, &tail, 51);
    InsertFirst(&head, &tail, 21);
    InsertFirst(&head, &tail, 11);

    Display(head, tail);

    iRet = Count(head, tail);

    printf("Number of nodes are : %d\n", iRet);

    InsertLast(&head, &tail, 101);
    InsertLast(&head, &tail, 111);
    InsertLast(&head, &tail, 121);

    Display(head, tail);

    iRet = Count(head, tail);

    printf("Number of nodes are : %d\n", iRet);

    DeleteFirst(&head, &tail);
    Display(head, tail);

    iRet = Count(head, tail);

    printf("Number of nodes are : %d\n", iRet);

    DeleteLast(&head, &tail);

    return EXIT_SUCCESS;
}