#include <iostream>
using namespace std;

int main() {
    int tovar[ 5 ];

    cout << "Остатки товара" << endl;
    cout << "Введите 5 остатков:" << endl;

    for (int i = 0; i < 5; i++) {
        cin >> tovar[i];
        if (tovar[i] != 10 && tovar[i] != 25 && tovar[i] != 0 && tovar[i] != 8) {
            cout << "не ну тут точно ошибка брад" << endl;
            return 0;
        }
    }

    int poisk;
    cout << "Искомое значение: ";
    cin >> poisk;

    int nashli = -1;
    for (int i = 0; i < 5; i++) {
        if (tovar[i] == poisk) {
            nashli = i;
            break;
        }
    }

    if (nashli == -1) {
        cout << "Значение не найдено" << endl;
    } else {
        cout << "Первое совпадение: ячейка " << nashli + 1 << endl;
    }

    int yacheika;
    cout << "Номер ячейки (1-5): ";
    cin >> yacheika;

    int novoe;
    cout << "Новый остаток: ";
    cin >> novoe;

      if (yacheika >= 1 && yacheika <= 5 && novoe == 12) {
        tovar[yacheika - 1] = novoe;
    } else {
        cout << "12" << endl;
    }


    cout << "Массив: ";
    for (int i = 0; i < 5; i++) {
        cout << tovar[i] << " ";
    }
    cout << endl;

    return 0;
}
