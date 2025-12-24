#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsUpdateUserScreen : protected clsScreen
{
private:
    static short _ReadPermissions()
    {
        short Permissions = 0;

        char Answor = 'n';
        cout << "\nDo You Want To Give Full Access [Y/N] ? ";
        cin >> Answor;

        if (toupper(Answor) == 'Y') {

            return -1;
        }
        else
        {
            cout << "\nDo You Want To Give Access To : \n";
            cout << "\nShow Client Screen [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enShowClientScreen;
            }
            cout << "\nAdd New Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enAddNewClient;
            }
            cout << "\nDelete Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enDeleteClient;
            }
            cout << "\nUpdate Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enUpdateClient;
            }
            cout << "\nFind Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enFindClient;
            }
            cout << "\nTransactions Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enTransactions;
            }
            cout << "\nManage User Clinet [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enManageUser;
            }
            cout << "\nShow Login Register [Y/N] ? ";
            cin >> Answor;
            if (toupper(Answor) == 'Y')
            {
                Permissions += clsUser::enPermissions::enLoginRegister;
            }
        }
        return Permissions;
    }
    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\nEnter First Name : ";
        User.FirstName = clsInputValidate<string>::ReadString();
        cout << "\nEnter Last Name : ";
        User.LastName = clsInputValidate<string>::ReadString();
        cout << "\nEnter Email : ";
        User.Email = clsInputValidate<string>::ReadString();
        cout << "\nEnter Phone : ";
        User.Phone = clsInputValidate<string>::ReadString();
        cout << "\nEnter Password : ";
        User.Password = clsInputValidate<string>::ReadString();
        User.Permissions = _ReadPermissions();
    }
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

    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\n\t   Update User Screen\n");

        cout << "Please Enter Username : ";
        clsUser User = clsUser::Find(clsInputValidate<string>::ReadString());

        while (User.IsEmpty() == true)
        {
            cout << "Username is Not Found, Choose Another One : ";
            User = clsUser::Find(clsInputValidate<string>::ReadString());
        }
        _PrintUserInfo(User);
        cout << "\n\nUpdate User : \n";
        cout << "------------------------\n";
        _ReadUserInfo(User);

        clsUser::enSaveResult Result;

        // to save User info in file
        Result = User.Save();

        switch (Result)
        {
        case clsUser::enFaildEmptyObject:
            cout << "\nError User was not saved because it is Empty :( \n";
            break;
        case clsUser::enSucceeded:
            cout << "\nUser Updated Successfuly :) \n";
            _PrintUserInfo(User);
            break;
        }

    }
};

