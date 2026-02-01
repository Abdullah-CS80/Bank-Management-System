#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

using namespace std; 

class clsUpdateUserScreen:protected clsScreen
{

private:
	
	
	static void _ReadUserInfo(clsUser& User) {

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

    static void ShowUpdateUserScreen() {

        _DrawScreenHeader("   \tUpdate Users Screen");

        string UserName = "";

        cout << "\nPlease Enter UserName: ";
        UserName = clsInputValidate::ReadString();

        if (UserName == "Admin" && CurrentUser.UserName != "Admin") {
            cout << "\n\n\n\t\t\t\t\tYou don't have the authority !!!!!\n\n\n";
            system("color 4F");
            return;
        }

        while (!clsUser::IsUserExist(UserName)) {

            cout << "\nUser is not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _PrintUser(User);

        cout << "\nAre you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {

            cout << "\n\nUpdate User Info:";
            cout << "\n____________________\n";

            _ReadUserInfo(User);

            clsUser::enSaveResults SaveResult;
            SaveResult = User.Save();

            switch (SaveResult)
            {
            case clsUser::svFaildEmptyObject: {
                cout << "\nError account was not saved because it's Empty";
                break;
            }

            case clsUser::svSucceeded: {

                cout << "\nAccount Updated Successfully :-)\n";
                _PrintUser(User);
                break;

            }
            }

        }
    }
};

