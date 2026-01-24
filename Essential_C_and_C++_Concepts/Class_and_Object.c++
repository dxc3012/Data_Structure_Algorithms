#include<iostream>

using namespace std;

class Rectangle 
{
private:
    double length;
    double width;

public:
    // Constructor
    Rectangle(double l, double w)
    {
        length = l;
        width = w;
    }

    // Area
    double area()
    {
        return length * width;
    }

    // Perimeter
    double perimeter()
    {
        return 2 * (length + width);
    }

    // Destructor
    ~Rectangle()
    {
        // Destructor
    }
};

int main()
{
    Rectangle rect(10.5, 5.5);
    cout << "Area: " << rect.area() << endl;
    cout << "Perimeter: " << rect.perimeter() << endl;

    return 0;
}