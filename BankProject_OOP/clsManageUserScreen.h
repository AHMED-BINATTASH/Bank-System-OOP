#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
using namespace std;

class clsManageUserScreen : clsScreen
{
private:
    enum enManageUserOptoins{enListUsers=1,enAddNewUser=2,enDeleteUser=3,enUpdateUser=4,enFindUser=5,enMainMenue=6};
    static short _ReadManageUsersMunueOptions()
    {
        short Option = clsInputValidate<short>::ReadShortNumberBetween(1, 6, "Choose What Do You Want To Do From [1,6] ? ");
        return Option;
    }
    static void _GoBackToManageUserMenue()
    {
        cout << "\n\nPress any key to go back to Manage Users Menue...";
        system("pause>0");
        ShowManageUserMenue();
    }
    static void _ShowListUsersScreen()
    {
        clsListUsersScreen::ShowUsersList();
    }
    static void _ShowAddNewUserScreen()
    {
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }
    static void _ShowDeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }
    static void _ShowUpdateUserScreen()
    {
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }
    static void _ShowFindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
    }
    static void _PerformManageUserMenueOptions(enManageUserOptoins Option)
    {
        switch (Option)
        {
        case clsManageUserScreen::enListUsers:
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUserMenue();
            break;
        case clsManageUserScreen::enAddNewUser:
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUserMenue();
            break;
        case clsManageUserScreen::enDeleteUser:
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUserMenue();
            break;
        case clsManageUserScreen::enUpdateUser:
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUserMenue();
            break;
        case clsManageUserScreen::enFindUser:
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUserMenue();
            break;
        case clsManageUserScreen::enMainMenue:
            break;
        }
    }
public:

    static void ShowManageUserMenue()
    {

        if (!CheckAccessRights(clsUser::enPermissions::enManageUser)) {

            return;
        }
        system("cls");
        _DrawScreenHeader("\t    Bank System");

        cout << "===========================================\n";
        cout << "\t    Manage User Menue\n";
        cout << "===========================================\n";
        cout << "\t[1] List Users.\n";
        cout << "\t[2] Add New User.\n";
        cout << "\t[3] Delete User.\n";
        cout << "\t[4] Update User.\n";
        cout << "\t[5] Find User.\n";
        cout << "\t[6] Main Menue.\n";
        cout << "===========================================\n";

        _PerformManageUserMenueOptions((enManageUserOptoins)_ReadManageUsersMunueOptions());
    }
};

