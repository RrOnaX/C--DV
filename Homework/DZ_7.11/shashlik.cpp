#include <iostream>
using namespace std;

int main() {
    // Variables for shashlik recipe
    int portions = 4;
    int time = 40;
    int ready = 0;

    cout << "Recipe: Shashlik" << endl;
    cout << "Portions: " << portions << endl;
    cout << "Time: " << time << " min" << endl;
    cout << "Ready before: " << ready << endl;

    cout << "Ingredients:" << endl;
    cout << "- Meat" << endl;
    cout << "- Onion" << endl;
    cout << "- Salt and spices" << endl;

    cout << "Steps:" << endl;
    cout << "1. Cut meat and onion." << endl;
    cout << "2. Mix with salt and spices." << endl;
    cout << "3. Grill on skewers until done." << endl;

    ready = 4;
    cout << "Ready after: " << ready << endl;

    return 0;
}
