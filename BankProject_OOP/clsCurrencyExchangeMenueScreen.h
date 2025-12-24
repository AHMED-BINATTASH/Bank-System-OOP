#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListCurrenciesScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"
class clsCurrencyExchangeMenueScreen : protected clsScreen
{
    enum enCurrencyExchangeOptions{ListCurrencies=1,FindCureency=2,UpdateRate=3,CurrencyCalculator=4,MainMenue=5};
    static short _ReadCurrencyExchangeOptions()
    {
        short Option = clsInputValidate<short>::ReadShortNumberBetween(1, 5, "Choose What Do You Want To Do From [1,5] ? ");
        return Option;
    }
    static void _GoBackToCurrencyExchangeMenue()
    {
        cout << "\nPress any key to go back to Currency Exchange Menue...";
        system("pause>0");
        ShowCurrencyExchangeMenue();
    }
    static void _ShowListCurrenciesScreen()
    {
        clsListCurrenciesScreen::ShowListCurrencies();
    }
    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrency();
    }
    static void _ShowUpdateRateScreen()
    {
        clsUpdateRateScreen::ShowUpdateRate();

    }
    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculator();

    }
    static void _PerformCurrencyExchangeOption(enCurrencyExchangeOptions Option)
    {
        switch (Option)
        {
        case clsCurrencyExchangeMenueScreen::ListCurrencies:
            system("cls");
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyExchangeMenue();
            break;
        case clsCurrencyExchangeMenueScreen::FindCureency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyExchangeMenue();
            break;
        case clsCurrencyExchangeMenueScreen::UpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangeMenue();
            break;
        case clsCurrencyExchangeMenueScreen::CurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangeMenue();
            break;
        case clsCurrencyExchangeMenueScreen::MainMenue:
            break;
        }
    }
   
public:

    static void ShowCurrencyExchangeMenue()
    {
        system("cls");
        _DrawScreenHeader("\t\tBank System");
    
        cout << "===========================================\n";
        cout << "\tCurrency Exchange Menue\n";
        cout << "===========================================\n";
        cout << "\t[1] List Currencies.\n";
        cout << "\t[2] Find Currency.\n";
        cout << "\t[3] Update Rate.\n";
        cout << "\t[4] Currency Calculator.\n";
        cout << "\t[5] Main Menue.\n";
        cout << "===========================================\n";

        _PerformCurrencyExchangeOption((enCurrencyExchangeOptions)_ReadCurrencyExchangeOptions());

    }
};

