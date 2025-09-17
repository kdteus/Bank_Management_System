#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
#define ll long long


void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ================== Transaction ==================
class Transaction {
protected:
    ll amount;
    string type;    // "Deposit","Withdraw","Transfer In","Transfer Out"
    string date;    // dd/mm/yyyy
public:
    Transaction(ll amt, string t, string d) : amount(amt), type(t), date(d) {}
    void print() const {
        cout << "[" << date << "] " << type << ": " 
             << (amount >= 0 ? "+" : "") << amount << endl;
    }
    ll getAmount() { return amount; }
};

// ================== Account ==================
class Account {
protected:
    ll accountID;
    string ownerName;
    ll balance;
    vector<Transaction> history;
public:
    Account(ll ID, string name, ll bal) : accountID(ID), ownerName(name), balance(bal) {}
    virtual ~Account() {}

    virtual void deposit(ll amt, string date) {
        balance += amt;
        history.emplace_back(amt, "Deposit", date);
    }
    virtual void withdraw(ll amt, string date) {
        if (balance >= amt) {
            balance -= amt;
            history.emplace_back(-amt, "Withdraw", date);
        } else {
            cout << "Insufficient Balance!\n";
        }
    }
    virtual void print() {
        cout << "Account ID: " << accountID 
             << " | Owner: " << ownerName 
             << " | Balance: " << balance << endl;
        cout << "Transaction history:\n";
        for (auto& t : history) t.print();
    }

    Account& operator+=(ll amt) { this->deposit(amt,"Today"); return *this; }
    Account& operator-=(ll amt) { this->withdraw(amt,"Today"); return *this; }
    bool operator==(const Account& other) const { return this->balance == other.balance; }

    ll getAccountID() const { return accountID; }
    string getOwnerName() const { return ownerName; }
    ll getBalance() const { return balance; }
};

// ================== SavingAccount ==================
class SavingAccount : public Account {
protected:
    ll interestRate;
public:
    SavingAccount(ll ID, string name, ll bal, ll rate) : Account(ID, name, bal), interestRate(rate) {}
    void addInterest(string date) {
        ll interest = interestRate * balance / 100;
        deposit(interest, date);
    }
    void print() override {
        cout << "Saving Account ID: " << accountID
             << " | Owner: " << ownerName
             << " | Balance: " << balance
             << " | Interest Rate: " << interestRate << "%" << endl;
        cout << "Transaction history:\n";
        for (auto& t : history) t.print();
    }
};

// ================== Customer ==================
class Customer {
protected:
    string name;
    ll id;
    vector<Account*> accounts;
public:
    Customer(string n, ll i) : name(n), id(i) {}
    ~Customer() {
        for (auto acc : accounts) delete acc;
    }
    void addAccount(Account* acc) { accounts.push_back(acc); }
    void print() const {
        cout << "Customer: " << name << " | ID: " << id << endl;
        cout << "Owned accounts:\n";
        for (auto& c : accounts) {
            c->print();
            cout << "-------------\n";
        }
    }
    string getName() const { return name; }
    ll getId() const { return id; }
    vector<Account*>& getAccounts() { return accounts; }
};

// ================== Bank ==================
class Bank {
protected:
    string name;
    vector<Customer*> customer;
public:
    Bank(string n) : name(n) {}
    ~Bank() {
        for (auto c : customer) delete c;
    }

    Customer* createCustomer(string cname, ll cid) {
        Customer* c = new Customer(cname, cid);
        customer.push_back(c);
        return c;
    }
    Account* createAccount(Customer* c) {
        ll accNum;
        ll initBalance;
        int type;
        cout << "Enter account number: "; cin >> accNum;
        cout << "Enter initial balance: "; cin >> initBalance;
        cout << "Choose account type (1: Normal, 2: Savings): "; cin >> type;
        if (type == 1) {
            Account* a = new Account(accNum, c->getName(), initBalance);
            c->addAccount(a);
            return a;
        } else if (type == 2) {
            ll rate = 5;
            SavingAccount* a = new SavingAccount(accNum, c->getName(), initBalance, rate);
            c->addAccount(a);
            return a;
        } else {
            cout << "Invalid choice\n";
            return nullptr;
        }
    }

    void transfer(Account* from, Account* to, ll amt, string date) {
        if (from && to) {
            if (from->getBalance() >= amt) {
                from->withdraw(amt, date);
                to->deposit(amt, date);
                cout << "Transfer " << amt 
                     << " from " << from->getAccountID() 
                     << " to " << to->getAccountID() 
                     << " successful!\n";
            } else {
                cout << "Insufficient balance!\n";
            }
        } else {
            cout << "Account not found!\n";
        }
    }

