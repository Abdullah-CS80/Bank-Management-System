#pragma once
#include <iostream>
#include"clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"


class clsFindClientScreen:protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client) {

        cout << "\nClient Card:";
        cout << "\n________________________";
        cout << "\nFirstName   :" << Client.FirstName;
        cout << "\nLastName    :" << Client.LastName;
        cout << "\nFull Name   :" << Client.FullName();
        cout << "\nEmail       :" << Client.Email;
        cout << "\nPhone       :" << Client.Phone;
        cout << "\nAcc. Number :" << Client.AccountNumber();
        cout << "\nPassword    :" << Client.PinCode;
        cout << "\nBalance     :" << Client.AccountBalance;
        cout << "\n________________________";
    }

public:

    static void ShowFindClientScreen() {

        if (!CheckAccessRights(clsUser::enPermissions::pFindClient)) {
            return;
        }

        _DrawScreenHeader("\t  Find Client Screen");

        string AccountNumber = "";

        cout << "\nPlease enter account number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {

            cout << "\nAccount Number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
       
        if (!Client.IsEmpty()) {

            cout << "\nClient Found :-)\n";
        }
        else {
            cout << "\nClient was not found :-(\n";
        }
                
        _PrintClient(Client);

    }



};

