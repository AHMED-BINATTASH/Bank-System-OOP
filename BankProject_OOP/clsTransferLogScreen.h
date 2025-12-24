#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include<iomanip>

class clsTransferLogScreen : protected clsScreen
{
	static void _PrintTransferLogRecordLine(clsBankClient::stTransferLogData TransferLogData)
	{
		cout << left << "" << "| " << setw(23) << left << TransferLogData.DateTime;
		cout << "| " << setw(8) << left << TransferLogData.SourceAccountNumber;
		cout << "| " << setw(8) << left << TransferLogData.DestinationAccountNumber;
		cout << "| " << setw(8) << left << TransferLogData.Amount;
		cout << "| " << setw(10) << left << TransferLogData.SourceAccountBalance;
		cout << "| " << setw(10) << left << TransferLogData.DestinationAccountBalance;
		cout << "| " << setw(8) << left << TransferLogData.Username;



	}
public:

	static void ShowTransferLogScreen()
	{
		_DrawScreenHeader("\n\t    Transfer Log Screen\n");
		vector<clsBankClient::stTransferLogData>vTransferLogData = clsBankClient::GetTransferLogDataFromFile();
		cout << "\n\n\t\t\t\t\t   (" << vTransferLogData.size() << ") Record(s).\n";
		
		cout << setw(8) << left << "" << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << left << "" << "| " << left << setw(23) << "Date/Time";
		cout << "| " << left << setw(8) << "s.Acct";
		cout << "| " << left << setw(8) << "d.Acct";
		cout << "| " << left << setw(8) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(8) << "User";

		cout << left << "" << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (vTransferLogData.size() == 0)
			cout << "\t\t\t\tNo Transfers Available In the System!";
		else

			for (clsBankClient::stTransferLogData Record : vTransferLogData)
			{

				_PrintTransferLogRecordLine(Record);
				cout << endl;
			}

		cout << left << "" << "_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}
};

