#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsListCurrencyScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

using namespace std;

class clsCurrencyExchangeScreen:protected clsScreen
{
	enum enCurrencyExchangeOptions { eListCurrency = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eBackToMainMenu = 5 };

	static short _ReadCurrencyExchangeOption() {

		cout << setw(37) << left << "\t\t\t\t\tChoose what do you want to do [1 to 5]: ";

		short Choice = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between [1 to 5]: ");

		return Choice;
	}

	static void _GoBackToCurrencyExchangeMenu() {

		cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menu...\n";
		system("pause>0");
		ShowCurrencyExchangeMenu();
	}

	static void _ShowListCurrencyScreen() {
		
		clsListCurrencyScreen::ShowCurrenciesListScreen();

	}

	static void _ShowFindCurrencyScreen() {
		
		clsFindCurrencyScreen::ShowFindCurrencyScreen();
		//cout << "\n\n\t\t\tWill be here soon ....";

	}

	static void _ShowUpdateRateScreen() {
		
		//cout << "\n\n\t\t\tWill be here soon ....";
		clsUpdateRateScreen::ShowUpdateRateScreen();
	}

	static void _ShowCurrencyCalculatorScreen() {
		//cout << "\n\n\t\t\tWill be here soon ....";
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	static void _PerformCurrencyExchangeOption(enCurrencyExchangeOptions Option) {

		switch (Option)
		{
		case clsCurrencyExchangeScreen::eListCurrency:
			system("cls");
			_ShowListCurrencyScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::eFindCurrency:
			system("cls");
			_ShowFindCurrencyScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::eUpdateRate:
			system("cls");
			_ShowUpdateRateScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::eCurrencyCalculator:
			system("cls");
			_ShowCurrencyCalculatorScreen();
			_GoBackToCurrencyExchangeMenu();
			break;
		case clsCurrencyExchangeScreen::eBackToMainMenu:
			//It will go back directly :-)
			break;

		}
	}

public:

	static void ShowCurrencyExchangeMenu() {

		system("cls");
		_DrawScreenHeader("  Currency Exchange Main Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t Currency Exchange Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
		cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
		cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
		cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
		cout << setw(37) << left << "" << "\t[5] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformCurrencyExchangeOption((enCurrencyExchangeOptions)_ReadCurrencyExchangeOption());
	}
};

