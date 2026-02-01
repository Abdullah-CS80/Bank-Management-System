#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

class clsCurrencyCalculatorScreen:protected clsScreen
{

private:

	static float _ReadAmount() {
		
		cout << "\nEnter amount to exchange: ";
		float AmountToExhange = clsInputValidate::ReadFloatNumber();

		while (AmountToExhange <= 0) {

			cout << "\nInvalid number, enter a positive number: ";
			AmountToExhange = clsInputValidate::ReadFloatNumber();

		}
		
		return AmountToExhange;
	}

	static clsCurrency _GetCurrency(string Message) {

		string CurrencyCode;
		cout << Message;
		CurrencyCode = clsInputValidate::ReadString();


		while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {

			cout << "\nCurrency is not found, choose another one: ";
			CurrencyCode = clsInputValidate::ReadString();

		}
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);

		return Currency;
	}

	static void _PrintCurrencyCard(clsCurrency Currency,string Title="Currency Card:") {

		cout << "\n" << Title << "\n";
		cout << "\n________________________";
		cout << "\nCountry    :" << Currency.Country();
		cout << "\nCode       :" << Currency.CurrencyCode();
		cout << "\nName       :" << Currency.CurrencyName();
		cout << "\nRate(1$) = :" << Currency.CurrencyRate();
		cout << "\n________________________\n\n";

	}

	static void _PrintCalculationsResults(float AmountToExchange, clsCurrency CurrencyFrom, clsCurrency CurrencyTo) {

		_PrintCurrencyCard(CurrencyFrom, "Convert From:");
		
		float AmountInUSD = CurrencyFrom.ConvertToUSD(AmountToExchange);

		if (CurrencyFrom.CurrencyCode() != "USD") {
			cout << AmountToExchange << " " << CurrencyFrom.CurrencyCode() << " = " << AmountInUSD << "USD\n";
			
		}

		if (CurrencyTo.CurrencyCode() == "USD") {
			return;
		}

		cout << "Converting from USD to:\n";

		_PrintCurrencyCard(CurrencyTo, "To");
		
		float AmountInCurrency2 = CurrencyFrom.ConvertToOtherCurrency(AmountToExchange, CurrencyTo);

		cout << AmountToExchange << " " << CurrencyFrom.CurrencyCode() << " = " << AmountInCurrency2 << " " << CurrencyTo.CurrencyCode();

	}

public:

	static void ShowCurrencyCalculatorScreen() {


		char Continue = 'y';

		while (Continue == 'y' || Continue == 'Y') {

			system("cls");

			_DrawScreenHeader("Update Currency Screen");

			clsCurrency CurrencyFrom = _GetCurrency("\nPlease enter currency1 code: ");
			clsCurrency CurrencyTo = _GetCurrency("\nPlease enter currency2 code: ");
			float AmountToExchange = _ReadAmount();

			_PrintCalculationsResults(AmountToExchange, CurrencyFrom, CurrencyTo);

			cout << "\n\n\nDo you want to perform another calculation? [y/n]: ";
			cin >> Continue;
		}

	}
};

