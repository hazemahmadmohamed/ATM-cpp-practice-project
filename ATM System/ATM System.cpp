#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;
const string ClientsFileName = "Clients.txt";
const string UserFileName = "Users.txt";

void Show_ATM_MenueScreen();
void Login();


vector<string> SplitString(string S1, string Delim)
{

    vector<string> vString;

    size_t pos = 0;
    string sWord; // define a string variable  

    // use find() function to get the position of the delimiters  
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word   
        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + Delim.length());  /* erase() until positon and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }

    return vString;

}
struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;


};

sClient CurrentAccount;

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{

    sClient Client;
    vector<string> vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);//cast string to double


    return Client;

}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{

    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;

}



vector <sClient> LoadCleintsDataFromFile(string FileName)
{

    vector <sClient> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode

    if (MyFile.is_open())
    {

        string Line;
        sClient Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLinetoRecord(Line);

            vClients.push_back(Client);
        }

        MyFile.close();

    }

    return vClients;

}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{

    for (sClient C : vClients)
    {

        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }

    }
    return false;

}

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);//overwrite

    string DataLine;

    if (MyFile.is_open())
    {

        for (sClient C : vClients)
        {

            if (C.MarkForDelete == false)
            {
                //we only write records that are not marked for delete.  
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;

            }

        }

        MyFile.close();

    }

    return vClients;

}


bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{
    char Answer = 'n';
    cout << "\n\nAre you sure you want to perform this transaction? y/n? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (sClient& C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;

                
                SaveCleintsDataToFile(ClientsFileName, vClients);

               
                if (CurrentAccount.AccountNumber == C.AccountNumber)
                    CurrentAccount.AccountBalance = C.AccountBalance;

                cout << "\nYour balance is: " << C.AccountBalance;
                return true;
            }
        }
        return false;
    } 
    return false;
}




void ShowDepositScreen()
{
    cout << "\n===================================\n";
    cout << "\tDeposit Screen";
    cout << "\n===================================\n";


    sClient Client;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    double Amount = 0;
    cout << "\nPlease enter deposit amount? ";
    cin >> Amount;

    DepositBalanceToClientByAccountNumber(CurrentAccount.AccountNumber, Amount, vClients);

}


enum enATM_MenueOptions { QuickWithdraw = 1, NormalWithdraw = 2, Deposit = 3, CheckBalance = 4, enLogout = 5 };

enum enQuickWithdraw
{
    Twenty = 1, Fifty = 2, OneHundred = 3, TwoHundred = 4, FourHundred = 5, SixHundred = 6, EightHundred = 7,
    OneThousand = 8, Exit = 9
};

// QuickWithDraw
int GetQuickWithdraw(enQuickWithdraw ChoiceWithdraw)
{
    switch(ChoiceWithdraw)
    {
    case enQuickWithdraw::Twenty: return 20;
    case enQuickWithdraw::Fifty: return 50;
    case enQuickWithdraw::OneHundred: return 100;
    case enQuickWithdraw::TwoHundred: return 200;
    case enQuickWithdraw::FourHundred : return 400;
    case enQuickWithdraw::SixHundred: return 600;
    case enQuickWithdraw::EightHundred: return 800;
    case enQuickWithdraw::OneThousand: return 1000;
    default: return 0;

    }
}
enQuickWithdraw ShowQuickWithDaraw()
{
    short Choice = 0;

    do
    {
        system("cls");

        cout << "\n=================================================\n";
        cout << "\t\tQuick Withdraw Screen";
        cout << "\n=================================================\n";
        cout << "\n\t[1]  20\t\t\t[2]  50";
        cout << "\n\t[3] 100\t\t\t[4] 200";
        cout << "\n\t[5] 400\t\t\t[6] 600";
        cout << "\n\t[7] 800\t\t\t[8] 1000";
        cout << "\n\t[9] Exit";
        cout << "\n=================================================\n";
        cout << "Your balance is: " << CurrentAccount.AccountBalance << endl;
        cout << "\tChoose what to whithdraw from [1] to [8]: ";
        cin >> Choice;

    } while (Choice < 1 || Choice > 9);

    return (enQuickWithdraw)Choice;

}
bool WithdrawAmount(int Amount)
{
    if (CurrentAccount.AccountBalance < Amount)
        return false;

    CurrentAccount.AccountBalance -= Amount;
    return true;
}
void QuickWithdrawScreen()
{
    enQuickWithdraw Choice = ShowQuickWithDaraw();

    if (Choice == enQuickWithdraw::Exit)
        return;

    int Amount = GetQuickWithdraw(Choice);

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    char Confirm = 'y';
    cout << "\nAre you sure to perform this transaction? (y/n): ";
    cin >> Confirm;

    if (toupper(Confirm) == 'Y')
    {

        if (DepositBalanceToClientByAccountNumber(CurrentAccount.AccountNumber, Amount * -1, vClients))
        {
            cout << "\nTransaction completed successfully.\n";
            //SaveCleintsDataToFile(ClientsFileName, vClients);
            cout << "Your new balance is: " << CurrentAccount.AccountBalance << endl;
        }
        else
        {
            cout << "\nError: Client not found.\n";
        }
    }
    else
    {
        cout << "\nTransaction canceled.\n";
    }

    system("pause");
}

// Normal.......
void ShowNormalWithdraw()
{
    cout << "\n=================================================\n";
    cout << "\t\tNormal Withdraw Screen\n";
    cout << "=================================================\n";

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);

    int Amount = 0;

    
    do
    {
        cout << "\nPlease enter withdraw amount: ";
        cin >> Amount;

        if (Amount <= 0 || (Amount % 5 != 0))
        {
            cout << "Invalid amount. Enter an amount multiple of 5's.\n";
            continue;
        }

        if (Amount > CurrentAccount.AccountBalance)
        {
            cout << "\nAmount exceeds the balance, you can withdraw up to: "
                << CurrentAccount.AccountBalance << endl;
        }
        break;

    } while (true);

   
    char Confirm;
    cout << "\nAre you sure you want to withdraw " << Amount << "? (y/n): ";
    cin >> Confirm;

    if (toupper(Confirm) == 'Y')
    {
        
        if (DepositBalanceToClientByAccountNumber(CurrentAccount.AccountNumber, Amount * -1, vClients))
        {
            cout << "\nTransaction completed successfully.\n";
            SaveCleintsDataToFile(ClientsFileName, vClients);
            cout << "Your new balance is: " << CurrentAccount.AccountBalance << endl;
        }
        else
        {
            cout << "\nError: Client not found.\n";
        }
    }
    else
    {
        cout << "\nTransaction canceled.\n";
    }

    system("pause");
}
// deposit 

// CheckBalance
void ShowCheckBalanceScreen()
{
    cout << "\n===========================================\n";
    cout << "\tCheck Balance Screen";
    cout << "\n===========================================\n";

    cout << "\nYour Balance is: " << CurrentAccount.AccountBalance << endl;
}

void GobackToATMmenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    Show_ATM_MenueScreen();

}
void PerformATMmenuScreen(enATM_MenueOptions Option)
{
    switch (Option)
    {
    case enATM_MenueOptions::QuickWithdraw:
        system("cls");
        QuickWithdrawScreen();
        GobackToATMmenue();
        break;
    case enATM_MenueOptions::NormalWithdraw:
        system("cls");
        ShowNormalWithdraw();
        GobackToATMmenue();
        break;
    case enATM_MenueOptions::Deposit:
        system("cls");
        ShowDepositScreen();
        GobackToATMmenue();
        break;
    case enATM_MenueOptions::CheckBalance:
        system("cls");
        ShowCheckBalanceScreen();
        GobackToATMmenue();
        break;
    case enATM_MenueOptions::enLogout:
        Login();
    }
}
void Show_ATM_MenueScreen()
{
    short option = 0;
    do
    {
    system("cls");
    cout << "==============================================\n";
    cout << "\t\tATM Main Menue Screen\n";
    cout << "==============================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";
    cout << "Entet Option from [1] to [5]: ";
    cin >> option;

    } while (option < 1 || option > 5);
    PerformATMmenuScreen((enATM_MenueOptions)option);
    
}
bool FindAccountByAccountNumberAndPinCode(string Account, string PinCode, sClient& Client)
{
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == Account && C.PinCode == PinCode)
        {
            Client = C;
            return true;
        }

    }
    return false;
}
bool LoadClientInfo(string Account, string PinCode)
{

    if (FindAccountByAccountNumberAndPinCode(Account, PinCode, CurrentAccount))
        return true;
    else
        return false;
}
void Login()
{
    string AccountNumber, PinCode;
    bool LoginFaild = false;

    do
    {

        system("cls");

        cout << "\n_________________________________________\n";
        cout << "\tLogin Screen";
        cout << "\n_________________________________________\n";

        if (LoginFaild)
        {
            cout << "\nInvalid AccountNumber/PinCode!\n";
        }

        cout << "Enter Account Number: ";
        getline(cin >> ws, AccountNumber);

        cout << "Enter Pin code: ";
        getline(cin, PinCode);

        LoginFaild = !LoadClientInfo(AccountNumber, PinCode);

    } while (LoginFaild);
    Show_ATM_MenueScreen();
}
int main()
{
    Login();
    system("pause>0");
    return 0;
}