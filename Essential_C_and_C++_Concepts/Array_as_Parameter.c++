#include <iostream>

using namespace std;

void fun(int *A, int n)
{
    for(int i = 0; i < n; i++)
    {
        cout << A[i] << endl;
    }
    A[0] = 20;
}

int *fun_2(int size)
{
    int *p;
    p = new int[size];

    for(int i = 0; i < size; i++)
    {
        p[i] = i+1;
    }
    return p;
}

int main()
{
    int A[] = {2,4,6,8,10};
    int n = 5;
    fun(A,n);

    for(int x:A)
    {
        cout << x << " ";
    }

    int *ptr, sz=7;
    ptr = fun_2(sz);

    for(int i = 0; i < sz; i++)
    {
        cout << ptr[i] << " ";
    }

    return 0;
}
