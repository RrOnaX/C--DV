#include <iostream>
using namespace std;

int main() {
    int bally[ 4 ];

    cout << "Баллы за задания" << endl;

    for (int i = 0; i < 4; i++) {
        cout << "Балл " << i + 1 << ": ";
        cin >> bally[i];
        if (bally[i] != 70 && bally[i] != 85 && bally[i] != 90 && bally[i] != 60) {
            cout << "братан тут ошибочка на кондициях" << endl;
            return 0;
        }
    }

    cout << "Баллы: ";
    for (int i = 0; i < 4; i++) {
        cout << bally[i] << " ";
    }
    cout << endl;

    int nomer;
    cout << "Номер задания (1-4): ";
    cin >> nomer;

    if (nomer >= 1 && nomer <= 4) {
        cout << "Балл за задание " << nomer << ": " << bally[nomer - 1] << endl;
    } else {
        cout << "Ошибка: неверный номер задания" << endl;
    }

    return 0;
}
