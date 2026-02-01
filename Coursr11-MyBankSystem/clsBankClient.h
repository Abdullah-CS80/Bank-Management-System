#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"
#include "clsPerson.h"

using namespace std;

class clsBankClient :public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#") {

		vector<string>vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

	}

	static clsBankClient _GetEmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
		
	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#") {

		string ClientRecordLine = "";

		ClientRecordLine += Client.FirstName + Seperator;
		ClientRecordLine += Client.LastName + Seperator;
		ClientRecordLine += Client.Email + Seperator;
		ClientRecordLine += Client.Phone + Seperator;
		ClientRecordLine += Client.AccountNumber() + Seperator;
		ClientRecordLine += Client.PinCode + Seperator;
		ClientRecordLine += to_string(Client.AccountBalance);

		return ClientRecordLine;
	}

	static vector <clsBankClient> _LoadClientsDataFromFile() {

		vector <clsBankClient> vClients;
		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLinetoClientObject(Line);
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return vClients;
	}

	static void _SaveClientDataToFile(vector <clsBankClient> vClients ) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);

		string DataLine;

		if (MyFile.is_open()) {

			for (clsBankClient C : vClients) {

				if (C.MarkedForDeleted()==false) {
					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}
			MyFile.close();
			
		}
	}

	void _Update() {

		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients) {

			if (C.AccountNumber() == AccountNumber()) {
				C = *this;
				break;
			}
		}

		_SaveClientDataToFile(_vClients);
	}

	void ShowAddNewClientScreen() {

		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	void _AddDataLineToFile(string  DataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << DataLine << endl;

			MyFile.close();
		}

	}

	string _PrepareTransferLogRecord(clsBankClient Receiver,string Username,float AmountToTransfer, string Seperator = "#//#") {

		string TransferLogLine = "";

		TransferLogLine += clsDate::GetSystemDateTimeString() + Seperator;
		TransferLogLine += AccountNumber() + Seperator;
		TransferLogLine += Receiver.AccountNumber() + Seperator;
		TransferLogLine += to_string(AmountToTransfer) + Seperator;
		TransferLogLine += to_string(AccountBalance) + Seperator;
		TransferLogLine += to_string(Receiver.AccountBalance) + Seperator;
		TransferLogLine += Username;

		return TransferLogLine;
	}

	void _RegisterTransferLog(clsBankClient Receiver, clsUser UserOfEmployee, float AmountToTransfer) {

		string TransferLog = _PrepareTransferLogRecord(Receiver, UserOfEmployee.UserName, AmountToTransfer);

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);


		if (MyFile.is_open())
		{
			
			MyFile << TransferLog << endl;
			MyFile.close();
		}

	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance) :
		clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	struct stTransferLogRecord {

		string DateAndTime;
		string SenderClientNumber;
		string ReceiverClientNumber;
		float AmountToTransfer;
		float SenderNewAccountBalance;
		float ReceiverNewAccountBalance;
		string Username;
	};

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	string AccountNumber() {
		return _AccountNumber;
	}

	bool MarkedForDeleted() {
		return _MarkedForDelete;
	}

	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}

	string GetPinCode() {
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance() {
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	/*
	
	No UI Related code inside object

	void Print() {
		cout << "\nClient Card:";
		cout << "\n________________________";
		cout << "\nFirstName   :" << FirstName;
		cout << "\nLastName    :" << LastName;
		cout << "\nFull Name   :" << FullName();
		cout << "\nEmail       :" << Email;
		cout << "\nPhone       :" << Phone;
		cout << "\nAcc. Number :" << AccountNumber();
		cout << "\nPassword    :" << PinCode;
		cout << "\nBalance     :" << AccountBalance;
		cout << "\n________________________";

	}*/

	static clsBankClient Find(string AccountNumber) {

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt",ios::in);

		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {
				
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber) {

					MyFile.close();
					return Client;
			
				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber,string PinCode) {

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode) {

					MyFile.close();
					return Client;

				}
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber) {
		
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResult { svFaildEmptyObject = 0, svSucceede = 1, svFaildAccountNumberExists = 2,svFaildAccountNumberNotExists };

	bool Delete() {

		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients) {

			if (C.AccountNumber() == _AccountNumber) {
				C._MarkedForDelete = true;
				break;
			}
		}

		_SaveClientDataToFile(_vClients);
		*this = _GetEmptyClientObject();

		return true;
	}

	enSaveResult Save() {

		switch (_Mode) {

		case enMode::EmptyMode: {

			if (IsEmpty()) {
				return enSaveResult::svFaildEmptyObject;
			}
		}
		case enMode::UpdateMode:
		{
			_Update();

			return enSaveResult::svSucceede;
			break;
		}
		case enMode::AddNewMode:
		{

			if (clsBankClient::IsClientExist(_AccountNumber)) {

				return enSaveResult::svFaildAccountNumberExists;
			}
			ShowAddNewClientScreen();

			_Mode = enMode::UpdateMode;
			return enSaveResult::svSucceede;

		}

		}

	}

	static clsBankClient GetAddNewClientObject(string AccountNumber) {

		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	static vector<clsBankClient> GetClientsList() {
		return _LoadClientsDataFromFile();
	}

	void Deposit(double AmountToDeposit) {

		_AccountBalance += AmountToDeposit;
		Save();
	}

	bool Withdraw(double AmountToWithdraw) {

		if (AmountToWithdraw > _AccountBalance) {
			
			return false;
		}
		else {
			_AccountBalance -= AmountToWithdraw;
			Save();
			
		}

	}

	static double GetTotalBalances() {

		double TotalBalances = 0;

		vector<clsBankClient> vClients;
		vClients = _LoadClientsDataFromFile();

		for (clsBankClient C : vClients) {

			TotalBalances += C.AccountBalance;
		}


		return TotalBalances;
	}

	bool Transfer(float Amount,clsBankClient& DestinationClient) {

		if (Amount > AccountBalance) {
			return false;
		}
		
		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(DestinationClient, CurrentUser, Amount);

		return true;
	}

	static stTransferLogRecord _ConvertTransferLogLinetoRecord(string TransferLogRecord, string Seperator = "#//#") {

		stTransferLogRecord TransferLog ;
		vector <string> vTransferLogRegisterRecord;

		vTransferLogRegisterRecord = clsString::Split(TransferLogRecord, Seperator);
		
		TransferLog.DateAndTime += vTransferLogRegisterRecord[0];
		TransferLog.SenderClientNumber = vTransferLogRegisterRecord[1];
		TransferLog.ReceiverClientNumber = vTransferLogRegisterRecord[2];
		TransferLog.AmountToTransfer = stod(vTransferLogRegisterRecord[3]);
		TransferLog.SenderNewAccountBalance = stod(vTransferLogRegisterRecord[4]);
		TransferLog.ReceiverNewAccountBalance = stod(vTransferLogRegisterRecord[5]);
		TransferLog.Username = vTransferLogRegisterRecord[5];


		return TransferLog;
	}

	static vector <stTransferLogRecord> GetTransferLogList() {

		vector <stTransferLogRecord> vTransferLogRecord;

		fstream MyFile;

		MyFile.open("TransferLog.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			stTransferLogRecord TransferLogRecord;

			while (getline(MyFile, Line)) {

				TransferLogRecord = _ConvertTransferLogLinetoRecord(Line);
				vTransferLogRecord.push_back(TransferLogRecord);
			}

		}
		return vTransferLogRecord;
	}

};

