#include <iostream>
#include <string>
using namespace std;

void login();
void menu();
void importGoods();
void displayAvailableGoods();
void distributeGoods();
void Enterbranch();
void Export();
void manageBranches();
void viewStatistics();


struct Good {
    string name;
    int quantity;
    string Date;
    double cost;
    string location;
};

struct Branch {
    string name;
    string location;
    int distributedQuantity;

};

class ManagementSystem {
private:
    Good goods[20];
    Branch branches[20];
    int numGood;
    int numBranches;

public:
    ManagementSystem() {
        numGood = 0;
        numBranches = 0;
    }

    void login() {     // check for password and username
        int username = 12345;
        int password = 123456;

        int user_username = 0;
        int user_password = 0;

        int flag = 0;
        int count = 0;

        while ((flag == 0) && (count < 3)) {
            cout << "Please enter username: ";
            cin >> user_username;

            cout << "Please enter password: ";
            cin >> user_password;

            if ((password == user_password) && (username == user_username)) {
                flag = 1;
                menu();
            }
            else {
                cout << "Please enter again" << endl;
                count++;
            }
        }
    }

    void menu() {    // Main menu choose any process
        int choice;
        do {
            cout << "Main Menu:" << endl;
            cout << "1. Import Goods" << endl;
            cout << "2. Export Goods" << endl;
            cout << "3. Manage Branches" << endl;
            cout << "4. View Statistics" << endl;
            cout << "5. Exit" << endl;

            cin >> choice;
            switch (choice) {
            case 1:
                importGoods();
                break;
            case 2:
                Export();
                break;
            case 3:
                manageBranches();
                break;
            case 4:
                viewStatistics();
                break;
            case 5:
                choice = 5;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;
            }
        } while (choice != 5);
    }

    void importGoods() {    // add data for new goods
        int select;

        do {
            cout << "Import goods" << endl;

            cout << "Enter good name: ";
            cin >> goods[numGood].name;

            cout << "Enter quantity: ";
            cin >> goods[numGood].quantity;

            cout << "Enter Date: ";
            cin >> goods[numGood].Date;

            cout << "Enter cost: ";
            cin >> goods[numGood].cost;

            cout << "Enter location: ";
            cin >> goods[numGood].location;

            numGood++;

            cout << "1. Go back to the previous screen\n";
            cout << "2. Add more goods\n";
            cout << "Enter your choice: ";
            cin >> select;
        } while (select == 2);
    }

    void displayAvailableGoods() {            //display available goods
        cout << "Available Goods:" << endl;
        for (int i = 0; i < numGood; i++) {
            cout << i + 1 << ". " << goods[i].name << endl;
        }
        int goodChoice;
        cout << "Select a good to view details: ";
        cin >> goodChoice;
        Good selectedGood = goods[goodChoice - 1];
        cout << "Good Details:" << endl;
        cout << "Name: " << selectedGood.name << endl;
        cout << "Quantity: " << selectedGood.quantity << endl;
        cout << "Arrival Date: " << selectedGood.Date << endl;
        cout << "Cost: " << selectedGood.cost << endl;
        cout << "Location: " << selectedGood.location << endl;
    }

    void distributeGoods() {                         // distribute goods to branch
        cout << "Distribute Goods to Branches:" << endl;
        cout << "Select a good to distribute: ";
        for (int i = 0; i < numGood; i++) {
            cout << i + 1 << ". " << goods[i].name << endl;
        }
        int goodChoice;
        cin >> goodChoice;
        cout << "Select a branch to distribute to: " << endl;
        for (int i = 0; i < numBranches; i++) {
            cout << i + 1 << ". " << branches[i].name << endl;
        }
        int branchChoice;
        cin >> branchChoice;
        cout << "Enter date of delivery (YYYY-MM-DD): ";
        string deliveryDate;
        cin >> deliveryDate;
        cout << "Enter quantity to distribute: ";
        int quantity;
        cin >> quantity;
        // Calculate the expected profit
        double profit = quantity * goods[goodChoice - 1].cost;
        cout << "Expected profit: " << profit << endl;
        // Update the good quantity
        goods[goodChoice - 1].quantity -= quantity;
        // Update the branch distributed quantity
        branches[branchChoice - 1].distributedQuantity += quantity;

        cout << "1. back to the previous screen" << endl;
        cout << "2. add new goods" << endl;

        int choice;
        cout << "Plz Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            Export();
            break;
        case 2:
            importGoods();
            break;
        }
    }
    void Enterbranch() {                  // Enter data for new branch
        cout << "plz Enter branch name : ";
        cin >> branches[numBranches].name;

        cout << "plz Enter branch location : ";
        cin >> branches[numBranches].location;
        numBranches++;
    }

    void Export() {                                    // choose process to do on export goods
        cout << "1. Display available goods" << endl;
        cout << "2. Distribute goods" << endl;
        cout << "3. Back to menu" << endl;

        int choice;
        cout << "plz Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            displayAvailableGoods();
            break;
        case 2:
            distributeGoods();
            break;
        case 3:
            menu();
            break;
        }
    }
    void manageBranches() {                     //   process on branch
        cout << "Manage Branches:" << endl;
        cout << "1. Display branch" << endl;
        cout << "2. Delete a branch" << endl;
        cout << "3. Edit a branch" << endl;
        cout << "4. Add a branch" << endl;
        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            // display branches
            for (int i = 0; i < numBranches; i++) {
                cout << i + 1 << ". " << branches[i].name << endl;
            }
            break;
        case 2:
            // Delete a branch
            cout << "Select a branch to delete: ";
            for (int i = 0; i < numBranches; i++) {
                cout << i + 1 << ". " << branches[i].name << endl;
            }
            int branchChoice;
            cin >> branchChoice;
            for (int i = branchChoice - 1; i < numBranches - 1; i++) {
                branches[i] = branches[i + 1];
            }
            numBranches--;
            break;
        case 3:
            // Edit a branch
            cout << "Select a branch to edit: ";
            for (int i = 0; i < numBranches; i++) {
                cout << i + 1 << ". " << branches[i].name << endl;
            }

            cin >> branchChoice;
            cout << "Enter new branch name: ";
            cin >> branches[branchChoice - 1].name;
            cout << "Enter new branch location: ";
            cin >> branches[branchChoice - 1].location;
            break;
        case 4:
            Enterbranch();
            break;
        }
    }
    void viewStatistics() {                    // display static foe import and export goods
        double totalImportCost = 0.0;
        double totalExportCost = 0.0;

        // Calculate total import cost
        for (int i = 0; i < numGood; i++) {
            totalImportCost += goods[i].cost * goods[i].quantity;
        }

        // Calculate total export cost
        for (int i = 0; i < numBranches; i++) {
            for (int j = 0; j < numGood; j++) {
                totalExportCost += goods[j].cost * branches[i].distributedQuantity;
                branches[i].distributedQuantity = 0;
            }
        }

        // Display statistics
        cout << "Statistics:" << endl;
        cout << "Total Import Cost: " << totalImportCost << endl;
        cout << "Total Export Cost: " << totalExportCost << endl;
        cout << "Import Ratio: " << (totalImportCost / totalExportCost) * 100 << " %" << endl;
        cout << "Export Ratio: " << (totalExportCost / totalImportCost) * 100 << " %" << endl;
        cout << "Total Profit: " << totalExportCost << endl;
    }


};

int main() {
    ManagementSystem M;
    M.login();

    return 0;
}