    void printAll() const {
        cout << "=== " << name << " and Accounts ===\n";
        for (auto c : customer) c->print();
    }

    vector<Customer*>& getCustomers() { return customer; }
};

// ================== Admin Menu ==================
void runMenuforAdmin(Bank& Bank) {
    clearInputBuffer();
    int choice;
    string date;
    cout << "Enter today's date (DD/MM/YYYY): "; getline(cin, date);

    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Create Customer\n";
        cout << "2. Create Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Transfer\n";
        cout << "6. Apply Interest\n";
        cout << "7. Print All\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string name; ll id;
                cout << "Enter customer name: "; cin >> name;
                cout << "Enter customer ID: "; cin >> id;
                Bank.createCustomer(name, id);
                break;
            }
            case 2: {
                ll cid; cout << "Enter customer ID: "; cin >> cid;
                bool found = false;
                for (auto c : Bank.getCustomers()) {
                    if (c->getId() == cid) {
                        Bank.createAccount(c);
                        cout << "Create Successful!\n";
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Customer not found!\n";
                break;
            }
            case 3: { // Deposit
                ll accNum, amt;
                cout << "Enter account ID: "; cin >> accNum;
                cout << "Enter deposit amount: "; cin >> amt;
                for (auto c : Bank.getCustomers())
                    for (auto acc : c->getAccounts())
                        if (acc->getAccountID() == accNum)
                            acc->deposit(amt, date);
                break;
            }
            case 4: { // Withdraw
                ll accNum, amt;
                cout << "Enter account ID: "; cin >> accNum;
                cout << "Enter withdraw amount: "; cin >> amt;
                for (auto c : Bank.getCustomers())
                    for (auto acc : c->getAccounts())
                        if (acc->getAccountID() == accNum)
                            acc->withdraw(amt, date);
                break;
            }
            case 5: { // Transfer
                Account *from = nullptr, *to = nullptr;
                ll fromNum, toNum, amt;
                cout << "From account ID: "; cin >> fromNum;
                cout << "To account ID: "; cin >> toNum;
                cout << "Amount: "; cin >> amt;
                for (auto c : Bank.getCustomers())
                    for (auto acc : c->getAccounts()) {
                        if (acc->getAccountID() == fromNum) from = acc;
                        if (acc->getAccountID() == toNum) to = acc;
                    }
                Bank.transfer(from, to, amt, date);
                break;
            }
            case 6: { // Apply Interest
                for (auto c : Bank.getCustomers())
                    for (auto acc : c->getAccounts()) {
                        SavingAccount* sav = dynamic_cast<SavingAccount*>(acc);
                        if (sav) sav->addInterest(date);
                    }
                cout << "Interest applied for all savings accounts.\n";
                break;
            }
            case 7: Bank.printAll(); break;
        }
    } while (choice != 0);
}

// ================== User Menu ==================
void runMenuforUser(Bank& bank) {
    int choice;
    string date;
    clearInputBuffer();
    cout << "Enter today's date (DD/MM/YYYY): ";
    getline(cin, date);

    do {
        cout << "\n===== USER MENU =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Transfer\n";
        cout << "4. View My Accounts\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                ll accNum, amt;
                cout << "Enter account ID: "; cin >> accNum;
                cout << "Enter amount: "; cin >> amt;
                for (auto c : bank.getCustomers())
                    for (auto acc : c->getAccounts())
                        if (acc->getAccountID() == accNum)
                            acc->deposit(amt, date);
                break;
            }
            case 2: {
                ll accNum, amt;
                cout << "Enter account ID: "; cin >> accNum;
                cout << "Enter amount: "; cin >> amt;
                for (auto c : bank.getCustomers())
                    for (auto acc : c->getAccounts())
                        if (acc->getAccountID() == accNum)
                            acc->withdraw(amt, date);
                break;
            }
            case 3: {
                ll fromNum, toNum, amt;
                cout << "From account ID: "; cin >> fromNum;
                cout << "To account ID: "; cin >> toNum;
                cout << "Amount: "; cin >> amt;
                Account *from = nullptr, *to = nullptr;
                for (auto c : bank.getCustomers())
                    for (auto acc : c->getAccounts()) {
                        if (acc->getAccountID() == fromNum) from = acc;
                        if (acc->getAccountID() == toNum) to = acc;
                    }
                bank.transfer(from, to, amt, date);
                break;
            }
            case 4: {
                ll cid;
                cout << "Enter customer ID: "; cin >> cid;
                for (auto cust : bank.getCustomers()) {
                    if (cid == cust->getId()) cust->print();
                }
                break;
            }
        }
    } while (choice != 0);
}

