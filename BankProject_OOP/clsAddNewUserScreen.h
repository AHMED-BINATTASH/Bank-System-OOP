#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsInputValidate.h"

class clsAddNewUserScreen : protected clsScreen
{
private:
    static void ReadUserInfo(clsUser& User)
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
public:
    static void ShowAddNewUserScreen()
    {
        _DrawScreenHeader("\n\t    Add New User Screen\n");
        cout << "Please Enter Username : ";
        string UserName = clsInputValidate<string>::ReadString();

        while (clsUser::IsUserExist(UserName))
        {
            cout << "Username is Already Used, Choose Another One : ";
            UserName = clsInputValidate<string>::ReadString();
        }
        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        ReadUserInfo(NewUser);

        clsUser::enSaveResult SaveResult;
        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::enFaildEmptyObject:
            cout << "\nError User Was Not Saved because it's Empty\n";
            break;
        case clsUser::enSucceeded:
            cout << "\nUser Added Successfully :)\n";
            _PrintUserInfo(NewUser);
            break;
        case clsUser::enFalidUserNameExists:
            cout << "\nUser is Already Used!\n";
            break;
        }
    }
};

