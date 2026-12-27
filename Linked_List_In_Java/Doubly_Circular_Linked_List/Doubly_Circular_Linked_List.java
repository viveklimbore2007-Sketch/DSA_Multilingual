class node
{
    public int Data;
    public node next;
    public node prev;

    node(int no)
    {
        Data = no;
        next = null;
        prev = null;
    }
}

class DoublyCL
{
    public int iCount;
    public node first;
    public node last;

    DoublyCL()
    {

        System.out.println("Linked List Object Gets created ");
        first = null;
        last = null;
        iCount = 0;
    }
}

class program569
{
    public static void main(String A[])
    {
        DoublyCL obj = new DoublyCL();

    }
}