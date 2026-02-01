#pragma once
#include <iostream>
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "Global.h"
#include "clsUser.h"

using namespace std;

class clsLoginScreen:protected clsScreen
{

private:

	static bool _Login() {

		bool LoginFaild = false;

		string Username, Password;
		short NumberOfTrails = 3;

		do {

			

			if (LoginFaild) {
				
				NumberOfTrails--;

				cout << "\nInvalid Username/Password!";
				cout << "\nYou Have " << NumberOfTrails << 
					" Trial(s) to login.\n\n";
							
			}
			
			if (NumberOfTrails == 0) {
				cout << "\nYour are locked after 3 failed trails !\n\n";
				return false;
			}

			cout << "Enter Username: ";
			cin >> Username;

			cout << "Enter Password: ";
			cin >> Password;

			CurrentUser = clsUser::Find(Username,Password);
			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLoginToFile();
		clsMainScreen::ShowMainMenu();
		return true;
	}


public:

	static bool ShowLoginScreen() {

		system("cls");
		_DrawScreenHeader("   \tLogin Screen");
		return _Login();		
		//Date - Time #//#UserName#//#Pass#//#Permissions
	}
};

