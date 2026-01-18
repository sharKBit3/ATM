#pragma once


#include <iostream>
#include <iomanip>

#include "clsDate.h"
#include "Global.h"
#include "clsPerson.h"


#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define WHITE   "\033[37m"

using namespace std;





class clsScreen {


protected:


    static void _PrintDate()
    {
        cout << WHITE << "\nDate: " << clsDate::DateToString(clsDate()) << RESET << "\n\n";
    }


    static void _ScreenHeader(string Title, string SubTitle = " ")
    {


        cout << "\t\t\t\t\t=======================================";
        cout << "\n\n\t\t\t\t " << Title;

        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;

        }
        cout << "\n\t\t\t\t\t=======================================\n\n";



        if (clsPerson::IsClientExist(CurrentClient.AccountNumber, CurrentClient.Password))
        {
            cout << GREEN << "Account Number: " << CurrentClient.AccountNumber << RESET;
        }


        _PrintDate();

    }

 
    

















};