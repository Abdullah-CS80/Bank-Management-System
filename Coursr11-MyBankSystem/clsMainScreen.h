#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsMenu.h"
#include "clsManageUsersScreen.h"
#include "Global.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeScreen.h"

using namespace std;

class clsMainScreen :protected clsScreen
{

private:

	enum enMainMenuOptions {
		eShowClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClient = 4,
		eFindClient = 5, eTransactions = 6, eManageUsers = 7, eLoginRegister = 8, eCurrencyExchange = 9, eLogout = 10
	};

	static short _ReadMainMenuOption() {

		cout << setw(37) << left << "\t\t\t\t\tChoose what do you want to do [1 to 10]: ";

		short Choice = clsInputValidate::ReadShortNumberBetween(1, 10, "Enter Number between 1 to 10? ");

		return Choice;
	}

	static void _GoBackToMainMenu() {

		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menu...\n";
		system("pause>0");
		ShowMainMenu();
	}

	static void _ShowAllClientsScreen()
	{

		clsClientListScreen::ShowClientsList();

	}

	static void _ShowAddNewClientsScreen()
	{
		//cout << "\nAdd New Client Screen Will be here...\n";
		clsAddNewClientScreen::ShowAddNewClientScreen();

	}

	static void _ShowDeleteClientScreen()
	{
		//cout << "\nDelete Client Screen Will be here...\n";
		clsDeleteClientScreen::ShowDeleteClientScreen();
	}

	static void _ShowUpdateClientScreen()
	{
		//cout << "\nUpdate Client Screen Will be here...\n";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}

	static void _ShowFindClientScreen()
	{
		//cout << "\nFind Client Screen Will be here...\n";
		clsFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionsMenu()
	{
		//cout << "\nTransactions Menue Will be here...\n";
		clsTransactionsMenu::ShowTransactionsMenu();
	}

	static void _ShowManageUsersMenu()
	{
		//cout << "\nUsers Menue Will be here...\n";
		clsManageUsersScreen::ShowManageUsersMenu();
	}

	static void _ShowLoginRegisterScreen()
	{
		//cout << "\nEnd Screen Will be here...\n";
		//clsLogoutScreen::ShowLogoutScreen();
		clsLoginRegisterScreen::ShowLoginRegisterScreen();

	}

	static void _ShowCurrencyExchangeScreen() {

		clsCurrencyExchangeScreen::ShowCurrencyExchangeMenu();
	}

	static void _Logout()
	{
		//cout << "\nEnd Screen Will be here...\n";
		//clsLogoutScreen::ShowLogoutScreen();
		CurrentUser = clsUser::Find("", "");

	}

	static void _PerformMainMenuOption(enMainMenuOptions MainMenuOption) {

		switch (MainMenuOption)
		{
		case clsMainScreen::eShowClientList:
			system("cls");
			_ShowAllClientsScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eAddNewClient:
			system("cls");
			_ShowAddNewClientsScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eTransactions:
			system("cls");
			_ShowTransactionsMenu();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eManageUsers:
			system("cls");
			_ShowManageUsersMenu();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eLoginRegister:
			system("cls");
			_ShowLoginRegisterScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eCurrencyExchange:
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToMainMenu();
			break;
		case clsMainScreen::eLogout:
			system("cls");
			_Logout();
			break;

		}
	}


public:

	static void ShowMainMenu() {

		system("cls");
		_DrawScreenHeader("\t\tMain Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t      Main Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
		cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
		cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
		cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
		cout << setw(37) << left << "" << "\t[5] Find Client.\n";
		cout << setw(37) << left << "" << "\t[6] Transactions.\n";
		cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
		cout << setw(37) << left << "" << "\t[8] Login Register.\n";
		cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
		cout << setw(37) << left << "" << "\t[10] Logout.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformMainMenuOption((enMainMenuOptions)_ReadMainMenuOption());
	}
};
	