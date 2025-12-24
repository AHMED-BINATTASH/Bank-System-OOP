#pragma once
#include <iomanip>
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsUpdateClientScreen : protected clsScreen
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
    static void ShowUpdateClientScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::enUpdateClient)) {

            return;
        }
        _DrawScreenHeader("\n\t   Update Client Screen\n");

        cout << "Please Enter Client Account Number : ";
        clsBankClient Client = clsBankClient::Find(clsInputValidate<string>::ReadString());

        while (Client.IsEmpty() == true)
        {
            cout << "Account Number is Not Found, Choose Another One : ";
            Client = clsBankClient::Find(clsInputValidate<string>::ReadString());
        }
        _PrintClientInfo(Client);
        cout << "\n\nUpdate Client : \n";
        cout << "------------------------\n";
        _ReadClientInfo(Client);

        clsBankClient::enSaveResult Result;

        // to save client info in file
        Result = Client.Save();

        switch (Result)
        {
        case clsBankClient::enFaildEmptyObject:
            cout << "\nError account was not saved because it is Empty :( \n";
            break;
        case clsBankClient::enSucceeded:
            cout << "\nAccount Updated Successfuly :) \n";
            _PrintClientInfo(Client);
            break;
        }

    }
};

