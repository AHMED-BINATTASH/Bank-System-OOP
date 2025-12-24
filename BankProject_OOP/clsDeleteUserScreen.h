#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

class clsDeleteUserScreen : protected clsScreen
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
    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\n\t    Delete User Screen\n");
        cout << "Please Enter Username : ";
        string UserName = clsInputValidate<string>::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUsername is Not Found, Choose Another One : ";
            UserName = clsInputValidate<string>::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _PrintUserInfo(User);

        cout << "\nAre You Sure Do You Want To Delete This User [Y/N] ? ";
        char Answre = ' ';
        cin >> Answre;
        if (toupper(Answre) == 'Y')
        {
            if (User.Delete())
            {
                cout << "\nDeleted Successfully :)\n";
                _PrintUserInfo(User);
            }
            else
            {
                cout << "\nError User Was Not Deleted\n";
            }
        }
    }
};

