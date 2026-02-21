#include <iostream>
#include <vector>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <fstream>
using namespace std;

// make function and structs and classes for the transactions and all the things
struct deposit
{
    int amount;
    string date;
};
struct withdrawal
{
    int amount;
    string date;
};

class userdata
{
public:
    string name;
    int accno;
    int password;
    int balance = 0;

    vector<deposit> adddeposit;
    vector<withdrawal> addwithdrawal;

    void deposit_amount()
    {
        deposit d1;
        cout << "enter the amount to deposit: ";
        cin >> d1.amount;

        cout << "enter the date (DD-MM-YYYY): ";
        cin >> d1.date;

        balance += d1.amount;
        adddeposit.push_back(d1);

        ofstream fout(name + ".txt", ios::app);
        fout << "DEPOSIT "
             << d1.amount << " "
             << d1.date << " "
             << "BALANCE " << balance << endl;
        fout.close();

        // updateBalanceInFile();

        cout << "Deposit successful; New balance: " << balance << endl;
    }

    void withdraw_amount()
    {
        withdrawal w1;
        cout << "enter the amount to withdraw: " << endl;
        cin >> w1.amount;

        cout << "enter the data(DD-MM-YYYY)" << endl;
        cin >> w1.date;
        balance -= w1.amount;
        addwithdrawal.push_back(w1);

        ofstream fout(name + ".txt", ios::app);
        fout << "Withdwar  "
             << w1.amount << " "
             << w1.date << " "
             << "BALANCE " << balance << endl;
        fout.close();

        // updateBalanceInFile();

        cout << "Withdraw successful; New balance: " << balance << endl;
    }

    void showHistory()
    {
        ifstream fin(name + ".txt");
        string line;
        cout << "\n--- TRANSACTION HISTORY ---\n";
        while (getline(fin, line))
        {
            cout << line << endl;
        }
        fin.close();
    }
};

int main()
{

    bool loggedIn = false;
    userdata currentuser;
    int option;
    while (true)
    {

        cout << "Welcome to the bank alfalah account manager app ! " << endl;
        cout << "------------------------------" << endl;
        cout << endl;
        cout << "click the option: " << endl;
        cout << "1.Sign up " << endl;
        cout << "2.Log in to the account" << endl;
        cout << "3.Add deposit into the account :" << endl;
        cout << "4.Add withdrawal into the account :" << endl;
        cout << "5.Trasaction history of the user: " << endl;
        cout << "6.Log out from the account " << endl;
        cin >> option;

        switch (option)
        {
        case 1:
        {
            userdata u1;
            cout << "Enter your name" << endl;
            cin >> u1.name;
            cout << "Enter the account number " << endl;
            cin >> u1.accno;
            cout << "enter the 3 digit password :" << endl;
            cin >> u1.password;
            // make the id of the user
            u1.balance = 0;
            // file handling like adding the details to the txt file:
            string filename = u1.name + ".txt";
            ofstream fout;
            fout.open(filename);
            fout << u1.name << " " << u1.accno << " " << u1.password << " " << u1.balance << endl;
            fout.close();

            cout << "Account created successfully! " << endl;
        }
        break;
        case 2:
        {
            // login

            int x2;
            string name;
            cout << "Enter your name " << endl;
            cin >> name;
            cout << "enter your password;" << endl;
            cin >> x2;

            string filename = name + ".txt";

            ifstream fin;
            // if (!fin)
            // {
            //     cout << "account not found ! " << endl;
            //     break;
            // }
            fin.open(filename);
            // take the data from the file you opened and put it in the variables currentuser.name and currentuser.password etc.......
            fin >> currentuser.name >> currentuser.accno >> currentuser.password;
            if (name == currentuser.name)
            {
                if (x2 == currentuser.password)
                {
                    loggedIn = true;
                    cout << "account logged in successfully!" << endl;
                }
                else
                {
                    cout << "wrong detail" << endl;
                }
            }
            else
            {
                cout << "wrong details !" << endl;
            }
        }
        break;
        case 3:
        {
            // add transaction of the user with time and date
            // first create object of the class
            if (!loggedIn)
            {
                cout << "log in first" << endl;
                break;
            }
            currentuser.deposit_amount();
        }
        break;

        case 4:
        {
            // add withdrawal of the user with time and date
            if (!loggedIn)
            {
                cout << "log in first" << endl;
                break;
            };
            currentuser.withdraw_amount();
        }
        break;

        case 5:
        {
            // transaction history of the user---> all the deposit and withdrawals from the account
            if (!loggedIn)
            {
                cout << "first log in!" << endl;
                break;
            }
            currentuser.showHistory();
        }
        break;
        case 6:
        {
            // log out the user
            cout << "logging out! take care and hope to see you again ! " << endl;
            return 0;
        }

        default:
            cout << "wrong option 1" << endl;
            break;
        }
    }
}
