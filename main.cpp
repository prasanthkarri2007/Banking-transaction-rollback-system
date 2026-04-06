#include <iostream>
#include <stack>
using namespace std;

struct Transaction {
    string type;
    int amount;
};

stack<Transaction> history;
int balance = 0;

void doTransaction() {
    Transaction t;
    
    cout << "Enter transaction type (deposit/withdraw): ";
    cin >> t.type;
    
    cout << "Enter amount: ";
    cin >> t.amount;

    if (t.type == "deposit") {
        balance += t.amount;
        history.push(t);
        cout << "Deposit successful\n";
    }
    else if (t.type == "withdraw") {
        if (balance >= t.amount) {
            balance -= t.amount;
            history.push(t);
            cout << "Withdrawal successful\n";
        }
        else {
            cout << "Insufficient balance\n";
        }
    }
    else {
        cout << "Invalid transaction type\n";
    }
}

void undoTransaction() {

    if (history.empty()) {
        cout << "No transaction to undo (Stack Underflow)\n";
        return;
    }

    Transaction last = history.top();
    history.pop();

    if (last.type == "deposit")
        balance -= last.amount;
    else
        balance += last.amount;

    cout << "Last transaction undone\n";
}

void displayHistory() {

    if (history.empty()) {
        cout << "No transactions available\n";
        return;
    }

    stack<Transaction> temp = history;

    cout << "\nTransaction History:\n";

    while (!temp.empty()) {
        Transaction t = temp.top();
        cout << t.type << " : " << t.amount << endl;
        temp.pop();
    }
}

int main() {

    int choice;

    do {
        cout << "\n----- Banking System -----\n";
        cout << "1. Perform Transaction\n";
        cout << "2. Undo Last Transaction\n";
        cout << "3. Display Transaction History\n";
        cout << "4. Show Balance\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            doTransaction();
            break;

        case 2:
            undoTransaction();
            break;

        case 3:
            displayHistory();
            break;

        case 4:
            cout << "Current Balance: " << balance << endl;
            break;

        case 5:
            cout << "Exiting program\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}