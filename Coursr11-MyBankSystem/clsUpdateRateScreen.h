#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"

using namespace std;

class clsUpdateRateScreen:protected clsScreen
{

private:

	static float _ReadRate() {

		cout << "\nEnter New Rate: ";
		float NewCurrencyRate = 0;

		NewCurrencyRate = clsInputValidate::ReadFloatNumber();
		return NewCurrencyRate;
	}

	static void _PrintCurrency(clsCurrency &Currency) {

		cout << "\nCurrency Card:";
		cout << "\n________________________";
		cout << "\nCountry    :" << Currency.Country();
		cout << "\nCode       :" << Currency.CurrencyCode();
		cout << "\nName       :" << Currency.CurrencyName();
		cout << "\nRate(1$) = :" << Currency.CurrencyRate();
		cout << "\n________________________";

	}
	

public:

	static void ShowUpdateRateScreen() {

		_DrawScreenHeader("\tUpdate Currency Screen");

		string CurrencyCode = "";

		cout << "\nPlease enter currency code: ";
		 CurrencyCode = clsInputValidate::ReadString();

		 while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {

			 cout << "\nCurrency is not found, choose another one: ";
			 CurrencyCode = clsInputValidate::ReadString();


		 }

		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
		_PrintCurrency(Currency);

		cout << "\n\nAre you sure you want to update the rate of this currency [y/n]: ";
		
		char Answer = 'y';
		cin >> Answer;
	
		if (Answer == 'Y' || Answer == 'y') {

			cout << "\nUpdate Currency Rate:";
			cout << "\n_____________________";

			Currency.UpdateRate(_ReadRate());

			cout << "\nCurrency Rate updated successfully :-)";
			_PrintCurrency(Currency);
		}
	}
};

