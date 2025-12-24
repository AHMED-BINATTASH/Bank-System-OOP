#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{

	static clsCurrency _ReadCurrency(string Messagge)
	{

		string CurrencyCode;
		cout << Messagge;
		cin >> CurrencyCode;

		CurrencyCode = clsString::UpperSentence(CurrencyCode);

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		while (Currency.IsCurrencyEmpty()) {

			cout << "\nThere isn't Currency By [" << CurrencyCode << "] Code!\n";
			cout << "\nPlease Enter Currency Code : ";
			cin >> CurrencyCode;
		}

		return Currency;
	}
	static void _PrintCurrency(string Message, clsCurrency Currency)
	{
		cout << Message;
		cout << "\n--------------------------------\n";
		cout << "Country    : " << Currency.Country() << endl;
		cout << "Code       : " << Currency.CurrencyCode() << endl;
		cout << "Name       : " << Currency.CurrencyName() << endl;
		cout << "Rate(1$) = : " << Currency.Rate() << endl;
		cout << "--------------------------------\n\n";
	}

	static double ExchangeFromAnyCurrencyToUSD(double Amount,clsCurrency CurrencyFrom)
	{
		return Amount / CurrencyFrom.Rate();
	}

	static void _PrintCalculationResult()
	{
		system("cls");
		_DrawScreenHeader("\tCurrency Calculator Screen");

		clsCurrency CurrencyFrom = _ReadCurrency("\nPlease Enter Currency You Want To Transfer From : ");
		clsCurrency CurrencyTo = _ReadCurrency("\nPlease Enter Currency You Want To Transfer To : ");

		double Amount;
		cout << "\nPlease Enter Amount To Exchange : ";
		cin >> Amount;

		double Result = 0;

		Result = CurrencyFrom.ConvertToUSD(Amount);
		_PrintCurrency("\nConvert From : ", CurrencyFrom);
		cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << Result << " USD\n";

		if (CurrencyTo.CurrencyCode() == "USD") {

			return;
		}

		cout << "\nConverting From USD To : \n";
		_PrintCurrency("\nConvert To : \n", CurrencyTo);
		Result = CurrencyFrom.ConvertToAotherCurrency(Amount, CurrencyTo);
		cout << Amount << " " << CurrencyFrom.CurrencyCode() << " = " << Result << " " << CurrencyTo.CurrencyCode() << endl;
	}
public:

	static void ShowCurrencyCalculator()
	{

		char Answor = 'y';

		while (toupper(Answor) == 'Y')
		{
			_PrintCalculationResult();
		
			cout << "\nDo You Want To Perform Another Calculation [Y/N] ? ";
			cin >> Answor;
		}
	}
};

