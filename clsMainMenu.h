#pragma once

#include <iostream>
#include <string>

#include "clsInputValidate.h"
#include "clsQuickWithDraw.h"
#include "clsDepositeScreen.h"

using namespace std;

class clsMainMenu {

private:


    enum enMainMenueOptions {
        eQucikWithdraw = 1, eDeposit = 2,
         eExit = 3
    };


    static short ReadMainMenueOption() {

       short ReadOption;
       cout << "Choose an option between <[1] - [3]>";
       ReadOption = clsInputValidate::ReadIntNumberBetween(1, 4, "Choose an option between <[1] - [3]>");
       cout << "Your Balance is " << CurrentClient.AccountBalance << "\n";
       return ReadOption;

    }


    static void _GobackMainMenu() {
        cout << "\n\n<Press any key to back main menu>";
        system("pause>0");
        ShowMainMenu();
    }

    static void ShowQuickWithDraw() {

        clsQuickWithDraw::ShowQuickWithdrawScreen();
    }

    static void ShowDeposit() {

        clsDepositeScreen::ShowDepositScreen();

    }



    static  void PerformMainMenu(enMainMenueOptions SwitchOptions) {
        
        system("cls");
        switch (SwitchOptions) {
        case enMainMenueOptions::eQucikWithdraw:
            ShowQuickWithDraw();
            _GobackMainMenu();
            break;

        case enMainMenueOptions::eDeposit:
            ShowDeposit();
            _GobackMainMenu();
            break;

       

        case enMainMenueOptions::eExit:

            break;
        }

    }


public:


    static void ShowMainMenu()
    {
        system("cls");
        cout << "===========================================\n";
        cout << "\t\tATM Main Menu Screen\n";
        cout << "===========================================\n";
        cout << "\t[1] Quick Withdraw.\n";
        cout << "\t[2] Deposit\n";
        cout << "\t[3] Logout.\n";
        cout << "===========================================\n";


        PerformMainMenu((enMainMenueOptions)ReadMainMenueOption());
    }




};