#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include <fstream>

using namespace std;

class clsUser:public clsPerson
{
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkedForDelete = false;

	static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#") {

		vector<string>vUserData;
		vUserData = clsString::Split(Line, Seperator);

		return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1],
			vUserData[2], vUserData[3], vUserData[4], clsUtil::DecryptText
			(vUserData[5]) , stod(vUserData[6]));

	}


	static clsUser _GetEmptyUserObject() {

		return clsUser(enMode::EmptyMode, "", "",
			"", "", "", "", 0);
	}

	static string _ConvertUserObjectToLine(clsUser User, string Seperator = "#//#") {

		string UserLineRecord = "";

		UserLineRecord += User.FirstName + Seperator;
		UserLineRecord += User.LastName + Seperator;
		UserLineRecord += User.Email + Seperator;
		UserLineRecord += User.Phone + Seperator;
		UserLineRecord += User.UserName + Seperator;
		UserLineRecord += clsUtil::EncryptText(User.Password) + Seperator;
		UserLineRecord += to_string(User.Permissions);

		return UserLineRecord;
	}

	string _PrepareLoginRecord(string Seperator = "#//#") {

		string UserLineRecord = "";


		UserLineRecord += clsDate::GetSystemDateTimeString() + Seperator;
		UserLineRecord += UserName + Seperator;
		UserLineRecord += clsUtil::EncryptText(Password) + Seperator;
		UserLineRecord += to_string(Permissions);

		return UserLineRecord;
	}

	static void _SaveUsersDataToFile(vector<clsUser>_vUsers) {

		fstream MyFile;

		MyFile.open("Users.txt",ios::out);

		string DataLine;

		if (MyFile.is_open()) {

			for (clsUser &U : _vUsers) {

				if (U.MarkedForDeleted() == false) {

					DataLine = _ConvertUserObjectToLine(U);
					MyFile << DataLine << endl;
				}

			}
			MyFile.close();
		}

	}

	void _Update() {

		vector<clsUser>_vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers) {

			if (U.UserName == UserName) {
				U = *this;
				break;
			}
		}
		_SaveUsersDataToFile(_vUsers);
	}

	void _AddNew() {

		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static vector <clsUser>_LoadUsersDataFromFile() {

		fstream MyFile;
		vector<clsUser> _vUsers;
		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {
				
				clsUser User = _ConvertLinetoUserObject(Line);
				_vUsers.push_back(User);
			}
			MyFile.close();
		}
		return _vUsers;
	}


public:

	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64, pLoginRegister = 128
	};

	struct stLoginRegisterRecord {


		string DateAndTime;
		string Username;
		string Password;
		int Permissions;
	};

	clsUser(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string UserName, string Password,
		int Permissions) :clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedForDeleted() {
		return _MarkedForDelete;
	}

	void SetUserName(string UserName) {
		_UserName = UserName;
	}
	
	string GetUserName() {
		return _UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;
	
	void SetPassword(string Password) {
		_Password = Password;
	}
	
	string GetPassword() {
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions) {
		_Permissions = Permissions;
	}
	
	int GetPermissions() {
		return _Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	static clsUser Find(string UserName) {

		fstream MyFile;

		MyFile.open("Users.txt",ios::in);

		if (MyFile.is_open()) {
			
			string Line;

			while (getline(MyFile, Line)) {

				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.UserName == UserName) {
					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();

	}

	static clsUser Find(string UserName, string Password) {

		fstream MyFile;

		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.UserName == UserName && User.Password == Password) {
					MyFile.close();
					return User;
				}
			}
			MyFile.close();
		}
		return _GetEmptyUserObject();

	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

	enSaveResults Save() {

		switch (_Mode)
		{
		case clsUser::EmptyMode: {

			if (IsEmpty()) {
				return enSaveResults::svFaildEmptyObject;
			}
		}
		case clsUser::UpdateMode: {

			_Update();
			return enSaveResults::svSucceeded;

			break;
		}	
		case clsUser::AddNewMode: {

			if (clsUser::IsUserExist(_UserName)) {
				return enSaveResults::svFaildUserExists;
			}
			else {

				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}
			break;
		}

		}
	}

	static bool IsUserExist(string UserName) {

		clsUser User = clsUser::Find(UserName);
		return(!User.IsEmpty());
	}

	static bool IsUserExist(string UserName,string Password) {

		clsUser User = clsUser::Find(UserName,Password);
		return(!User.IsEmpty());
	}

	bool Delete() {

		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& U : _vUsers) {

			if (U.UserName == _UserName) {
				U._MarkedForDelete = true;
				break;
			}
		}
		_SaveUsersDataToFile(_vUsers);
		
		*this = _GetEmptyUserObject();
		
		return true;
	}

	static clsUser GetAddNewUserObject(string UserName) {

		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	static vector <clsUser> GetUsersList() {
		
		return _LoadUsersDataFromFile();
	}

	static stLoginRegisterRecord ConvertLoginRegisterLinetoStruct(string Line, string Seperator = "#//#") {

		vector<string>vLoginRegisterRecord;
		vLoginRegisterRecord = clsString::Split(Line, Seperator);

		stLoginRegisterRecord stLoginRegisterRecord;
		stLoginRegisterRecord.DateAndTime = vLoginRegisterRecord[0];
		stLoginRegisterRecord.Username = vLoginRegisterRecord[1];
		stLoginRegisterRecord.Password = vLoginRegisterRecord[2];
		stLoginRegisterRecord.Permissions = stod(vLoginRegisterRecord[3]);

		return stLoginRegisterRecord;
	}

	static vector <stLoginRegisterRecord> GetLoginRegisterList() {

		vector <stLoginRegisterRecord> vLoginRegisterRecord;

		fstream MyFile;

		MyFile.open("LoginRegister.txt",ios::in);

		if (MyFile.is_open()) {

			string Line;

			stLoginRegisterRecord LoginRegisterRecord;

			while (getline(MyFile, Line)) {

				LoginRegisterRecord = ConvertLoginRegisterLinetoStruct(Line);
				vLoginRegisterRecord.push_back(LoginRegisterRecord);
			}

		}
		return vLoginRegisterRecord;
	}

	bool CheckAccessPermission(enPermissions Permission) {

		if (this->Permissions == enPermissions::eAll)
			return true;

		if ((Permission & this->Permissions) == Permission)
			return true;
		else
			return false;
	}

	void RegisterLoginToFile() {
		
		string stDataLine = _PrepareLoginRecord();


		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::out | ios::app);


		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;
			MyFile.close();
		}

	}

};

