#include <iostream>
#include <cmath>

using namespace std;

double my_function(double x) {
    return pow(x,3)-1.0;
}

double bisection(double (*my_function)(double),double a, double b, double eps) {
    if (my_function(a) * my_function(b) >=0) {
        cout << "Error: The numbers don't satisfy the condition" << endl;
        return 0;
    }

    double c;
    while (true) {
        c =(a+b)/ 2.0;

        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
        cout << "c = " << c << endl;
        cout << "f(c) = " << my_function(c) << endl;
        cout <<"    "<< endl;

        if (abs(my_function(c)) < eps) {
            break;
        }

        if (my_function(a) * my_function(c) <0) {
            b=c; // Корінь лежить між точками a та c
        } else {
            a=c; // Корінь лежить між точками c та в
        }
    }
    return c;
}

int main() {
    double a, b;
    double eps = 0.001;

    cout << "Enter a: ";
    cin >> a;
    cout << "Enter b: ";
    cin >> b;

    cout << "Process" << endl;
    double result = bisection(my_function, a, b, eps);

    cout << "Result: x = " << result << endl;
    return 0;
}
