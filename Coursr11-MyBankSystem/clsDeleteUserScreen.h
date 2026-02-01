#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

using namespace std; 

class clsDeleteUserScreen:protected clsScreen
{

	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUser Name   : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permissions;
		cout << "\n___________________\n";

	}

public:

	static void ShowDeleteUserScreen() {

		_DrawScreenHeader("   \tDelete User Screen");

		string UserName = "";

		cout << "\nPlease Enter UserName: ";
		UserName = clsInputValidate::ReadString();

		if (UserName == "Admin" ) {
			cout << "\n\n\n\t\t\t\t\tYou don't have the authority !!!!!\n\n\n";
			system("color 4F");
			return;
		}

		while (!clsUser::IsUserExist(UserName)) {
			
			cout << "\nUser is not found, choose another one: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(UserName);

		char Answer = 'n';

		cout << "\nAre you sure you want to delete this user? [y/n]: ";
		cin >> Answer;

		if (Answer == 'Y'|| Answer == 'y') {
			User.Delete();
			cout << "\nUser deleted successfully :-)\n";
			_PrintUser(User);
		}
		else {
			cout << "\nError user was not deleted\n";
		}
	}
};

