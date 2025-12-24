#pragma once
#include "clsScreen.h"
#include "clsUser.h"
#include "clsString.h"
#include <fstream>
#include <iomanip>

class clsLoginRegisterScreen : protected clsScreen
{
	static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord LoginRegisterRecord)
	{
			cout << "" << "| " << setw(35) << left << LoginRegisterRecord.DateTime;
			cout << "| " << setw(20) << left << LoginRegisterRecord.Username;
			cout << "| " << setw(20) << left << LoginRegisterRecord.Password;
			cout << "| " << setw(10) << left << LoginRegisterRecord.Permissions;
	}
public:

	static void ShowLoginRegisterScreen()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissions::enLoginRegister)) {

			return;
		}
		vector<clsUser::stLoginRegisterRecord>vString = clsUser::GetLoginRegisterList();
		_DrawScreenHeader("\n\t  Login Register Screen\n\n");
		cout << "\n\t\t\t\t\t(" << vString.size() << ") Record(s).";

		cout << "" << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << "" << "| " << left << setw(35) << "Date/Time";
		cout << "| " << left << setw(20) << "UserName";
		cout << "| " << left << setw(20) << "Password";
		cout << "| " << left << setw(10) << "Permissions";
		cout << "" << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (vString.size() == 0)
			cout << "\t\t\t\tNo Logins Available In the System!";
		else

			for (clsUser::stLoginRegisterRecord Record : vString)
			{

				_PrintLoginRegisterRecordLine(Record);
				cout << endl;
			}

		cout << "" << "_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
};

