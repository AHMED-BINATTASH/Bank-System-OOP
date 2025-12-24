#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "Global.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};
	enMode _Mode;

	//static string _ClientsFile = "Clients.txt";
	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	bool _MarkeForDelete = false;

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#")
	{
		vector<string>vString = clsString::Split(Line, Seperator);
		return clsBankClient(enMode::UpdateMode, vString[0], vString[1], vString[2], vString[3],
			vString[4],vString[5], stod(vString[6]));
	}
	static string _ConvertClientObjectToLine(clsBankClient Client,string Seprater = "#//#")
	{
		return Client.FirstName + Seprater + Client.LastName + Seprater + Client.Email + Seprater +Client.Phone + Seprater + Client.AccountNumber() + Seprater + Client.PinCode + Seprater + to_string(Client.AccountBalance);
	}
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static vector<clsBankClient> _LodaClientsDateFromFile(string FileName)
	{
		vector<clsBankClient> vClients;

		fstream MyFile;
		MyFile.open(FileName, ios::in);


		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return vClients;
	}
	static void _SaveDataToFile(vector<clsBankClient> vClient)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		if (MyFile.is_open()) {

			string DateLine;
			for (clsBankClient& C : vClient) {

				if (C._MarkeForDelete == false) {

					DateLine = _ConvertClientObjectToLine(C);
					MyFile << DateLine << endl;
				}
			}

			MyFile.close();
		}
	}
	void _AddDataLineToFile(string DataLine,string FileName = "Clients.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << DataLine << endl;

			MyFile.close();
		}
	}
	static void _AddTransferLineToFile(string DataLine, string FileName = "Clients.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << DataLine << endl;

			MyFile.close();
		}
	}
	string _PreperTransferLogRecord(double Amount,clsBankClient ReceivingClient,string Separator = "#//#")
	{
		string TransferLogRecord = clsDate::GetSystemDateTimeToString() + Separator + AccountNumber() + Separator + ReceivingClient.AccountNumber()
			+ Separator + to_string(Amount) + Separator + to_string(AccountBalance) + Separator + to_string(ReceivingClient.AccountBalance) + Separator + CurrentUser.UserName;

		return TransferLogRecord;
	}
	void _RegisterTransferLog(double Amount,clsBankClient ReceivingClient)
	{
		string DataLine = _PreperTransferLogRecord(Amount, ReceivingClient);

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << DataLine << endl;

			MyFile.close();
		}
	}
	void _Update()
	{
		vector<clsBankClient> vClients = _LodaClientsDateFromFile("Clients.txt");

	    for (clsBankClient& C : vClients) {
	    
			if (C.AccountNumber() == AccountNumber()) {

				C = *this;
				break;
			}
	    }
		_SaveDataToFile(vClients);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}
	struct stTransferLogData;
	static stTransferLogData _ConvertTransferLogLineToRecord(string TransferLogLine)
	{
		vector<string>vTransferLogData = clsString::Split(TransferLogLine, "#//#");
		stTransferLogData TransferLogData;

		TransferLogData.DateTime = vTransferLogData[0];
		TransferLogData.SourceAccountNumber = vTransferLogData[1];
		TransferLogData.DestinationAccountNumber = vTransferLogData[2];
		TransferLogData.Amount = stod(vTransferLogData[3]);
		TransferLogData.SourceAccountBalance = stod(vTransferLogData[4]);
		TransferLogData.DestinationAccountBalance = stod(vTransferLogData[5]);
		TransferLogData.Username = vTransferLogData[6];

		return TransferLogData;
	}


public:

	clsBankClient(enMode Mode,string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName,LastName,Email,Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}
	string AccountNumber()
	{
		return _AccountNumber;
	}
	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}
	string GetPinCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
	void SetAccountBalance(double AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}
	double GetAccountBalancel()
	{
		return _AccountBalance;
	}
	__declspec(property(get = GetAccountBalancel, put = SetAccountBalance)) double AccountBalance;
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	static clsBankClient Find(string AcountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile,Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AcountNumber) {

					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
	static clsBankClient Find(string AcountNumber,string PinCode)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);


		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AcountNumber && Client.PinCode == PinCode) {

					MyFile.close();
					return Client;
				}
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}
   
    static bool IsClientExist(string AcountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AcountNumber);
		return (!Client.IsEmpty());
	}
	/*static bool IsClientExist(string AccountNumber)
	{

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}*/


	enum enSaveResult { enFaildEmptyObject = 0, enSucceeded = 1 ,enFalidAccountNumberExists=2};
	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{

			if (IsEmpty()) {
				return enSaveResult::enFaildEmptyObject;
			}
			break;
		}

		case enMode::UpdateMode:
		{

			_Update();
			return enSaveResult::enSucceeded;
			break;
		}
		case enMode::AddNewMode:
		{

			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResult::enFalidAccountNumberExists;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResult::enSucceeded;
			}
			break;
		}
		}
	}
	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}
	bool Delete()
	{
		vector<clsBankClient>vClients = _LodaClientsDateFromFile("Clients.txt");

		for (clsBankClient& C : vClients) {

			if (C.AccountNumber() == _AccountNumber) {

				C._MarkeForDelete = true;
				break;
			}
		}

		_SaveDataToFile(vClients);
		// to make object empty, because i deleted from file and i want delete it from object
		*this = _GetEmptyClientObject();

		return true;

	}
	static vector<clsBankClient> GetClientsList()
	{
		return _LodaClientsDateFromFile("Clients.txt");
	}
	static double GetTotalBalances()
	{
		double TotalBalances = 0;
		vector<clsBankClient>vClients = _LodaClientsDateFromFile("Clients.txt");

		for (clsBankClient& C : vClients) {

			TotalBalances += C.AccountBalance;
		}
		return TotalBalances;
	}
	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}
	bool Withdraw(double Amount)
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
	}
	bool Transfer(int Amount, clsBankClient & ReceivingClient) 
	{

		if (Amount > _AccountBalance) {

			return false;
		}
		else
		{
			Withdraw(Amount);
			ReceivingClient.Deposit(Amount);
			_RegisterTransferLog(Amount, ReceivingClient);
			return true;
		}
	}
	struct stTransferLogData
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		double Amount;
		double SourceAccountBalance;
		double DestinationAccountBalance;
		string Username;
	};
	static vector<stTransferLogData>GetTransferLogDataFromFile()
	{
		vector<stTransferLogData>vTransferLogData;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);

		if (MyFile.is_open()) {
			
			string Line;

			while (getline(MyFile,Line))
			{
				stTransferLogData Data = _ConvertTransferLogLineToRecord(Line);
				vTransferLogData.push_back(Data);
			}

			MyFile.close();
		}

		return vTransferLogData;
	}
	
};

