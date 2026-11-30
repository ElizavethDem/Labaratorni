#include <iostream>
#include <vector>

using namespace std;

vector<double> Liberty(double a, double b, double c, int n) {
    if (n == 0) {
        return {1.0};
    }
    if (n == 1) {
        return {c, b, a};
    }

    vector<double> prev = Liberty(a, b, c, n - 1);

    vector<double> curr(prev.size() + 2, 0.0);

    for (size_t i = 0; i < prev.size(); ++i) {
        curr[i] += prev[i] * c;
        curr[i + 1] += prev[i] * b;
        curr[i + 2] += prev[i] * a; 
    }

    return curr;
}

int main() {
    double a, b, c;
    int n;

    cout << "Enter a, b, c: ";
    cin >> a >> b >> c;
    cout << "Enter power n (n >= 0): ";
    cin >> n;

    if (n < 0) {
        cout << "Power n is need to be >0." << endl;
        return 1;
    }

    vector<double> coeffs = Liberty(a, b, c, n);

    cout << "a, b, c:"<<endl;
    for (int i = coeffs.size() - 1; i >= 0; --i) {
        cout << "x^" << i << ": " << coeffs[i] << endl;
    }

    return 0;
}
