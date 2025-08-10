#include<iostream>

using namespace std;

struct Rectangle
{
    int length;
    int breadth;
};

void fun_1(struct Rectangle r)
{
    r.length = 20;
    cout << "Length: " << r.length << endl << "Breadth: " << r.breadth << endl;
}

void fun_2(struct Rectangle *p)
{
    p->length = 15;
    cout << "Length: " << p->length << endl << "Breadth: " << p->breadth << endl;
}

struct Rectangle *fun_3()
{
    struct Rectangle *p;
    p = new Rectangle;
    // p = (struct Rectangle *)malloc(sizeof(struct Rectangle));

    p->length = 30;
    p->breadth = 17;
    return p;
}

int main()
{
    // struct Rectangle r = {10, 5};
    // fun_1(r);

    // cout << "Length: " << r.length << endl;
    // cout << "Breadth: " << r.breadth << endl;

    // fun_2(&r);
    // cout << "Length: " << r.length << endl;
    // cout << "Breadth: " << r.breadth << endl;

    struct Rectangle *ptr = fun_3();
    cout << "Length: " << ptr->length << endl;
    cout << "Breadth: " << ptr->breadth << endl;

    return 0;
}