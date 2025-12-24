#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
class clsFindCurrencyScreen : protected clsScreen
{
private:

	enum enFindOption{eByCode=1,eByCountry=2};
	static short _ReadFindOption()
	{
		short Option = clsInputValidate<short>::ReadShortNumberBetween(1, 2, "\nFind By : [1] Code Or [2] Country ? ");
		return Option;
	}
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
	static void _FindByCode()
	{
		cout << "\nPlease Enter Code Name : ";
		string Code = clsInputValidate<string>::ReadString();

		clsCurrency Currency = clsCurrency::FindByCode(Code);

		if (Currency.IsCurrencyEmpty())
		{
			cout << "\nThere isn't Currency By [" << Code << "] Code!\n";
		}
		else
		{
			cout << "\n\nCurrency Found :-)\n\n";
			_PrintCurrency(Currency);
		}
	}
	static void _FindByCountry()
	{
		cout << "\nPlease Enter Country Name : ";
		string Country = clsInputValidate<string>::ReadString();

		clsCurrency Currency = clsCurrency::FindByCountry(Country);

		if (Currency.IsCurrencyEmpty())
		{
			cout << "\nThere isn't Currency By [" << Country << "] Country!\n";
			
		}
		else
		{
			cout << "\n\nCurrency Found :-)\n\n";
			_PrintCurrency(Currency);
		}
	}
	static void _FindOption(enFindOption Option)
	{
		switch (Option)
		{
		case clsFindCurrencyScreen::eByCode:
			_FindByCode();
			break;
		case clsFindCurrencyScreen::eByCountry:
			_FindByCountry();
			break;
		}
	}

public:

	static void ShowFindCurrency()
	{
		_DrawScreenHeader("\t\tFind Currency Screen");
		_FindOption((enFindOption)_ReadFindOption());
	}
};

