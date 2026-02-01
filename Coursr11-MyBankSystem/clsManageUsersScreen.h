#pragma once
#include<iostream>
#include <iomanip>
#include "clsInputValidate.h"
#include "clsScreen.h"
#include "clsUsersListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

using namespace std;

class clsManageUsersScreen:protected clsScreen
{

	static short _ReadManageUsersMenuOption() {
		cout << setw(37) << left << "\t\t\t\t\tChoose what do you want to do [1 to 6]: ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\nEnter number between 1 to 6: ");
		return Choice;
	}

	static void _GoBackToManageUsersMenu() {

		cout << setw(37) << left << "" << "\nPress any key to go back to manage users menu...";
		system("pause>0");
		system("color 0F");
		ShowManageUsersMenu();
	}

	static void _ShowListUsersScreen() {
		//cout << setw(37) << left << "" << "\nList Users Screen will be here...";
		clsUsersListScreen::ShowUsersList();
	}

	static void _ShowAddNewUserScreen() {
		//cout << setw(37) << left << "" << "\nAdd New User Screen will be here...";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}

	static void _ShowDeleteUserScreen() {
		//cout << setw(37) << left << "" << "\nDelete User Screen will be here...";
		clsDeleteUserScreen::ShowDeleteUserScreen();

	}

	static void _ShowUpdateUserScreen() {
		//cout << setw(37) << left << "" << "\nUpdate User Screen will be here...";
		clsUpdateUserScreen::ShowUpdateUserScreen();

	}

	static void _ShowFindUserScreen() {
		//cout << setw(37) << left << "" << "\nFind User Screen will be here...";
		clsFindUserScreen::ShowFindClientScreen();
	}


	enum enManageUsersMenuOptions { eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eShowMainMenu = 6 };

	static void _PerformManageUsersMenuOption(enManageUsersMenuOptions ManageUsersOptions) {

		switch (ManageUsersOptions)
		{
		case clsManageUsersScreen::eListUsers: {
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case clsManageUsersScreen::eAddNewUser: {
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case clsManageUsersScreen::eDeleteUser: {
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case clsManageUsersScreen::eUpdateUser: {
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case clsManageUsersScreen::eFindUser: {
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenu();
			break;
		}
		case clsManageUsersScreen::eShowMainMenu: {

		}

		}
	}

public:

	static void ShowManageUsersMenu() {

		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers)) {
			return;
		}

		system("cls");
		_DrawScreenHeader("\t  Manage Users Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Manage Users Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] List Users.\n";
		cout << setw(37) << left << "" << "\t[2] Add New User.\n";
		cout << setw(37) << left << "" << "\t[3] Delete User.\n";
		cout << setw(37) << left << "" << "\t[4] Update User.\n";
		cout << setw(37) << left << "" << "\t[5] Find User.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";


		_PerformManageUsersMenuOption((enManageUsersMenuOptions)_ReadManageUsersMenuOption());
	}

};

