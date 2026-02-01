#pragma once
#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "clsScreen.h"

using namespace std;

class clsLoginRegisterScreen:protected clsScreen
{

private:

    static void _PrintLoginRegisterLine(clsUser::stLoginRegisterRecord LoginRecord) {


        cout << setw(8) << left << "" << "| " << setw(35) << left << LoginRecord.DateAndTime;
        cout << "| " << setw(20) << left << LoginRecord.Username;
        cout << "| " << setw(20) << left << LoginRecord.Password;
        cout << "| " << setw(10) << left << LoginRecord.Permissions;


    }

public:

	void static ShowLoginRegisterScreen() {

       
        if (!CheckAccessRights(clsUser::enPermissions::pLoginRegister)) {
            return;
        }

        vector <clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegisterList();

        string Title = "\t  Login Register Screen";
        string SubTitle = "\t    (" + to_string(vLoginRegisterRecord.size()) + ") Login Time(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << setw(35) << left << "Date/Time";
        cout << "| " << setw(20) << left << "Username";
        cout << "| " << setw(20) << left << "Password";
        cout << "| " << setw(10) << left << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;


        if (vLoginRegisterRecord.size() == 0) {
            cout << "\n\n\t\t\tThere is no clients record in the system !...";

        }
        else {

            for (clsUser::stLoginRegisterRecord Record : vLoginRegisterRecord) {
                _PrintLoginRegisterLine(Record);
                cout << endl;
            }

            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "_________________________________________\n" << endl;
        }
	}

};

