#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

class clsWithdrawScreen : protected clsScreen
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

	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\n\t    Withdraw Screen\n");

		cout << "Please Enter Account Number : ";
		string AccountNumber = clsInputValidate<string>::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "Clinet With [" << AccountNumber << "] Doesn't Exist" << endl;
			cout << "Please Enter Account Number : ";
			AccountNumber = clsInputValidate<string>::ReadString();
		}

		clsBankClient C = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(C);

		double Amount = clsInputValidate<double>::ReadDblNumber("\nPlease Enter Withdraw Amount ? ");

		

		cout << "\nAre You Sure You Want To Perform This Transaction [Y/N] ? ";
		char Answre = 'n';
		cin >> Answre;
		if (toupper(Answre) == 'Y' && C.Withdraw(Amount)) {

			cout << "\nAmount Withdraw Successfully.\n";
			cout << "\nNew Balance Is " << C.AccountBalance << endl;
		}
		else
		{
			cout << "\nCnan't Withdraw, Insuffecient Balance!\n";
			cout << "Amount To Withdraw Is : " << Amount << endl;
			cout << "Your Balance Is : " << C.AccountBalance << endl;
		}
	}
};

