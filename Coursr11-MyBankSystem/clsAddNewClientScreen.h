#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>



class clsAddNewClientScreen:protected clsScreen
{

private:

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


   static void ShowAddNewClientScreen() {


       if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient)) {
           return;
       }

       _DrawScreenHeader("\t  Add New Client Screen");

        string AccountNumber = "";

        cout << "\nPlease Enter Client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber)) {

            cout << "\nAccount Number is already used, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResult SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::svFaildEmptyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;
        }
        case clsBankClient::svSucceede:
        {
            cout << "\nAccount Added Successfully :-)\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::svFaildAccountNumberExists:
        {
            cout << "\nError account was not saved because it's already in use\n";
            break;
        }
        }

    }



};

