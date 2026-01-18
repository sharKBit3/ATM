#pragma once

#include <iostream>


#include "clsInputValidate.h"
#include "clsPerson.h"
#include "Global.h"
#include "clsScreen.h"

using namespace std;

class clsQuickWithDraw : protected clsScreen{



private:

    static short ReadOption() {

        short ReadOption;
        cout << "Choose an option between <[1] - [9]>";
        ReadOption = clsInputValidate::ReadIntNumberBetween(1, 9, "Choose an option between <[1] - [9]>");
        return ReadOption;

    }

   
    

    static short getQuickWithDrawAmount(short QuickWithDrawOption)
    {
        

            switch (QuickWithDrawOption)
            {
            case 1:
                return  20;
            case 2:
                return 50;
            case 3:
                return 100;
            case 4:
                return 200;
            case 5:
                return 400;
            case 6:
                return 600;
            case 7:
                return 800;
            case 8:
                return 1000;
            default:
                return 0;

            }
       
    }


    static void PerformQuickWithdraw() {

        string AccountNumber, Pass;
        
        cout << "\nAccountNumber: ";
        cin >> AccountNumber;

        cout << "\nPassword: ";
        cin >> Pass;

            CurrentClient = clsPerson::Find(AccountNumber, Pass);

            if (CurrentClient.Withdraw(getQuickWithDrawAmount(ReadOption()))) {
                
                cout << "\nOpertion has been Successfully!\n";
                cout << "\n->Your Balance Now is : " << CurrentClient.AccountBalance;

            }
            else {

                cout << "\nOperation was incompleted";
                cout << "\n->Your Balance Now is : " << CurrentClient.AccountBalance;

            }
       


    }


public:

   static  void ShowQuickWithdrawScreen()
    {

        system("cls");
        cout << "===========================================\n";
        cout << "\t\tQuick Withdraw\n";
        cout << "===========================================\n";
        cout << "\t[1] 20\t\t[2] 50\n";
        cout << "\t[3] 100\t\t[4] 200\n";
        cout << "\t[5] 400\t\t[6] 600\n";
        cout << "\t[7] 800\t\t[8] 1000\n";
        cout << "\t[9] Exit\n";
        cout << "===========================================\n";
        PerformQuickWithdraw();
    }









};