#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

struct OrderItem {
    int itemIndex;
    int count;
};

void getData(const string& filename, vector<menuItemType>& menuList) {
    ifstream fin(filename);

    if (!fin.is_open()) {
        cout << "Klaida: nepavyko atidaryti failo " << filename << endl;
        return;
    }

    string line;
    getline (fin, line);

    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string nameStr, priceStr;

        if (getline(ss, nameStr, ',') && getline(ss, priceStr)) {
            menuItemType item;
            item.menuItem = nameStr;
            item.menuPrice = stod(priceStr);
            menuList.push_back(item);
        }
    }

    fin.close();
}

void showMenu(const vector<menuItemType>& menuList) {
    cout << "\n=== RESTORANO MENIU ===\n" << endl;
    for (size_t i = 0; i < menuList.size(); i++) {
        cout << i+1 << ". " << menuList[i].menuItem << " - "
        << fixed << setprecision(2) << menuList[i].menuPrice << " $" << endl;
    }

    cout << "\n-------------------------------------------------" << endl;
    cout << "Iveskite patiekalo numeri (1-" << menuList.size() << ") ir porciju skaiciu" << endl;
    cout << "Noredami baigti uzsakyma, iveskite 0." << endl;

}

