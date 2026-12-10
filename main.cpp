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

void printCheck(const vector<menuItemType>& menuList, const vector<OrderItem>& orderList) {
    if (orderList.empty()) {
        cout << "\nUzsakymas tuscias, cekis nesuformuotas." << endl;
        return;
    }


    double tarpineSuma = 0.0;
    for (size_t i = 0; i < orderList.size(); i++) {
        int idx = orderList[i].itemIndex;
        int count = orderList[i].count;
        tarpineSuma += menuList[idx].menuPrice * count;
    }

    double pvm = tarpineSuma * 0.21;
    double galutineSuma = tarpineSuma + pvm;

    ofstream fout("receipt.txt");
    if (!fout.is_open()) {
        cout << "Klaida: nepavyko sukurti failo receipt.txt!" << endl;
    }

    cout << "\n Sveiki atvyke i restorana \"Saigonas\"\n" << endl;
    if (fout.is_open()) {
        fout << "Sveiki atvyke i restorana \"Saigonas\"\n" << endl;
    }

    for (size_t i = 0; i < orderList.size(); i++) {
        int idx = orderList[i].itemIndex;
        int count = orderList[i].count;
        double lineTotal = menuList[idx].menuPrice * count;

        cout << count << " " << menuList[idx].menuItem << " "
        << fixed << setprecision(2) << lineTotal << " $" << endl;

        if (fout.is_open()) {
            fout << count << " " << menuList[idx].menuItem << " "
            << fixed << setprecision(2) << lineTotal << " $" << endl;
        }
    }

    cout << "\nTarpine suma   " << fixed << setprecision(2) << tarpineSuma << "$" << endl;
    cout << "Mokesciai (21%)  " << fixed << setprecision(2) << pvm << "$" << endl;
    cout << "Galutine suma    " << fixed << setprecision(2) << galutineSuma << "$" << endl;

    if (fout.is_open()) {
        fout << "\nTarpine suma   " << fixed << setprecision(2) << tarpineSuma << "$" << endl;
        fout << "Mokesciai (21%)  " << fixed << setprecision(2) << pvm << "$" << endl;
        fout << "Galutine suma    " << fixed << setprecision(2) << galutineSuma << "$" << endl;
        fout.close();
        cout << "Cekis sekmingai issaugotas faile receipt.txt" << endl;
    }
}


