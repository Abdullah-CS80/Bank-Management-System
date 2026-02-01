#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsScreen.h"

using namespace std;

class clsUpdateClientScreen :protected clsScreen {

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


    static void _ReadClientInfo(clsBankClient& Client) {

        cout << "\nEnter FirstName: ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\nEnter LastName: ";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\nEnter Email: ";
        Client.Email = clsInputValidate::ReadString();

        cout << "\nEnter Phone: ";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\nEnter PinCode: ";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\nEnter Account Balance: ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }


public:

    static void ShowUpdateClientScreen() {

        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients)) {
            return;
        }

        _DrawScreenHeader("\t  Update Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {

            cout << "\nAccount Number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\nAre you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate Client Info:";
            cout << "\n____________________\n";

            _ReadClientInfo(Client);

            clsBankClient::enSaveResult SaveResult;

            SaveResult = Client.Save();

            switch (SaveResult)
            {
            case clsBankClient::enSaveResult::svSucceede:
            {
                cout << "\nAccount Updated Successfully :-)\n";
                _PrintClient(Client);
                break;
            }
            case clsBankClient::enSaveResult::svFaildEmptyObject: {

                cout << "\nError account was not saved because it's Empty";
                _PrintClient(Client);
                break;
            }

            }
        }
    }
};
