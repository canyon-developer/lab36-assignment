#include <cctype>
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
        if (tree.insertNode(code))
            ++recordCount;
    }
    if (!input.eof()) {
        cerr << "Error reading codes.txt.\n";
        return false;
    }
    cout << "Loaded " << recordCount << " records from codes.txt.\n";
    return true;
}

bool readCode(const string &prompt, string &code) {
    while (true) {
        cout << prompt;
        if (!getline(cin, code))
            return false;

        bool valid = !code.empty();
        for (unsigned char character : code) {
            if (!isalnum(character)) {
                valid = false;
                break;
            }
        }
        if (valid)
            return true;
        cout << "Enter a nonempty code using only letters and digits.\n";
    }
}

void displayMenu() {
    cout << "\nCode Records\n"
            "1. Add a record\n"
            "2. Delete a record\n"
            "3. Search records\n"
            "4. Modify a record\n"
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
        else if (choice == "1") {
            string code;
            if (!readCode("Code to add: ", code))
                break;
            if (tree.insertNode(code))
                cout << "Record added.\n";
            else
                cout << "That code already exists.\n";
        }
        else if (choice == "2") {
            string code;
            if (!readCode("Code to delete: ", code))
                break;
            if (tree.remove(code))
                cout << "Record deleted.\n";
            else
                cout << "Record not found.\n";
        }
        else if (choice == "3") {
            string code;
            if (!readCode("Code to search: ", code))
                break;
            if (tree.searchNode(code))
                cout << "Record found.\n";
            else
                cout << "Record not found.\n";
        }
        else if (choice == "4") {
            string oldCode;
            string newCode;
            if (!readCode("Code to modify: ", oldCode))
                break;
            if (!tree.searchNode(oldCode)) {
                cout << "Record not found.\n";
                continue;
            }
            if (!readCode("New code: ", newCode))
                break;
            if (oldCode == newCode)
                cout << "Code is unchanged.\n";
            else if (tree.modify(oldCode, newCode))
                cout << "Record modified.\n";
            else
                cout << "The new code already exists. Original record kept.\n";
        }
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
