#pragma once
#include <iostream>
#include "clsDate.h"
#include "clsPeriod.h"
using namespace std;

template <typename T>

class clsInputValidate
{
public:

	/*static bool IsNumberBetween(T Number, T From, T To)
	{
		return (Number >= From && Number <= To);
	}
	static bool IsNumberBetween(T Number, T From, T To)
	{
		return (Number >= From && Number <= To);
	}
	static bool IsDateBetween(clsDate D1, clsDate D2, clsDate D3)
	{
		clsPeriod P(D2, D3);
		if (clsPeriod::IsDateWithinPeriod2(P, D1))
			return true;

		return false;
	}*/
	/*static T ReadNumber(T Messagge)
	{
		cout << Messagge;
		T Number;
		cin >> Number;

		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << Messagge;
			cin >> Number;
		}

		return Number;
	}
	static T ReadTNumberBetween(T From, T To, T Message)
	{
		T Number;
		cout << Message;
		cin >> Number;

		while (Number < From || Number > To)
		{
			cout << Message;
			cin >> Number;
		}
		return Number;
	}
	static T ReadTNumberBetween(T From, T To, T Message)
	{
		T Number;
		cout << Message;
		cin >> Number;

		while (Number < From || Number > To)
		{
			cout << Message;
			cin >> Number;
		}
		return Number;
	}
	static double ReadDoubleNumber(string Message)
	{
		cout << Message;
		double Number;
		cin >> Number;

		while (cin.fail())
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << Message;
			cin >> Number;
		}

		return Number;
	}
	static T ReadTNumberBetween(T From, T To, T Message)
	{
		T Number;
		cin >> Number;

		while (Number < From || Number > To)
		{
			cout << Message;
			cin >> Number;
		}
		return Number;
	}
	static bool IsValidDate(clsDate Date)
	{
		return clsDate::IsValideDate(Date);
	}
	static string ReadString()
	{
		string S1 = "";
		getline(cin >> ws, S1);
		return S1;
	}*/

		static bool IsNumberBetween(short Number, short From, short To)
		{
			if (Number >= From && Number <= To)
				return true;
			else
				return false;
		}

		static bool IsNumberBetween(int Number, int From, int To)
		{
			if (Number >= From && Number <= To)
				return true;
			else
				return false;

		}

		static bool IsNumberBetween(float Number, float From, float To)
		{
			if (Number >= From && Number <= To)
				return true;
			else
				return false;
		}

		static bool IsNumberBetween(double Number, double From, double To)
		{
			if (Number >= From && Number <= To)
				return true;
			else
				return false;
		}

		static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
		{
			//Date>=From && Date<=To
			if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EquelDate2(Date, From))
				&&
				(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EquelDate2(Date, To))
				)
			{
				return true;
			}

			//Date>=To && Date<=From
			if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EquelDate2(Date, To))
				&&
				(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EquelDate2(Date, From))
				)
			{
				return true;
			}

			return false;
		}

		static T ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n")
		{
			T Number;
			while (!(cin >> Number)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << ErrorMessage;
			}
			return Number;
		}

		static T ReadIntNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again:\n")
		{
			cout << ErrorMessage;
			T Number = ReadIntNumber();

			while (!IsNumberBetween(Number, From, To))
			{
				cout << ErrorMessage;
				Number = ReadIntNumber();
			}
			return Number;
		}
		static T ReadShortNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again:\n")
		{
			cout << ErrorMessage;
			T Number = ReadIntNumber();

			while (!IsNumberBetween(Number, From, To))
			{
				cout << ErrorMessage;
				Number = ReadIntNumber();
			}
			return Number;
		}
		static T ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n")
		{
			T Number;
			while (!(cin >> Number)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << ErrorMessage;
			}
			return Number;
		}

		static T ReadDblNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again:\n")
		{
			T Number = ReadDblNumber();

			while (!IsNumberBetween(Number, From, To)) {
				cout << ErrorMessage;
				Number = ReadDblNumber();
			}
			return Number;
		}

		static bool IsValideDate(clsDate Date)
		{
			return	clsDate::IsValidDate(Date);
		}

		static string ReadString()
		{
			string S1 = "";
			getline(cin >> ws, S1);
			return S1;
		}

};

