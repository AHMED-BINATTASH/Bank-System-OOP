#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsString.h";
class clsUpdateRateScreen : protected clsScreen
{
private:

	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nCurrency Card : \n\n";
		cout << "--------------------------------\n";
		cout << "Country    : " << Currency.Country() << endl;
		cout << "Code       : " << Currency.CurrencyCode() << endl;
		cout << "Name       : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) = : " << Currency.Rate() << endl;
		cout << "--------------------------------\n\n";
	}
	static void _UpdateRate(clsCurrency Currency)
	{
		float Rate;
		char Answor;
		cout << "\nAre You Sure You Want To Update Rate Of This Currency [Y/N] ? ";
		cin >> Answor;

		if (toupper(Answor) == 'Y') {

			cout << "\nUpdate Currency Rate : \n\n";
			cout << "-----------------------------\n\n";
			cout << "Enter New Rate : ";
			cin >> Rate;
			Currency.UpdataRate(Rate);
			cout << "\nCurrency Rate Updated Successfully.\n\n";
			_PrintCurrency(Currency);
		}
	}
public:

	static void ShowUpdateRate()
	{
		_DrawScreenHeader("\t\tUpdate Rate Screen");

		string CurrencyCode;
		cout << "\nPlease Enter Currency Code : ";
		cin >> CurrencyCode;

		CurrencyCode = clsString::UpperSentence(CurrencyCode);

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		while (Currency.IsCurrencyEmpty()) {

			cout << "\nThere isn't Currency By [" << CurrencyCode << "] Code!\n";
			cout << "\nPlease Enter Currency Code : ";
			cin >> CurrencyCode;
		}
		
		_PrintCurrency(Currency);
		_UpdateRate(Currency);		
	}
};

