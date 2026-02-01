#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsDepositScreen:protected clsScreen
{

private:


	static void _PrintClient(clsBankClient Client) {

		cout << "\nClient Card:";
		cout << "\n________________________";
		cout << "\nFirstName   :" << Client.FirstName;
		cout << "\nLastName    :" << Client.LastName;
		cout << "\nFull Name   :" << Client.FullName();
		cout << "\nEmail       :" << Client.Email;
		cout << "\nPhone       :" << Client.Phone;
		cout << "\nAcc. Number :" << Client.AccountNumber();
		cout << "\nPassword    :" << Client.PinCode;
		cout << "\nBalance     :" << Client.AccountBalance;
		cout << "\n________________________";
	}

	static string _ReadAccountNumber() {

		string AccountNumber = "";

		cout << "\nPlease enter account number: ";
		cin >> AccountNumber;

		return AccountNumber;
	}





public:


	static void ShowDepositScreen() {

		_DrawScreenHeader("\t   Deposit Screen");

		string AccountNumber = _ReadAccountNumber();
	
		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "\nClient with [" << AccountNumber << "] does not exist.";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		double AmountToDeposit = 0;
		cout << "\nPlease enter deposit amount: ";
		AmountToDeposit = clsInputValidate::ReadDblNumber();
	
		cout << "Are you sure you want to perform this transaction? [y/n]: ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y') {
			
			Client.Deposit(AmountToDeposit);
			cout << "\nAmount Deposited Successfully.\n";
			cout << "\nNew Balance is: " << Client.AccountBalance;
		}
		else {
			cout << "\nOperation was cancelled.\n";
		}
	
	}





};

