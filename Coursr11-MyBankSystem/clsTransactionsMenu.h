#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"


using namespace std;

class clsTransactionsMenu:protected clsScreen
{

private:

	enum enTransactionsMenuOptions { eDeposit = 1, eWithdraw = 2, eShowTotalBalances = 3, eTransfer = 4, eTransferLog = 5, eGoBackToMainMenu = 6 };

	static short _ReadTransactionsMenuOption() {
		
		cout << setw(37) << left << "\t\t\t\t\tChoose what do you want to do [1 to 6]: ";

		short Choice = clsInputValidate::ReadShortNumberBetween(1,6,"Enter Number between 1 to 6: ");
		return Choice;
	}

	static void _GoBackToTransactionsMenu() {

		cout << setw(37) << left << "" << "\n\tPress any key to go back to Transactions Menu...\n";
		system("pause>0");
		ShowTransactionsMenu();
	}

	static void _ShowDepositScreen() {

		//cout << setw(37) << left << "" << "\n\tDeposit Screen Will be here soon..";
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen() {

		//cout << setw(37) << left << "" << "\n\tWithdraw Screen Will be here soon..";
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen() {

		//cout << setw(37) << left << "" << "\n\tTotal Balances Screen Will be here soon..";
		clsTotalBalancesScreen::ShowTotalBalancesScreen();
	}

	static void _ShowTransferScreen() {

		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen() {

		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerformTransactionsMenuOption(enTransactionsMenuOptions TransactionOption) {

		switch (TransactionOption)
		{
		case clsTransactionsMenu::eDeposit: {
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionsMenu();
			break;
		}
		case clsTransactionsMenu::eWithdraw: {


			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenu();

			break;
		}
		case clsTransactionsMenu::eShowTotalBalances: {
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionsMenu();

			break;
		}
		case clsTransactionsMenu::eTransfer: {

			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionsMenu();
			break;

		}
		case clsTransactionsMenu::eTransferLog: {

			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionsMenu();
			break;

		}
		case clsTransactionsMenu::eGoBackToMainMenu: {

			//do nothing here the main screen will handle it :-) ;
		}
		}
	}

public:

	static void ShowTransactionsMenu() {

		if (!CheckAccessRights(clsUser::enPermissions::pTranactions)) {
			return;
		}

		system("cls");
		_DrawScreenHeader("\t  Transactions Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Transactions Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit.\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
		cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
		cout << setw(37) << left << "" << "\t[4] Transfer.\n";
		cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformTransactionsMenuOption((enTransactionsMenuOptions)_ReadTransactionsMenuOption());



	}


};

