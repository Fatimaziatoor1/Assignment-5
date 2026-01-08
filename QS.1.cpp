#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Order {
    int orderID;
    string customerName;
    int itemCount;
    double pricePerItem;
};

int main() {
    vector<Order> orders;
    int totalOrders;

    cout << "How many orders do you want to enter? ";
    cin >> totalOrders;
    cin.ignore();

    for(int i = 0; i < totalOrders; i++) {
        Order ord;
        cout << "\nEnter details for order " << i+1 << ":\n";

        cout << "Order ID: ";
        cin >> ord.orderID;
        cin.ignore();

        cout << "Customer Name: ";
        getline(cin, ord.customerName);

        do {
            cout << "Number of items: ";
            cin >> ord.itemCount;
            if(ord.itemCount <= 0) cout << "Please enter a positive number.\n";
        } while(ord.itemCount <= 0);

        do {
            cout << "Price per item: ";
            cin >> ord.pricePerItem;
            if(ord.pricePerItem <= 0) cout << "Please enter a positive price.\n";
        } while(ord.pricePerItem <= 0);

        cin.ignore();
        orders.push_back(ord);
    }

    ofstream outFile("priority_orders.txt");
    if(!outFile) {
        cout << "Error! Cannot open file to write.\n";
        return 1;
    }

    for(Order ord : orders) {
        double totalAmount = ord.itemCount * ord.pricePerItem;
        if(totalAmount > 5000) {
            outFile << ord.orderID << "," << ord.customerName << "," << ord.itemCount << "," << ord.pricePerItem << endl;
        }
    }

    outFile.close();

    ifstream inFile("priority_orders.txt");
    if(!inFile) {
        cout << "Error! Cannot open file to read.\n";
        return 1;
    }

    cout << "Priority Orders (Total > 5000):\n";
    string line;
    while(getline(inFile, line)) {
        cout << line << endl;
    }

    inFile.close();
    return 0;
}
