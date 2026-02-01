#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"

using namespace std;


class clsFindCurrencyScreen:protected clsScreen
{

private:

	static void _PrintCurrency(clsCurrency Currency) {
	
		cout << "\nCurrency Card:";
		cout << "\n________________________";
		cout << "\nCountry    :" << Currency.Country();
		cout << "\nCode       :" << Currency.CurrencyCode();
		cout << "\nName       :" << Currency.CurrencyName();
		cout << "\nRate(1$) = :" << Currency.CurrencyRate();
		cout << "\n________________________";
	
	}

	static void _ShowResults(clsCurrency Currency) {

		if (!Currency.IsEmpty()) {

			cout << "\nCurrency Found :-)\n";
			_PrintCurrency(Currency);

		}
		else {
			cout << "\nCurrency was not found :-(\n";
		}

	}

public:


	static void ShowFindCurrencyScreen() {

		_DrawScreenHeader("\t  Find Currency Screen");

		cout << "\nFind by: [1] code or [2] country? ";

		short Choice = 0;
		Choice = clsInputValidate::ReadShortNumberBetween(1,2,"Wrong Number !\nEnter [1] for code, [2] for country: ");

		if (Choice == 1) {
			
			string CurrencyCode;
			cout << "\nPlease enter CurrencyCode: ";
			CurrencyCode = clsInputValidate::ReadString();
			clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
			_ShowResults(Currency);
		}
		else {

			string Country;
			cout << "\nPlease enter country: ";
			Country = clsInputValidate::ReadString();
			clsCurrency Currency = clsCurrency::FindByCurrencyCountry(Country);
			_ShowResults(Currency);

		}		
	}

};

