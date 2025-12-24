#pragma once
#include <iomanip>
#include <iostream>
#include <vector>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsFindClientScreen : protected clsScreen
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
	static void ShowFindClientScreen()
	{

        if (!CheckAccessRights(clsUser::enPermissions::enFindClient)) {

            return;
        }
        _DrawScreenHeader("\n\t   Find Client Screen\n");
        cout << "Please Enter Account Number : ";
        string AccountNumber = clsInputValidate<string>::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number is Not Found, Choose Another One : ";
            AccountNumber = clsInputValidate<string>::ReadString();
        }
		clsBankClient Client = clsBankClient::Find(AccountNumber);

        if (!Client.IsEmpty())
            cout << "\nClint Found :)\n";
        else
            cout << "\nClint Was Not Found :(\n";
        
        _PrintClientInfo(Client);
	}
};

