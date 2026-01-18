#pragma once


#include "clsInputValidate.h"
#include "clsPerson.h"
#include "Global.h"
#include "clsScreen.h"


class clsDepositeScreen : protected clsScreen{



private:
	static void _PrintClientInfo(clsPerson& Client) {
		cout << "======================\n";
		cout << "Client Info: \n";
		cout << "======================\n";
		cout << "\nAccount Number: " << Client.AccountNumber;
		cout << "\nAccount Balance: " << Client.AccountBalance;
		cout << "\n\n=======================\n";
	}

	static string _ReadAccountNumber() {

		string AccountNumber;
		cout << "\n\nPlease, Enter your account number: ";
		cin >> AccountNumber;
		return AccountNumber;

	}
	static string _ReadPassword() {

		string Password;
		cout << "\n\nPlease, Enter your Password: ";
		cin >> Password;
		return Password;
	}


public:

	static void ShowDepositScreen() {

		clsScreen::_ScreenHeader("\t\t  Deposite Screen\n");

		string AccountNumber = _ReadAccountNumber();
		string Password = _ReadPassword();

		while (!(clsPerson::IsClientExist(AccountNumber, Password))) {
			cout << "Client with [" << AccountNumber << "] wasn't found!, try again";
			cin >> AccountNumber;
		}

		CurrentClient = clsPerson::Find(AccountNumber, Password);
		_PrintClientInfo(CurrentClient);


		double Amount = 0;
		cout << "Please, enter deposite amount: ";
		Amount = clsInputValidate::ReadDblNumber();

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this operation? <[Y] / [N]>:  ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y') {

			CurrentClient.Deposit(Amount);
			cout << "\nOpertion has been Successfully!\n";
			cout << "\n->Your Balance Now is : " << CurrentClient.AccountBalance;
		}
		else {
			cout << "\nOperation was incompleted";
		}


	}












};