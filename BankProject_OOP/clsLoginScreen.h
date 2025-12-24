#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "clsDate.h"
#include "Global.h"
clsUser CurrentUser = clsUser::Find("", "");

class clsLoginScreen : protected clsScreen
{
	
public:

	static bool ShowLoginScreen()
	{
		_DrawScreenHeader("\n\t        Login Screen\n");
		short NumberOfAttempts = 3;

		while (NumberOfAttempts != 0) {

			cout << "\nPlease Enter Username : ";
			string UserName = clsInputValidate<string>::ReadString();
			cout << "Please Enter Password : ";
			string Password = clsInputValidate<string>::ReadString();

			clsUser User = clsUser::Find(UserName, Password);

			if (User.IsEmpty() == false) {

				CurrentUser = User;
				CurrentUser.RegsterLogin();

				clsMainScreen::ShowMainMenue();
				return true;
			}
			
			NumberOfAttempts--;
			cout << "\nInvalild Username/Password!\n";
			cout << "You Have " << NumberOfAttempts << " Trails To Login.\n";
		}
		cout << "\nYou Are Locked After 3 Filed Trails :( " << endl;
		return false;
		





		// ANOTHER METHOD ....
		/*do
		{
			cout << "\nPlease Enter Username : ";
			string UserName = clsInputValidate::ReadString();
			cout << "\nPlease Enter Password : ";
			string Password = clsInputValidate::ReadString();

			clsUser User = clsUser::Find(UserName, Password);

			if (User.IsUserExist(UserName)) {

				clsMainScreen::ShowMainMenue();
				CurrentUser = User;
				Answor = false;
			}
			else
				cout << "\nInvalild Username/Password!\n";


		} while (Answor);*/
	}
};

