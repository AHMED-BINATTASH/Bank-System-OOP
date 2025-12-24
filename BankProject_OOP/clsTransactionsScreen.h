#pragma once
#include <iomanip>
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsMainScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
using namespace std;
class clsTransactionsScreen : protected clsScreen
{
private:
    enum enTransactionsOptoins{ Deposit =1, Withdraw=2, TotalBalances=3,Transfer=4,TransferLog=5, MainMenue=6};
    static short _ReadTransactionsMunueOptions()
    {
        short Option = clsInputValidate<short>::ReadShortNumberBetween(1, 6, "Choose What Do You Want To Do From [1,6] ? ");
        return Option;
    }
    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalancesScreen()
    {
        clsTotalBalancesScreen::ShowTotalBalances();
    }
    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }
    static void _ShowTransferLogScreen()
    {
        clsTransferLogScreen::ShowTransferLogScreen();
    }
    static void _GoBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause>0");
        ShowTransactionsMenue();
    }
    static void _PerformTransactionsMenueOptions(enTransactionsOptoins Option)
    {
        switch (Option)
        {
        case clsTransactionsScreen::Deposit:
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        case clsTransactionsScreen::Withdraw:
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenue();
            break;
        case clsTransactionsScreen::TotalBalances:
            system("cls");
            _ShowTotalBalancesScreen();
            _GoBackToTransactionsMenue();
            break;
        case clsTransactionsScreen::Transfer:
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenue();
        case clsTransactionsScreen::TransferLog:
            system("cls");
            _ShowTransferLogScreen();
            _GoBackToTransactionsMenue();
        case clsTransactionsScreen::MainMenue:
            break;
        default:
            break;
        }
    }
public : 
    static void ShowTransactionsMenue()
    {

        if (!CheckAccessRights(clsUser::enPermissions::enTransactions)) {

            return;
        }
        system("cls");
        _DrawScreenHeader("\t    Bank System");

        cout << "===========================================\n";
        cout << "\t    Transactions Menue\n";
        cout << "===========================================\n";
        cout << "\t[1] Deposit.\n";
        cout << "\t[2] Withdraw.\n";
        cout << "\t[3] Total Balances.\n";
        cout << "\t[4] Transfer.\n";
        cout << "\t[5] Transfer Log.\n";
        cout << "\t[6] Main Menue.\n";
        cout << "===========================================\n";

        _PerformTransactionsMenueOptions((enTransactionsOptoins)_ReadTransactionsMunueOptions());
    }
};

