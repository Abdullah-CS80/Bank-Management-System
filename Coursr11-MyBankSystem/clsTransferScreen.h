#pragma once
#include <iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"Global.h"
#include "clsBankClient.h"

using namespace std;

class clsTransferScreen:protected clsScreen
{

private:

	static void _PrintClientCard(clsBankClient Client, string NameOfClient = "") {

		cout << "\n " << NameOfClient << " Client Card:";
        cout << "\n________________________";
        cout << "\nFull Name   :" << Client.FullName();
        cout << "\nAcc. Number :" << Client.AccountNumber();
        cout << "\nBalance     :" << Client.AccountBalance;
        cout << "\n________________________";
    }

	static string _ReadAccountNumber(string AccountStatue) {

		string AccountNumber;

		cout << "\nPlease enter " << AccountStatue << " account number : ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "\n\nAccount Number is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();

		}
		return AccountNumber;
	}

	static float ReadAmountToTransfer(clsBankClient Sender) {

		float AmountToTransfer = 0;
		cout << "\n\nPlease enter transfer amount: ";
		AmountToTransfer = clsInputValidate::ReadFloatNumber();

		while (AmountToTransfer > Sender.AccountBalance) {
			
			cout << "\nAmount Exceeds the available balance, enter another amount: ";
			AmountToTransfer = clsInputValidate::ReadFloatNumber();
		}
		return AmountToTransfer;
	}


public:

	static void ShowTransferScreen() {

		_DrawScreenHeader("\tTransfer Screen");

		

		clsBankClient Sender = clsBankClient::Find(_ReadAccountNumber("sender"));
		_PrintClientCard(Sender);

		clsBankClient Receiver = clsBankClient::Find(_ReadAccountNumber("receiver"));
		_PrintClientCard(Receiver);

		float AmountToTransfer = ReadAmountToTransfer(Sender);

		cout << "\nAre you sure you want to perform this operations? [y/n]: ";
		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y') {

			if (Sender.Transfer(AmountToTransfer, Receiver)) {

				system("cls");
				cout << "\nTransfer Done Successfully :-)\n";

			}
			else {
				cout << "\nTransfer failed :-)\n";

			}

			_PrintClientCard(Sender, "Sender");
			_PrintClientCard(Receiver, "Receiver");
		}
	}
};

