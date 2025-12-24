#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

class clsFindUserScreen : protected clsScreen
{
private:

    static void _PrintUserInfo(clsUser User)
    {
        cout << "\nUser Card :";
        cout << "\n_______________________";
        cout << "\nFirstName      : " << User.FirstName;
        cout << "\nLastName       : " << User.LastName;
        cout << "\nFull Name      : " << User.FullName();
        cout << "\nEmail          : " << User.Email;
        cout << "\nPhone          : " << User.Phone;
        cout << "\nUsername       : " << User.UserName;
        cout << "\nPassword       : " << User.Password;
        cout << "\nPermissions    : " << User.Permissions;
        cout << "\n_______________________\n";
    }

public:

    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\n\t   Find User Screen\n");
        cout << "Please Enter Username : ";
        string UserName = clsInputValidate<string>::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUsername is Not Found, Choose Another One : ";
            UserName = clsInputValidate<string>::ReadString();
        }
        clsUser User = clsUser::Find(UserName);

        if (!User.IsEmpty())
            cout << "\nUser Found :)\n";
        else
            cout << "\nUser Was Not Found :(\n";

        _PrintUserInfo(User);
    }
};

