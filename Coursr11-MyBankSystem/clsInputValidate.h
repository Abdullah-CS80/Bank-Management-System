#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include "clsDate.h"

using namespace std;

class clsInputValidate
{
public:

	static bool IsNumberBetween(short Number, short From, short To) {
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(int Number, int From, int To) {
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(double Number, double From, double To) {
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(float Number, float From, float To) {
		return (Number > From && Number < To);
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To) {
		
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
			&& (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))) {
			return true;
		}
		
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
			&& (clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))) {
			return true;
		}

		return false;
	}

	/*static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		int Number = 0;
		cin >> Number;

		while (cin.fail()) {

			cout << ErrorMessage;
			cin.clear();
			cin.ignore(1000,'\n');
			cin >> Number;

		}
		return Number;
	}*/

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		int Number = 0;
		

		while (!(cin >> Number)) {

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;

		}
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To,string RangeErrorMessage="Number is not within range, enter again: ") {

		int Number = ReadIntNumber();
			

			while (!IsNumberBetween(Number,From,To)) {

				cout << RangeErrorMessage;
				Number = ReadIntNumber();

			}

		
		return Number;
	}

	static short ReadShortNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		short Number = 0;


		while (!(cin >> Number)) {

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;

		}
		return Number;
	}

	static short ReadShortNumberBetween(short From, short To, string RangeErrorMessage = "Number is not within range, enter again: ") {

		short Number = ReadShortNumber();


		while (!IsNumberBetween(Number, From, To)) {

			cout << RangeErrorMessage;
			Number = ReadShortNumber();

		}


		return Number;
	}

	/*static double ReadDblNumber(string ErrorMessage) {

		double Number = 0;
		cin >> Number;

		while (floor(Number) == Number || cin.fail()) {

			cout << ErrorMessage;
			cin.clear();
			cin.ignore(1000, '\n');
			cin >> Number;

		}
		return Number;
	}*/

	static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		float Number = 0;

		while (!(cin >> Number)) {

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;

		}
		return Number;
	}

	static float ReadfloatNumberBetween(float From, float To, string RangeErrorMessage = "Number is not within range, enter again: ") {

		float Number = ReadDblNumber();



		while (!IsNumberBetween(Number, From, To)) {

			cout << RangeErrorMessage;
			Number = ReadDblNumber();
		}


		return Number;
	}

	static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter again\n") {

		double Number = 0;

		while (!(cin >> Number)) {

			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;

		}
		return Number;
	}

	static double ReadDblNumberBetween(double From, double To, string RangeErrorMessage = "Number is not within range, enter again: ") {

		double Number = ReadDblNumber();



		while (!IsNumberBetween(Number,From,To)) {

			cout << RangeErrorMessage;
			Number = ReadDblNumber();
		}


		return Number;
	}

	static bool IsValidDate(clsDate Date) {
		return clsDate::IsValidDate(Date);
	}

	static string ReadString() {
		
		string String = "";

		getline(cin >> ws, String);
			return String;
	}

};