#pragma once
#include<iostream>
#include<string>
#include <vector>
#include<fstream>
#include "clsString.h"
using namespace std;
class clsCurrency
{
private:

	enum enMode{EmptyMode=0,UpdateMode=1};

	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static clsCurrency _ConvertCurrencyLineToObject(string DataLine)
	{
		vector<string> vString = clsString::Split(DataLine, "#//#");

		return clsCurrency(enMode::UpdateMode, vString[0], vString[1], vString[2], stof(vString[3]));
	}
	static string _ConvertCurrencyObjectToLine(clsCurrency CurrencyObject,string Separator = "#//#")
	{
		string CurrencyLine = CurrencyObject.Country() + Separator + CurrencyObject.CurrencyCode() + Separator 
			+ CurrencyObject.CurrencyName() + Separator + to_string(CurrencyObject.Rate());

		return CurrencyLine;
	}
	static vector<clsCurrency>_LodaCurrencyDateFromFile()
	{
		vector<clsCurrency>vCurrenciesData;
		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile,Line))
			{
				clsCurrency Data = _ConvertCurrencyLineToObject(Line);
				vCurrenciesData.push_back(Data);
			}
			MyFile.close();
		}

		return vCurrenciesData;
	}
	void _SaveCurrenciesObjectsToFile(vector<clsCurrency>vCurrenciesData)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open()) {

			for (clsCurrency& C : vCurrenciesData)
			{
				string CurrencyLine = _ConvertCurrencyObjectToLine(C);
				MyFile << CurrencyLine << endl;
			}
			MyFile.close();
		}
	}
	static clsCurrency _GetEmptyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}
	void _Updata()
	{
		vector<clsCurrency>vCurrenciesData = _LodaCurrencyDateFromFile();

		for (clsCurrency& C : vCurrenciesData) {

			if (C.CurrencyName() == _CurrencyName) {

				C = *this;
				break;
			}
		}
		_SaveCurrenciesObjectsToFile(vCurrenciesData);
	}

public:

	clsCurrency(enMode Mode, string Country, string Currency, string CurrencyName, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = Currency;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	string Country()
	{
		return _Country;
	}
	string CurrencyCode()
	{
		return _CurrencyCode;
	}
	string CurrencyName()
	{
		return _CurrencyName;
	}
	void UpdataRate(float Rate)
	{
		_Rate = Rate;
		_Updata();
	}
	float Rate()
	{
		return _Rate;
	}
	static vector<clsCurrency>GetAllUSDRate()
	{
		return _LodaCurrencyDateFromFile();
	}
	static clsCurrency GetEmptyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}
	bool IsCurrencyEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
		return (!Currency.IsCurrencyEmpty());
	}
	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperSentence(CurrencyCode);

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertCurrencyLineToObject(Line);

				if (clsString::UpperSentence(Currency.CurrencyCode()) == CurrencyCode) {

					MyFile.close();
					return Currency;
				}
			}
		}
		return GetEmptyObject();
	}
	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperSentence(Country);

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertCurrencyLineToObject(Line);

				if (clsString::UpperSentence(Currency.Country()) == Country) {

					MyFile.close();
					return Currency;
				}
			}
		}
		return GetEmptyObject();
	}
	static vector<clsCurrency>GetCurrencyList()
	{
		return _LodaCurrencyDateFromFile();
	}

	float ConvertToUSD(float Amount)
	{
		return Amount / _Rate;
	}
	float ConvertToAotherCurrency(float Amount,clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode() == "USD") {

			return AmountInUSD;
		}

		return AmountInUSD * Currency2.Rate();
	}
};