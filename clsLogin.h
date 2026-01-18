#pragma once


#include <iostream>


#include "clsPerson.h" 
#include "clsMainMenu.h"
#include "Global.h"
#include "clsScreen.h"

class clsLogin : protected clsScreen
{






private:


    static bool _LoadClientInfo(string AccountNumber, string PinCode)
    {

        if (clsPerson::IsClientExist(AccountNumber, PinCode))
        {
            return true;
        }
        else {
            return false;
        }
    }

public:




    static void Login()
    {
        clsScreen::_ScreenHeader("\t\t Login Screen\n");

        bool LoginFaild = false;
        string AccountNumber, PinCode;
        do
        {
            
            if (LoginFaild)
            {
                cout << "Invlaid Account Number/PinCode!\n";
            }

            cout << "Enter Account Number? ";
            cin >> AccountNumber;

            cout << "Enter Pin? ";
            cin >> PinCode;
            LoginFaild = !_LoadClientInfo(AccountNumber, PinCode);

        } while (LoginFaild);

        clsMainMenu::ShowMainMenu();

    }










};