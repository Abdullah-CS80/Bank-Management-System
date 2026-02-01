#pragma once
#include<iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"

class clsTransferLogScreen:protected clsScreen
{

private:

    static void _PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord TransferLogRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord.DateAndTime;
        cout << "| " << setw(8) << left << TransferLogRecord.SenderClientNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.ReceiverClientNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.AmountToTransfer;
        cout << "| " << setw(10) << left << TransferLogRecord.SenderNewAccountBalance;
        cout << "| " << setw(10) << left << TransferLogRecord.ReceiverNewAccountBalance;
        cout << "| " << setw(8) << left << TransferLogRecord.Username;
    }


public:

	static void ShowTransferLogScreen() {

		vector<clsBankClient::stTransferLogRecord> vTransferLog = clsBankClient::GetTransferLogList();

		string Title = "\tTransfer Log List Screen";
        string SubTitle = "\t    (" + to_string(vTransferLog.size()) + ") Record(s).";
		_DrawScreenHeader(Title,SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << ""    << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8)  << "s.Acct";
        cout << "| " << left << setw(8)  << "d.Acct";
        cout << "| " << left << setw(8)  << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8)  << "User";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vTransferLog.size() == 0)
            cout << "\t\t\t\tNo Transfers Available In the System!";
        else

            for (clsBankClient::stTransferLogRecord Record : vTransferLog)
            {

                _PrintTransferLogRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

	}
};

