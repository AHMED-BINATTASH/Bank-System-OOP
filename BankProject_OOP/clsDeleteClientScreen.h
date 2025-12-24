#pragma once
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen : protected clsScreen
{
private:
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
    static void ShowDeleteClientScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::enDeleteClient)) {

            return;
        }
        _DrawScreenHeader("\n\t    Delete Client Screen\n");
        cout << "Please Enter Account Number : ";
        string AccountNumber = clsInputValidate<string>::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccountNumber is Not Found, Choose Another One : ";
            AccountNumber = clsInputValidate<string>::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        cout << "\nAre You Sure Do You Want To Delete This Client [Y/N] ? ";
        char Answre = ' ';
        cin >> Answre;
        if (toupper(Answre) == 'Y')
        {
            if (Client.Delete())
            {
                cout << "\nDeleted Successfully :)\n";
                _PrintClientInfo(Client);
            }
            else
            {
                cout << "\nError Clinet Was Not Deleted\n";
            }
        }
    }

};

