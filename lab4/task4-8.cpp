
#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    double weight, height, bmi;

    cout << "Enter weight in kilograms: ";
    cin >> weight;

    cout << "Enter height in meters: ";
    cin >> height;

    if (weight <= 0 || height <= 0) {
        cout << "Invalid input." << endl;
        return 0;
    }

    bmi = weight / (height * height);

    cout << fixed << setprecision(2);
    cout << "BMI: " << bmi << endl;

    if (bmi < 18.5) {
        cout << "Underweight" << endl;
    } else if (bmi < 25) {
        cout << "Normal weight" << endl;
    } else if (bmi < 30) {
        cout << "Overweight" << endl;
    } else {
        cout << "Obesity" << endl;
    }

    return 0;
}
