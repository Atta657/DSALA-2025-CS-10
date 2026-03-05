#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class AccountRoot
{
protected:
    int UniqueAccount_ID;
    string ownerFullName;
    double currentbalence;
    unsigned int accessPermissionBits;
    vector<double> accountTransactionList;
    vector<unsigned int> encodedTransactionData;

public:
    AccountRoot(int id, string name, double balance, unsigned int permissions)
    {
        UniqueAccount_ID = id;
        ownerFullName = name;
        currentbalence = balance;
        accessPermissionBits = permissions;
    }

    virtual string fetchAccountCategory() = 0;

    int getAccountNumber()
    {
        return UniqueAccount_ID;
    }

    double getBalanceAmount()
    {
        return currentbalence;
    }

    unsigned int encodeTransactionData(unsigned int type, unsigned int amount)
    {
        unsigned int encodedValue = (type << 28) | (amount & 0x0FFFFFFF);
        return encodedValue;
    }

    void addTransactionRecord(double value, unsigned int type)
    {
        accountTransactionList.push_back(value);
        encodedTransactionData.push_back(encodeTransactionData(type, (unsigned int)value));
    }

    virtual void DoingDeposit(double amountValue) = 0;
    virtual void performWithdrawal(double amountValue) = 0;

    void printAccountInfo()
    {
        cout << "\nAccount Number: " << UniqueAccount_ID << endl;
        cout << "Owner: " << ownerFullName << endl;
        cout << "Balance: " << currentbalence << endl;
        cout << "Permissions: " << accessPermissionBits << endl;

        cout << "Transaction History: ";
        for (int i = 0; i < accountTransactionList.size(); i++)
            cout << accountTransactionList[i] << " ";
        cout << endl;
    }

    void exportToFile(ofstream &fileWriter)
    {
        fileWriter << "ACCOUNT " << fetchAccountCategory() << endl;

        fileWriter << UniqueAccount_ID << " "
                   << ownerFullName << " "
                   << currentbalence << " "
                   << accessPermissionBits << endl;

        fileWriter << "TRANSACTIONS" << endl;

        for (int i = 0; i < accountTransactionList.size(); i++)
            fileWriter << accountTransactionList[i] << endl;
    }

    virtual ~AccountRoot() {}
};

class SavingAccounts : public AccountRoot
{
public:
    SavingAccounts(int id, string name, double balance, unsigned int permissions)
        : AccountRoot(id, name, balance, permissions) {}

    string fetchAccountCategory()
    {
        return "Savings";
    }

    void DoingDeposit(double amountValue)
    {
        if (!(accessPermissionBits & 2))
        {
            cout << "Deposit not allowed.\n";
            return;
        }

        currentbalence += amountValue;
        addTransactionRecord(amountValue, 1);
    }

    void performWithdrawal(double amountValue)
    {
        if (!(accessPermissionBits & 1))
        {
            cout << "Withdraw not allowed.\n";
            return;
        }

        if (amountValue > currentbalence)
        {
            cout << "Not enough balance.\n";
            return;
        }

        currentbalence -= amountValue;
        addTransactionRecord(-amountValue, 2);
    }
};

class CurrentTypeAccount : public AccountRoot
{
public:
    CurrentTypeAccount(int id, string name, double balance, unsigned int permissions)
        : AccountRoot(id, name, balance, permissions) {}

    string fetchAccountCategory()
    {
        return "Current";
    }

    void DoingDeposit(double amountValue)
    {
        if (!(accessPermissionBits & 2))
        {
            cout << "Deposit not allowed.\n";
            return;
        }

        currentbalence += amountValue;
        addTransactionRecord(amountValue, 1);
    }

    void performWithdrawal(double amountValue)
    {
        if (!(accessPermissionBits & 1))
        {
            cout << "Withdraw not allowed.\n";
            return;
        }

        currentbalence -= amountValue;
        addTransactionRecord(-amountValue, 2);
    }
};

