#pragma once
#include <iomanip>
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client)
    {
        cout << "\nEnter First Name : ";
        Client.FirstName = clsInputValidate<string>::ReadString();
        cout << "\nEnter Last Name : ";
        Client.LastName = clsInputValidate<string>::ReadString();
        cout << "\nEnter Email : ";
        Client.Email = clsInputValidate<string>::ReadString();
        cout << "\nEnter Phone : ";
        Client.Phone = clsInputValidate<string>::ReadString();
        cout << "\nEnter PinCode : ";
        Client.PinCode = clsInputValidate<string>::ReadString();
        cout << "\nEnter Account Balance : ";
        Client.AccountBalance = stod(clsInputValidate<string>::ReadString());
    }
    static void _PrintClientInfo(clsBankClient Client)
    {
        cout << "\nClient Card :";
        cout << "\n_______________________";
        cout << "\nFirstName      : " << Client.FirstName;
        cout << "\nLastName       : " << Client.LastName;
        cout << "\nFull Name      : " << Client.FullName();
        cout << "\nEmail          : " << Client.Email;
        cout << "\nPhone          : " << Client.Phone;
        cout << "\nAccount Number : " << Client.AccountNumber();
        cout << "\nPassword       : " << Client.PinCode;
        cout << "\nBalance        : " << Client.AccountBalance;
        cout << "\n_______________________\n";
    }
public:
    static void ShowAddNewClientScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::enAddNewClient)) {

            return;
        }
        _DrawScreenHeader("\n\t    Add New Client Screen\n");
        cout << "Please Enter Account Number : ";
        string AccountNumber = clsInputValidate<string>::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Account Number is Already Used, Choose Another One : ";
            AccountNumber = clsInputValidate<string>::ReadString();
        }
        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResult SaveResult;
        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::enFaildEmptyObject:
            cout << "\nError Account Was Not Saved because it's Empty\n";
            break;
        case clsBankClient::enSucceeded:
            cout << "\nAccount Added Successfully :)\n";
            _PrintClientInfo(NewClient);
            break;
        case clsBankClient::enFalidAccountNumberExists:
            cout << "\nAccount Number is Already Used!\n";
            break;
        }

    }
};