// ================== Guest Menu (Testcases) ==================
void runMenuforGuest(Bank& bank, Account* acc1, SavingAccount* acc2, Account* acc3, string date){

    cout << "\n=== Running Guest Testcases ===\n";

    auto printBalances = [&]() {
        cout << "Current balances:\n";
        cout << "Alice: " << acc1->getBalance() << endl;
        cout << "Bob: " << acc2->getBalance() << endl;
        cout << "Charlie: " << acc3->getBalance() << endl << endl;
    };

    cout << "\n--- Initial Balances ---\n";
    printBalances();

    cout << "--- Testcase 1: Deposit (Alice +2000) ---\n";
    cout << "Before deposit:\n"; printBalances();
    acc1->deposit(2000, date);
    cout << "After deposit:\n"; printBalances();

    cout << "--- Testcase 2: Withdraw (Bob -1500) ---\n";
    cout << "Before withdraw:\n"; printBalances();
    acc2->withdraw(1500, date);
    cout << "After withdraw:\n"; printBalances();

    cout << "--- Testcase 3: Transfer (Alice -> Bob 1000) ---\n";
    cout << "Before transfer:\n"; printBalances();
    bank.transfer(acc1, acc2, 1000, date);
    cout << "After transfer:\n"; printBalances();

    cout << "--- Testcase 4: Transfer Insufficient Balance (Charlie -> Bob 5000) ---\n";
    cout << "Before transfer:\n"; printBalances();
    bank.transfer(acc3, acc2, 5000, date);
    cout << "After transfer:\n"; printBalances();

    cout << "--- Testcase 5: Apply Interest (Bob 5%) ---\n";
    cout << "Before interest:\n"; printBalances();
    acc2->addInterest(date);
    cout << "After interest:\n"; printBalances();

    cout << "--- Testcase 6: Multiple Transactions ---\n";
    cout << "Before transactions:\n"; printBalances();
    acc1->withdraw(500, date);  // Alice
    acc1->deposit(300, date);   // Alice
    bank.transfer(acc2, acc3, 200, date); // Bob -> Charlie
    cout << "After transactions:\n"; printBalances();

    cout << "--- Testcase 7: Transfer to Non-Existent Account (Alice -> nullptr 100) ---\n";
    cout << "Before transfer:\n"; printBalances();
    bank.transfer(acc1, nullptr, 100, date);
    cout << "After transfer:\n"; printBalances();

    cout << "--- Testcase 8: Multiple Interest Applications (Bob) ---\n";
    cout << "Before interest applications:\n"; printBalances();
    acc2->addInterest("17/09/2025");
    cout << "After interest on 17/09/2025:\n"; printBalances();
    acc2->addInterest("18/09/2025");
    cout << "After interest on 18/09/2025:\n"; printBalances();

    cout << "--- Testcase 9: Operator Overloading (Alice +=1000, -=500) ---\n";
    cout << "Before operator actions:\n"; printBalances();
    *acc1 += 1000;
    *acc1 -= 500;
    cout << "After operator actions:\n"; printBalances();

    cout << "--- Testcase 10: Compare Balances ---\n";
    cout << "Alice and Charlie same balance? " << ((*acc1 == *acc3) ? "Yes" : "No") << endl;
    cout << "Bob and Alice same balance? " << ((*acc2 == *acc1) ? "Yes" : "No") << endl;

    cout << "\n--- Final State of All Customers ---\n";
    bank.printAll();

    cout << "\n=== Transaction History ===\n";
    acc1->print();
    acc2->print();
    acc3->print();
}

// ================== Main ==================
int main() {
    Bank bank("My Bank");

    // Example Testcase
    Customer* alice   = bank.createCustomer("Alice", 1);
    Customer* bob     = bank.createCustomer("Bob", 2);
    Customer* charlie = bank.createCustomer("Charlie", 3);

    Account* acc1 = new Account(1001, "Alice", 5000);
    alice->addAccount(acc1);

    SavingAccount* acc2 = new SavingAccount(2001, "Bob", 10000, 5);
    bob->addAccount(acc2);

    Account* acc3 = new Account(3001, "Charlie", 2000);
    charlie->addAccount(acc3);

    string date = "16/09/2025";


    int role;
    do {
        cout << "\n=== BANK SYSTEM ===\n";
        cout << "1. Admin\n";
        cout << "2. User\n";
        cout << "3. Guest (Testcases)\n";
        cout << "0. Exit\n";
        cout << "Choose role: ";
        cin >> role;
        clearInputBuffer();

        switch (role) {
            case 1: runMenuforAdmin(bank); break;
            case 2: runMenuforUser(bank); break;
            case 3: runMenuforGuest(bank, acc1, acc2, acc3, date); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n"; break;
        }
    } while (role != 0);
    return 0;
}