AccountRoot* findAccount(vector<AccountRoot*> &accountStorageVector, int accountIdValue)
{
    for (int i = 0; i < accountStorageVector.size(); i++)
    {
        if (accountStorageVector[i]->getAccountNumber() == accountIdValue)
            return accountStorageVector[i];
    }
    return NULL;
}

void storeAccountsInFile(vector<AccountRoot*> &accountStorageVector)
{
    ofstream bankFileWriter("bankdata.txt");

    for (int i = 0; i < accountStorageVector.size(); i++)
        accountStorageVector[i]->exportToFile(bankFileWriter);

    bankFileWriter.close();
}

void calculateYearlyMonthlySummary(vector<AccountRoot*> &accountStorageVector)
{
    double monthlyBalanceChange[12] = {0};

    for (int i = 0; i < accountStorageVector.size(); i++)
    {
        double currentBalance = accountStorageVector[i]->getBalanceAmount();
        monthlyBalanceChange[0] += currentBalance;
    }

    cout << "\nMonthly Summary\n";
    for (int i = 0; i < 12; i++)
        cout << "Month " << i + 1 << " : " << monthlyBalanceChange[i] << endl;
}

void createNewAccount(vector<AccountRoot*> &accountStorageVector)
{
    int accountTypeChoice;
    int id;
    string name;
    double balance;
    unsigned int permissions;

    cout << "1 Savings  2 Current: ";
    cin >> accountTypeChoice;

    cout << "Enter ID Name Balance Permissions: ";
    cin >> id >> name >> balance >> permissions;

    AccountRoot* createdAccountPointer;

    if (accountTypeChoice == 1)
        createdAccountPointer = new SavingAccounts(id, name, balance, permissions);
    else
        createdAccountPointer = new CurrentTypeAccount(id, name, balance, permissions);

    accountStorageVector.push_back(createdAccountPointer);
}

void depositMoney(vector<AccountRoot*> &accountStorageVector)
{
    int id;
    double amount;

    cout << "Enter ID and amount: ";
    cin >> id >> amount;

    AccountRoot* accountPointer = findAccount(accountStorageVector, id);

    if (accountPointer)
        accountPointer->DoingDeposit(amount);
}

void withdrawMoney(vector<AccountRoot*> &accountStorageVector)
{
    int id;
    double amount;

    cout << "Enter ID and amount: ";
    cin >> id >> amount;

    AccountRoot* accountPointer = findAccount(accountStorageVector, id);

    if (accountPointer)
        accountPointer->performWithdrawal(amount);
}

void showAllAccounts(vector<AccountRoot*> &accountStorageVector)
{
    for (int i = 0; i < accountStorageVector.size(); i++)
        accountStorageVector[i]->printAccountInfo();
}

int main()
{
    vector<AccountRoot*> accountStorageVector;
    int menuSelection;

    while (true)
    {
        cout << "\n1 Create your Account\n";
        cout << "2 Deposit form account\n";
        cout << "3 Withdraw from account\n";
        cout << "4 Show Accounts details\n";
        cout << "5 Save data to File \n";
        cout << "6 Monthly Summary of Account \n";
        cout << "7 Exit\n";
        cout << "Choice: ";

        cin >> menuSelection;

        if (menuSelection == 1)
            createNewAccount(accountStorageVector);

        else if (menuSelection == 2)
            depositMoney(accountStorageVector);

        else if (menuSelection == 3)
            withdrawMoney(accountStorageVector);

        else if (menuSelection == 4)
            showAllAccounts(accountStorageVector);

        else if (menuSelection == 5)
            storeAccountsInFile(accountStorageVector);

        else if (menuSelection == 6)
            calculateYearlyMonthlySummary(accountStorageVector);

        else if (menuSelection == 7)
            break;
    }

    for (int i = 0; i < accountStorageVector.size(); i++)
        delete accountStorageVector[i];

    accountStorageVector.clear();

    return 0;
}