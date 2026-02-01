#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

using namespace std;

class clsAddNewUserScreen:protected clsScreen
{

private:

	static void _ReadUserInfo(clsUser &User) {

		cout << "\nEnter FirstName: ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "\nEnter LastName: ";
		User.LastName = clsInputValidate::ReadString();

		cout << "\nEnter Email: ";
		User.Email = clsInputValidate::ReadString();

		cout << "\nEnter Phone: ";
		User.Phone = clsInputValidate::ReadString();

		cout << "\nEnter Password: ";
		User.Password = clsInputValidate::ReadString();

		cout << "\nEnter Permissions: ";
		User.Permissions = _ReadPermissionsToSet();
	}


	static int _ReadPermissionsToSet() {

        char Answer = 'n';
        int Permission = 0;

        cout << "\n\nDo you want to give full access? [Y/N]: ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')
            return -1;

        cout << "\n\nDo you want to give access to: ";

        cout << "\n\nShow Client List: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pListClients;

        }
        cout << "\n\nAdd New Client: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pAddNewClient;

        }

        cout << "\n\nDelete Client: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pDeleteClient;

        }

        cout << "\n\nUpdate Client: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pUpdateClients;

        }
        
        cout << "\n\nFind Client: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pFindClient;

        }        
        
        cout << "\n\nTransactions: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pTranactions;

        }

        cout << "\n\nManage Users: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pManageUsers;

        }

        cout << "\n\nLogin Register: ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y') {
            Permission += clsUser::enPermissions::pLoginRegister;

        }

        return Permission;
    }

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

    static void ShowAddNewUserScreen() {

        _DrawScreenHeader("   \tAdd New User Screen");

        cout << "\nPlease Enter UserName: ";
        string UserName;
        UserName= clsInputValidate::ReadString();

        while (clsUser::IsUserExist(UserName)) {

            cout << "\nUserName is already used, choose another one: ";
            UserName = clsInputValidate::ReadString();

        }
        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(NewUser);

        clsUser::enSaveResults SaveResult;

        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::svFaildEmptyObject:
            cout << "\nError account was not saved because it's Empty";
            break;
        case clsUser::svSucceeded:
            cout << "\nAccount Added Successfully :-)\n";
            _PrintUser(NewUser);
            break;
        case clsUser::svFaildUserExists:
            cout << "\nError User was not saved because UserName is used!\n";
            break;

        }

    }

};

