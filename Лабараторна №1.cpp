#include <iostream>
#include <cmath>

int main() {
    int N;
    std::cout << "Enter number N: ";
    std::cin >> N;

    std::cout << "Armstrong numbers, less than " << N << ":\n";

    for (int i = 1; i < N; ++i) {
        int temp = i;
        int digits = 0;

        //Рахуємо кількість цифр у числі
        while (temp > 0) {
            digits++;
            temp /= 10;
        }

        temp = i;
        int sum = 0;

        //Рахуємо суму цифр у потрібному степені

        while (temp > 0) {
            int digit = temp % 10;
            int k=1;
           for (int j = 0; j < digits; ++j) {
                k=k*digit;


               // sum += std::pow(digit, digits);
           }
            sum =sum+ k;


            temp =temp/ 10;
            // Відкидаємо вже враховану останню цифру числа
        }

        // Виводимо число Армстронга
        if (sum == i) {
            std::cout << i << " ";
        }
    }


    return 0;
}
