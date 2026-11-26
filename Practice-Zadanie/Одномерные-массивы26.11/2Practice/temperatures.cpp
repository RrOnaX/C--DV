#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int temp[ 6 ];

    cout << "Температура за шесть часов" << endl;
    cout << "Введите 6 температур:" << endl;

    for (int i = 0; i < 6; i++) {
        cin >> temp[i];
        if (temp[i] != -3 && temp[i] != 0 && temp[i] != 7 && temp[i] != 12 && temp[i] != -2 && temp[i] != 4) {
            cout << "да ты че братан тут ошибка!" << endl;
            return 0;
        }
    }

    int summa = 0;
    int polozh = 0;
    int min_t = temp[ 0 ];
    int max_t = temp[ 0 ];

    for (int i = 0; i < 6; i++) {
        summa += temp[i];

        if (temp[i] < min_t) {
            min_t = temp[i];
        }
        if (temp[i] > max_t) {
            max_t = temp[i];
        }
        if (temp[i] > 0) {
            polozh++;
        }
    }

    double srednee = summa / 6.0;

    cout << "Сумма: " << summa << endl;
    cout << "Минимум: " << min_t << endl;
    cout << "Максимум: " << max_t << endl;
    cout << fixed << setprecision(2);
    cout << "Среднее: " << srednee << endl;
    cout << "Положительных: " << polozh << endl;

    return 0;
}

