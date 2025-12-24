#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUserScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeMenueScreen.h"
#include "clsUser.h"
using namespace std;

class clsMainScreen : protected clsScreen
{
private:
    enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7,LoginRegister=8,eCurrencyExchangeMenue=9, eExit = 10
    };
    static short _ReadMainMunueOptions()
    {
        short Option = clsInputValidate<short>::ReadShortNumberBetween(1, 10, "Choose What Do You Want To Do From [1,10] ? ");
        return Option;
    }
    static void _GoBackToMainMenue()
    {
        cout << "\nPress any key to go back to Main Menue...";
        system("pause>0");
        ShowMainMenue();
    }
    static void _ShowAllClientsScreen()
    {
        clsClientListScreen::ShowClientsListScreen();
    }
    static void _ShowAddNewClientsScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }
    static void _ShowDeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }
    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }
    static void _ShowTransactionsMenue()
    {
        clsTransactionsScreen::ShowTransactionsMenue();
    }
    static void _ShowManageUsersMenue()
    {
        clsManageUserScreen::ShowManageUserMenue();
    }
    static void _Logout()
    {
        CurrentUser = clsUser::Find("","");
    }
    static void _ShowLoginRegister()
    {
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }
    static void _ShowCurrencyExchangeMenueScreen()
    {
        clsCurrencyExchangeMenueScreen::ShowCurrencyExchangeMenue();
    }
    static void _PerformMainMenueOption(enMainMenueOptions Option)
    {
        switch (Option)
        {
        case clsMainScreen::eListClients:
             system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eAddNewClient:
             system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eDeleteClient:
             system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eUpdateClient:
             system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eFindClient:
             system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eShowTransactionsMenue:
             system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::eManageUsers:
             system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;
        case clsMainScreen::LoginRegister:
            system("cls");
            _ShowLoginRegister();
            _GoBackToMainMenue();
        case clsMainScreen::eCurrencyExchangeMenue:
            system("cls");
            _ShowCurrencyExchangeMenueScreen();
            _GoBackToMainMenue();
        case clsMainScreen::eExit:
             system("cls");
            _Logout();
            break;
        default:
            break;
        }
    }


public:

	static void ShowMainMenue()
	{
		system("cls");
		_DrawScreenHeader("\t\tBank System");

        cout << "===========================================\n";
        cout << "\t\tMain Menue\n";
        cout << "===========================================\n";
        cout << "\t[1] Show Client List.\n";
        cout << "\t[2] Add New Client.\n";
        cout << "\t[3] Delete Client.\n";
        cout << "\t[4] Update Client Info.\n";
        cout << "\t[5] Find Client.\n";
        cout << "\t[6] Transactions.\n";
        cout << "\t[7] Manage Users.\n";
        cout << "\t[8] Login Register.\n";
        cout << "\t[9] Currency Exchange.\n";
        cout << "\t[10] Logout.\n";
        cout << "===========================================\n";

        _PerformMainMenueOption((enMainMenueOptions)_ReadMainMunueOptions());

	}
};

