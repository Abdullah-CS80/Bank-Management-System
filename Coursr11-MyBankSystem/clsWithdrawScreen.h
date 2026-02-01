#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

using namespace std;

class clsWithdrawScreen :protected clsScreen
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

	static void ShowWithdrawScreen() {

		_DrawScreenHeader("\t   Withdraw Screen");

		string AccountNumber = _ReadAccountNumber();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "\nClient with [" << AccountNumber << "] does not exist.";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClient(Client);

		double AmountToWithdraw = 0;
		cout << "\nPlease enter Withdraw amount: ";
		AmountToWithdraw = clsInputValidate::ReadDblNumber();

		cout << "Are you sure you want to perform this transaction? [y/n]: ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y') {

			if (Client.Withdraw(AmountToWithdraw)) {
				
				Client.Withdraw(AmountToWithdraw);
				cout << "\nAmount Withdrawed Successfully.\n";
				cout << "\nNew Balance is: " << Client.AccountBalance;
			}
			else {
				cout << "\nCannot Withdraw, Insuffecient Balance!\n";
				cout << "\nAmmount to withdraw is: " << AmountToWithdraw;
				cout << "\nYour Balance is: " << Client.AccountBalance;
			}
			
		}
		else {
			cout << "\nOperation was cancelled.\n";
		}

	}

};

