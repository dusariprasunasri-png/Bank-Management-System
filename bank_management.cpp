#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string name;
    float balance;

public:
    void createAccount()
    {
        ofstream file("bank.txt", ios::app);

        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        file << accountNumber << "|" << name << "|" << balance << endl;

        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccounts()
    {
        ifstream file("bank.txt");

        string line;

        cout << "\n===== Customer Records =====\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void depositMoney()
    {
        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int accNo;
        float deposit;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Deposit Amount: ";
        cin >> deposit;

        string line;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int pos2 = line.rfind("|");

            int acc = stoi(line.substr(0, pos1));
            string custName = line.substr(pos1 + 1, pos2 - pos1 - 1);
            float bal = stof(line.substr(pos2 + 1));

            if (acc == accNo)
            {
                bal += deposit;

                temp << acc << "|" << custName << "|" << bal << endl;

                found = true;

                cout << "\nAmount Deposited Successfully!\n";
            }
            else
            {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (!found)
        {
            cout << "\nAccount Not Found!\n";
        }
    }

    void withdrawMoney()
    {
        ifstream file("bank.txt");
        ofstream temp("temp.txt");

        int accNo;
        float withdraw;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Withdraw Amount: ";
        cin >> withdraw;

        string line;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int pos2 = line.rfind("|");

            int acc = stoi(line.substr(0, pos1));
            string custName = line.substr(pos1 + 1, pos2 - pos1 - 1);
            float bal = stof(line.substr(pos2 + 1));

            if (acc == accNo)
            {
                if (withdraw <= bal)
                {
                    bal -= withdraw;

                    temp << acc << "|" << custName << "|" << bal << endl;

                    cout << "\nWithdrawal Successful!\n";
                }
                else
                {
                    temp << line << endl;

                    cout << "\nInsufficient Balance!\n";
                }

                found = true;
            }
            else
            {
                temp << line << endl;
            }
        }

        file.close();
        temp.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (!found)
        {
            cout << "\nAccount Not Found!\n";
        }
    }

    void checkBalance()
    {
        ifstream file("bank.txt");

        int accNo;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        string line;

        while (getline(file, line))
        {
            int pos1 = line.find("|");
            int pos2 = line.rfind("|");

            int acc = stoi(line.substr(0, pos1));
            string custName = line.substr(pos1 + 1, pos2 - pos1 - 1);
            float bal = stof(line.substr(pos2 + 1));

            if (acc == accNo)
            {
                cout << "\nAccount Number: " << acc;
                cout << "\nCustomer Name: " << custName;
                cout << "\nAvailable Balance: " << bal << endl;

                found = true;
            }
        }

        file.close();

        if (!found)
        {
            cout << "\nAccount Not Found!\n";
        }
    }
};

int main()
{
    BankAccount b;

    int choice;

    do
    {
        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";

        cout << "1. Create Account\n";
        cout << "2. Display Accounts\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Check Balance\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            b.createAccount();
            break;

        case 2:
            b.displayAccounts();
            break;

        case 3:
            b.depositMoney();
            break;

        case 4:
            b.withdrawMoney();
            break;

        case 5:
            b.checkBalance();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}