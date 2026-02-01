#pragma once
#include<iostream>
#include<fstream>
#include "clsString.h"

class clsCurrency
{
	
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1 };
	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _CurrencyRate;

	static string _ConvertObjectToCurrencyRecord(clsCurrency Currency,string Seperator="#//#") {

		string CurrencyRecord = "";

		CurrencyRecord += Currency.Country() + Seperator;
		CurrencyRecord += Currency.CurrencyCode() + Seperator;
		CurrencyRecord += Currency.CurrencyName() + Seperator;
		CurrencyRecord += to_string(Currency.CurrencyRate());

		return CurrencyRecord;
	}

	static clsCurrency _ConvertLineToCurrencyObject(string Line,string Seperator = "#//#") {

		vector<string> vCurrencies = clsString::Split(Line,Seperator);

		return clsCurrency(enMode::UpdateMode, vCurrencies[0], vCurrencies[1], vCurrencies[2], stod(vCurrencies[3]));
	}

	static vector<clsCurrency> _LoadCurrenciesDataFromFile() {
		
		vector<clsCurrency>vCurrencies;

		fstream MyFile;

		MyFile.open("Currencies.txt",ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				vCurrencies.push_back(_ConvertLineToCurrencyObject(Line));
			}

			MyFile.close();
		}
		return vCurrencies;
	}

	static void _SaveCurrenciesDataToFile(vector<clsCurrency> _vCurrencies) {

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open()) {

			string Line;
			for (clsCurrency C : _vCurrencies) {

				Line = _ConvertObjectToCurrencyRecord(C);
				MyFile << Line << endl;
			}


			MyFile.close();
		}
	}

	void _Update() {

		vector<clsCurrency> _vCurrencies = _LoadCurrenciesDataFromFile();

		for (clsCurrency& C : _vCurrencies) {

			if (C.CurrencyCode() == CurrencyCode()) {
				
				C = *this;
				break;
			}
		}
		_SaveCurrenciesDataToFile(_vCurrencies);

	}

	static clsCurrency _GetEmptyCurrencyObject() {

		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode,
		string CurrencyName, float CurrencyRate) {

		_Mode = Mode;
		_Country=Country;
		_CurrencyCode=CurrencyCode;
		_CurrencyName=CurrencyName;
		_CurrencyRate=CurrencyRate;
				
	}

	static vector<clsCurrency> GetAllUSDRates() {		 
		return _LoadCurrenciesDataFromFile();
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	string Country() {
		return _Country;
	}

	string CurrencyCode() {
		return _CurrencyCode;
	}

	string CurrencyName() {
		return _CurrencyName;
	}

	void UpdateRate(float NewRate) {

		_CurrencyRate = NewRate;
		_Update();
	}

	float CurrencyRate() {
		return _CurrencyRate;
	}

	static clsCurrency FindByCurrencyCode(string CurrencyCode) {

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				
				if (Currency.CurrencyCode() == clsString::UpperAllString(CurrencyCode)) {
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();

		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCurrencyCountry(string Country) {

		Country = clsString::UpperAllString(Country);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);

				if (clsString::UpperAllString(Currency.Country()) == Country) {
					MyFile.close();
					return Currency;
				}
			}
			MyFile.close();

		}
		return _GetEmptyCurrencyObject();

	}

	static bool IsCurrencyExist(string CurrencyCode) {

		clsCurrency C1 = clsCurrency::FindByCurrencyCode(CurrencyCode);
		return(!C1.IsEmpty());
	}

	float ConvertToUSD(float Amount) {

		return (float)(Amount / CurrencyRate());
	}

	float ConvertToOtherCurrency(float Amount, clsCurrency Currency2) {

		float AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode() == "USD") {
			
			return AmountInUSD;
		}

		return (float)(AmountInUSD * Currency2.CurrencyRate());
	}


};

