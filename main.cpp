#include <fstream>
#include <iostream>
#include <string>
#include "IntBinaryTree.h"
using namespace std;

bool loadCodes(IntBinaryTree &tree) {
    ifstream input("codes.txt");
    if (!input) {
        cerr << "Could not open codes.txt.\n";
        return false;
    }

    string code;
    int recordCount = 0;
    while (input >> code) {
        tree.insertNode(code);
        ++recordCount;
    }
    if (!input.eof()) {
        cerr << "Error reading codes.txt.\n";
        return false;
    }
    cout << "Loaded " << recordCount << " records from codes.txt.\n";
    return true;
}

void displayMenu() {
    cout << "\nCode Records\n"
            "5. Display records\n"
            "0. Exit\n"
            "Choice: ";
}

int main() {
    IntBinaryTree tree;
    if (!loadCodes(tree))
        return 1;

    string choice;
    while (true) {
        displayMenu();
        if (!getline(cin, choice)) {
            cout << '\n';
            break;
        }

        if (choice == "0")
            break;
        else if (choice == "5") {
            cout << "Codes in sorted order:\n";
            tree.displayInOrder();
        }
        else
            cout << "Invalid choice. Try again.\n";
    }
    cout << "Goodbye.\n";
    return 0;
}
