class node
{
    public int Data;
    public node next;

    public node(int no)
    {
        this.Data = no;
        this.next = null;
    }
}

class SinglyCL
{
    public int iCount;
    public node first;
    public node last;

    public SinglyCL()
    {
        System.out.println("Object created Successfully");
        this.first = null;
        this.last = null;
        this.iCount = 0;
    }

    void InsertFirst(int iNo)
    {
        node newn = null;
        newn = new node(iNo);

        if((first == null) && (last == null))
        {
            first = newn;
            last = newn;

            last.next = first;
        }
        else
        {
            newn.next = first;
            first = newn;

            last.next = first;
        }

        iCount++;
    }

    void InsertLast(int iNo)
    {
        node newn = null;
        newn = new node(iNo);

        if((first == null) && (last == null))
        {
            first = newn;
            last = newn;

            last.next = first;
        }
        else
        {
            last.next = newn;
            last = newn;

            last.next = first;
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
            temp.next = newn;

            iCount++;
        }
    }

    void DeleteFirst()
    {
        if((first == null) && (last == null))
        {
            return;
        }
        else if(first == last)
        {
            first.next = null;

            first = null;
            last = null;

            iCount--;
        }
        else
        {
            first = first.next;
            last.next = first;

            iCount--;
        }
    }

    void DeleteLast()
    {
        node temp = null;

        if((first == null) && (last == null))
        {
            return;
        }
        else if(first == last)
        {
            first.next = null;

            first = null;
            last = null;

            iCount--;
        }
        else
        {
            temp = first;

            while(temp.next != last)
            {
                temp = temp.next;
            }

            last = temp;
            last.next = first;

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

            temp.next = temp.next.next;

            target.next = null;
            target = null;

            iCount--;
        }
    }

    void Display()
    {
        node temp = null;

        if((first == null) && (last == null))
        {
            System.out.println("Linked List is Empty");
            return;
        }

        temp = first;

        System.out.print("START -> ");

        do
        {
            System.out.print("| " + temp.Data + " | -> ");
            temp = temp.next;

        }while(temp != first);

        System.out.println("START");
    }

    int Count()
    {
        node temp = null;
        int iCount = 0;

        if((first == null) && (last == null))
        {
            return 0;
        }

        temp = first;

        do
        {
            iCount++;
            temp = temp.next;

        }while(temp != first);

        return iCount;
    }
}

public class program568
{
    public static void main(String A[])
    {
        SinglyCL obj = new SinglyCL();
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