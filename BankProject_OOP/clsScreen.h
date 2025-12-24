#pragma once
#include <iostream>
#include "clsUser.h"
#include "Global.h"
#include "clsDate.h"
using namespace std;

class clsScreen
{
protected:
	static void _DrawScreenHeader(string Tital, string SubTital = "")
	{
		cout << "===========================================\n";
		cout << Tital << endl;
		cout << SubTital << endl << endl;
		cout << "\tUser : " << CurrentUser.UserName << endl;
		cout << "\tDate : ";
		clsDate::PrintDate(clsDate::GetSystemDate());
		cout << "===========================================\n";
	}
	static bool CheckAccessRights(clsUser::enPermissions Permissions)
	{
		if (!CurrentUser.CheckAccessPermissions(Permissions)) {

			_DrawScreenHeader("\n    Access Denied! Contact Your Admin\n");
			return false;
		}
		return true;
		
	}
};
