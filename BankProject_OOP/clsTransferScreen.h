#pragma once
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
class clsTransferScreen : protected clsScreen
{
private:

    static void _PrintClientCard(clsBankClient Client)
    {
        cout << "\nClient Card :";
        cout << "\n_______________________";
        cout << "\nFull Name      : " << Client.FullName();
        cout << "\nAccount Number : " << Client.AccountNumber();
        cout << "\nBalance        : " << Client.AccountBalance;
        cout << "\n_______________________\n";
    }
    static double _ReadAmount(clsBankClient SendingClient)
    {
        int Amount = clsInputValidate<double>::ReadDblNumber("\nPlease Enter Amount : ");
        while (Amount > SendingClient.AccountBalance)
        {
            Amount = clsInputValidate<double>::ReadDblNumber("\nAmount Exceeds The Available Balance, Enter Another Amount : ");
        }
        return Amount;
    }
    static bool _PerformTransfer(clsBankClient &SendingClient, clsBankClient &ReceivingClient)
    {
        int Amount;
        char Answor = 'n';

        cout << "\nEnter Transfer Amount : ";
        cin >> Amount;

        while (Amount > SendingClient.AccountBalance) {

            cout << "\nAmount Exceeds The Available Balance, Enter Another Amount : ";
            cin >> Amount;
        }

        cout << "\nAre You Sure You Want To Perform This Operation [Y/N] ?  ";
        cin >> Answor;
        if (toupper(Answor) == 'Y') {

            cout << "\nTransfer Done Successfully\n";

            SendingClient.AccountBalance -= Amount;
            ReceivingClient.AccountBalance += Amount;

            SendingClient.Save();
            ReceivingClient.Save();

            _PrintClientCard(SendingClient);
            _PrintClientCard(ReceivingClient);
        }
        return true;
    }
public:

    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\n\t    Transfer Screen\n");
       
        string Sender;    
        string Receiver;

        cout << "\nPlease Enter Account Number To Transfer From : ";
        cin >> Sender;

        while (!clsBankClient::IsClientExist(Sender))
        {
            cout << "Account Number [" << Sender << "] Not Found!, ";
            cout << "\nPlease Enter Account Number To Transfer From : ";
            cin >> Sender;
        }
        
        clsBankClient SendingClient = clsBankClient::Find(Sender);
        _PrintClientCard(SendingClient);

        cout << "\nPlease Enter Account Number To Transfer To : ";
        cin >> Receiver;

        while (!clsBankClient::IsClientExist(Receiver))
        {
            cout << "Account Number [" << Receiver << "] Not Found!, ";
            cout << "\nsPlease Enter Account Number To Transfer To : ";
            cin >> Receiver;
        }
        clsBankClient ReceivingClient = clsBankClient::Find(Receiver);
        _PrintClientCard(ReceivingClient);
        
        // First Method ...

        double Amount = _ReadAmount(SendingClient);

        char Answor = 'n';
        cout << "\nAre You Sure You Want To Perform This Operation [Y/N] ?  ";
        cin >> Answor;
        if (toupper(Answor) == 'Y') {

            SendingClient.Transfer(Amount, ReceivingClient);
            cout << "\nTransfer Done Successfully\n";
            _PrintClientCard(SendingClient);
            _PrintClientCard(ReceivingClient);
        }
  
        // Another Method ... You Will Use Just this function >>
        // >> _PerformTransfer(SendingClient, ReceivingClient);
    }
};

