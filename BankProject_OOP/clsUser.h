#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>
using namespace std;

class clsUser : public clsPerson
{
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;

	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkeForDelete = false;
	
	static clsUser _ConvertLineToUserObject(string Line, string Seperator = "#//#")
	{
		vector<string>vString = clsString::Split(Line, Seperator);
		return clsUser(enMode::UpdateMode, vString[0], vString[1], vString[2], vString[3],
			vString[4], clsUtil::DecryptText(vString[5]), stoi(vString[6]));
	}
	static string _ConvertUserObjectToLine(clsUser User, string Seprater = "#//#")
	{
		return User.FirstName + Seprater + User.LastName + Seprater + User.Email + Seprater + User.Phone +
			Seprater + User.UserName + Seprater + clsUtil::EncryptText(User.Password) + Seprater + to_string(User._Permissions);
	}
	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static vector<clsUser> _LodaUsersDateFromFile(string FileName)
	{
		vector<clsUser> vUsers;

		fstream MyFile;
		MyFile.open(FileName, ios::in);


		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);

				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return vUsers;
	}
	static void _SaveDataToFile(vector<clsUser> vClient)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);

		if (MyFile.is_open()) {

			string DateLine;
			for (clsUser& C : vClient) {

				if (C._MarkeForDelete == false) {

					DateLine = _ConvertUserObjectToLine(C);
					MyFile << DateLine << endl;
				}
			}

			MyFile.close();
		}
	}
	void _AddDataLineToFile(string DataLine , string FileName = "Users.txt")
	{
		fstream MyFile;
		MyFile.open(FileName, ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << DataLine << endl;

			MyFile.close();
		}
	}
	void _Update()
	{
		vector<clsUser> vUsers = _LodaUsersDateFromFile("Users.txt");

		for (clsUser& C : vUsers) {

			if (C.UserName == UserName) {

				C = *this;
				break;
			}
		}
		_SaveDataToFile(vUsers);
	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	// Forward Declaration for _ConvertLineToRecord to be access
	struct stLoginRegisterRecord;
	static stLoginRegisterRecord _ConvertLineToRecord(string Line, string Seperator = "#//#")
	{
		vector<string>vString = clsString::Split(Line, Seperator);
		stLoginRegisterRecord Record;

		Record.DateTime = vString[0];
		Record.Username = vString[1];
		Record.Password = clsUtil::DecryptText(vString[2]);
		Record.Permissions = stoi(vString[3]);

		return Record;
	}

public:

	enum enPermissions{enAll =-1,enShowClientScreen=1,enAddNewClient=2,enDeleteClient=4,enUpdateClient=8,enFindClient=16,enTransactions=32,enManageUser=64,enLoginRegister=128};
	struct stLoginRegisterRecord
	{
		string DateTime;
		string Username;
		string Password;
		int Permissions;
	};
	clsUser(enMode Mode,string FirstName, string LastName, string Email, string Phone,
		string UserName,string Password,int Permissions):clsPerson(FirstName,LastName,Email,Phone)
	{
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}
	bool CheckAccessPermissions(enPermissions Permissin)
	{
		if (this->Permissions == enPermissions::enAll)
			return true;

		 if ((Permissin & this->Permissions) == Permissin)
			 return true;
		 else
			 return false;
	}
	string GetUsetName()
	{
		return _UserName;
	}
	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}
	__declspec(property(get = GetUsetName, put = SetUserName))string UserName;
	string GetPassword()
	{
		return _Password;
	}
	void SetPassword(string Password)
	{
		_Password = Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword))string Password;
	int GetPermissions()
	{
		return _Permissions;
	}
	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions))int Permissions;
	static clsUser Find(string UserName)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);


		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName) {

					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}
	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);


		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName && User.Password == Password) {

					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();
	}

	enum enSaveResult { enFaildEmptyObject = 0, enSucceeded = 1, enFalidUserNameExists = 2 };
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

			if (clsUser::IsUserExist(_UserName))
			{
				return enSaveResult::enFalidUserNameExists;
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
	static clsUser GetAddNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}
	bool Delete()
	{
		vector<clsUser>vUsers = _LodaUsersDateFromFile("Users.txt");

		for (clsUser& C : vUsers) {

			if (C.UserName == _UserName) {

				C._MarkeForDelete = true;
				break;
			}
		}

		_SaveDataToFile(vUsers);
		// to make object empty, because i deleted from file and i want delete it from vector
		*this = _GetEmptyUserObject();

		return true;

	}
	static vector<clsUser> GetUsersList()
	{
		return _LodaUsersDateFromFile("Users.txt");
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	static bool IsUserExist(string Usernamw)
	{
		clsUser User = clsUser::Find(Usernamw);
		return (!User.IsEmpty());
	}
	void RegsterLogin(string delim = "#//#")
	{
		string Record = clsDate::GetSystemDateTimeToString() + delim + UserName + delim + clsUtil::EncryptText(Password) + delim + to_string(Permissions);
		_AddDataLineToFile(Record, "LoginRegester.txt");
	}
	
	static vector<stLoginRegisterRecord> GetLoginRegisterList()
	{
		vector<stLoginRegisterRecord>vRecords;
		stLoginRegisterRecord LoginRegisterRecord;
		fstream MyFile;
		MyFile.open("LoginRegester.txt", ios::in);
	
		if (MyFile.is_open()) {
	
			string Line;
			while (getline(MyFile, Line))
			{
				LoginRegisterRecord = _ConvertLineToRecord(Line, "#//#");
				vRecords.push_back(LoginRegisterRecord);
			}
			MyFile.close();
		}
		return vRecords;
	}
};

