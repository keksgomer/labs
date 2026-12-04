
#include <iostream>
using namespace std;

int main() {
    int age;

    cout << "Enter your age: ";
    cin >> age;

    if (age >= 0 && age <= 12) {
        cout << "Child" << endl;
    } else if (age >= 13 && age <= 17) {
        cout << "Teenager" << endl;
    } else if (age >= 18 && age <= 64) {
        cout << "Adult" << endl;
    } else if (age >= 65) {
        cout << "Senior" << endl;
    }

    return 0;
}
