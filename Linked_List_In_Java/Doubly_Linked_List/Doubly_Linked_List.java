class node
{
    public int Data;
    public node next;
    public node prev;

    public node(int no)
    {
        this.Data = no;
        this.next = null;
        this.prev = null;
    }
}

class DoublyLL
{
    public int iCount;
    public node first;

    public DoublyLL()
    {
        System.out.println("Object created Successfully");
        this.first = null;
        this.iCount = 0;
    }

    void InsertFirst(int iNo)
    {
        node newn = null;
        newn = new node(iNo);

        if(first == null)
        {
            first = newn;
        }
        else
        {
            newn.next = first;
            first.prev = newn;
            first = newn;
        }

        iCount++;
    }

    void InsertLast(int iNo)
    {
        node temp = null;
        node newn = null;

        newn = new node(iNo);

        if(first == null)
        {
            first = newn;
        }
        else
        {
            temp = first;

            while(temp.next != null)
            {
                temp = temp.next;
            }

            temp.next = newn;
            newn.prev = temp;
        }

        iCount++;
    }

    void InsertAtPos(int iNo, int iPos)
    {
        node newn = null;
        node temp = null;
        int i = 0;

        if((iPos <= 0) || (iPos > iCount + 1))
        {
            System.out.println("Invalid Position");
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
            newn = new node(iNo);
            temp = first;

            for(i = 1; i < iPos - 1; i++)
            {
                temp = temp.next;
            }

            newn.next = temp.next;
            newn.prev = temp;

            temp.next.prev = newn;
            temp.next = newn;

            iCount++;
        }
    }

    void DeleteFirst()
    {
        node temp = null;

        if(first == null)
        {
            return;
        }
        else if(first.next == null)
        {
            first = null;
            iCount--;
        }
        else
        {
            temp = first;

            first = first.next;
            first.prev = null;

            temp.next = null;
            temp = null;

            iCount--;
        }
    }

    void DeleteLast()
    {
        node temp = null;

        if(first == null)
        {
            return;
        }
        else if(first.next == null)
        {
            first = null;
            iCount--;
        }
        else
        {
            temp = first;

            while(temp.next != null)
            {
                temp = temp.next;
            }

            temp.prev.next = null;
            temp.prev = null;

            temp = null;

            iCount--;
        }
    }

    void DeleteAtPos(int iPos)
    {
        node temp = null;
        node target = null;
        int i = 0;

        if((iPos <= 0) || (iPos > iCount))
        {
            System.out.println("Invalid Position");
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
                temp = temp.next;
            }

            target = temp.next;

            temp.next = temp.next.next;     //temp.next = target.next;
            temp.next.prev = temp;          //target.next.prev = temp;

            target.next = null;
            target.prev = null;
            target = null;

            iCount--;
        }
    }

    void Display()
    {
        node temp = null;
        temp = first;

        System.out.print("null <- ");

        while(temp != null)
        {
            System.out.print("| " + temp.Data + " | <=> ");
            temp = temp.next;
        }

        System.out.println("null");
    }

    int Count()
    {
        node temp = null;
        temp = first;
        int iCount = 0;

        while(temp != null)
        {
            iCount++;
            temp = temp.next;
        }

        return iCount;
    }
}

public class program567
{
    public static void main(String A[])
    {
        DoublyLL obj = new DoublyLL();
        int iRet = 0;

        obj.InsertFirst(51);
        obj.InsertFirst(21);
        obj.InsertFirst(11);

        obj.Display();
        iRet = obj.Count();
        System.out.println("Number of nodes are : " + iRet);

        obj.InsertLast(101);
        obj.InsertLast(111);
        obj.InsertLast(121);

        obj.Display();
        iRet = obj.Count();
        System.out.println("Number of nodes are : " + iRet);

        obj.InsertAtPos(105, 5);

        obj.Display();
        iRet = obj.Count();
        System.out.println("Number of nodes are : " + iRet);

        obj.DeleteAtPos(5);

        obj.Display();
        iRet = obj.Count();
        System.out.println("Number of nodes are : " + iRet);
    }
}