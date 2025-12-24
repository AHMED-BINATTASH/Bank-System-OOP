#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>
class clsListCurrenciesScreen : protected clsScreen
{

	static void _PrintCountry(clsCurrency Currency)
	{
		cout << "|" << left << setw(30) << Currency.Country();
		cout << "|" << left << setw(10) << Currency.CurrencyCode();
		cout << "|" << left << setw(40) << Currency.CurrencyName();
		cout << "|" << left << setw(10) << Currency.Rate();
	}

public:

	static void ShowListCurrencies()
	{

		vector<clsCurrency>vCurrenciesData = clsCurrency::GetCurrencyList();
		_DrawScreenHeader("\t\tBank System");
		cout << "\n\n\t\t\t\t\t(" << vCurrenciesData.size() << ") Currency(s).\n";
		cout << "\n-------------------------------------------------------------------------------------------\n";
		cout << "|" << left << setw(30) << "Country";
		cout << "|" << left << setw(10) << "Code";
		cout << "|" << left << setw(40) << "Name";
		cout << "|" << left << setw(10) << "Rate";
		cout << "\n-------------------------------------------------------------------------------------------\n";

		if (vCurrenciesData.size() == 0) {

			cout << "\nThere aren't Currency(s)\n";
		}
		else
		{
			for (clsCurrency& C : vCurrenciesData) {

				_PrintCountry(C);
				cout << endl;
			}
		}
		cout << "-------------------------------------------------------------------------------------------\n";
	}
};

