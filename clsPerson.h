#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "clsString.h"
#include "clsInputvalidate.h"


using namespace std;


class clsPerson {


private:

    enum enMode { _eUpdateMode = 0, _eEmptyMode = 1 };
   
    enMode _Mode;

    string _AccountNumber;
    string _Password;
    string _Name;
    string _Phone;

    double _AccountBalance;

    bool _MarkForDelete = false;


     static clsPerson _ConvertLinetoObject(string Line, string Seperator = "#//#")
    {
        vector <string> vClient;
        vClient = clsString::Split(Line, Seperator);

        return clsPerson(enMode::_eUpdateMode, vClient[0], vClient[1], vClient[2],
            vClient[3], stod(vClient[4]));

    }

    static string _ConvertObjectToLine(clsPerson Client, string Seperator = "#//#")
    {

        string stCurrencyRecord = "";

        stCurrencyRecord += Client._AccountNumber + Seperator;
        stCurrencyRecord += Client._Password + Seperator;
        stCurrencyRecord += Client._Name + Seperator;
        stCurrencyRecord += Client._Phone + Seperator;
        stCurrencyRecord += to_string(Client._AccountBalance);


        return stCurrencyRecord;

    }

   static clsPerson _GetEmptyClientObject()
   {
       return clsPerson(enMode::_eEmptyMode, "", "", "", "", 0);
   }







   static  vector <clsPerson> _LoadClientsDataFromFile()
   {

       vector <clsPerson> vClients;

       fstream MyFile;
       MyFile.open("Clients.txt", ios::in);//read Mode

       if (MyFile.is_open())
       {

           string Line;


           while (getline(MyFile, Line))
           {

               clsPerson Client = _ConvertLinetoObject(Line);

               vClients.push_back(Client);
           }

           MyFile.close();

       }

       return vClients;

   }


   static void _SaveCleintsDataToFile(vector <clsPerson> vClients)
   {

       fstream MyFile;
       MyFile.open("Clients.txt", ios::out);//overwrite

       string DataLine;

       if (MyFile.is_open())
       {

           for (clsPerson C : vClients)
           {
               if (C.MarkForDelete() == false)
               
               DataLine = _ConvertObjectToLine(C);
               MyFile << DataLine << endl;

           }

           MyFile.close();

       }

   }

   void _Update()
   {
       vector <clsPerson> _vClients;
       _vClients = _LoadClientsDataFromFile();

       for (clsPerson& C : _vClients)
       {
           if (C.GetAccountNumber() == GetAccountNumber())
           {
               C = *this;
               break;
           }

       }

       _SaveCleintsDataToFile(_vClients);

   }



















public:


    clsPerson(enMode Mode, string AccountNumber, string Password, string Name, string Phone, double AccountBalance) {
        
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _Password = Password;
        _Name = Name;
        _Phone = Phone;
        _AccountBalance = AccountBalance;

    }
    bool MarkForDelete() {
        return _MarkForDelete;
    }
    void SetAccountNumber(string AccountNumber) {
        _AccountNumber = AccountNumber;
    }

    string GetAccountNumber() {
        return _AccountNumber;
    }

    __declspec(property(get = GetAccountNumber, put = SetAccountNumber)) string AccountNumber;

    void SetPassword(string Password) {
        _Password = Password;
    }

    string GetPassword() {
        return _Password;
    }

    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetName(string Name) {
        _Name = Name;
    }

    string GetName() {
        return _Name;
    }

    __declspec(property(get = GetName, put = SetName)) string Name;

    void SetPhone(string Phone) {
        _Phone = Phone;
    }

    string GetPhone() {
        return _Phone;
    }

    __declspec(property(get = GetPhone, put = SetPhone)) string Phone;

    void SetAccountBalance(double AccountBalance) {
        _AccountBalance = AccountBalance;
    }

    double GetAccountBalance() {
        return _AccountBalance;
    }

    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double AccountBalance;



    //////////////////////////////








    bool IsEmpty() {
        return (_Mode == enMode::_eEmptyMode);
    }





    static clsPerson Find(string AccountNumber, string Password)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsPerson Client = _ConvertLinetoObject(Line);
                if (Client.GetAccountNumber() == AccountNumber && Client.Password == Password)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }


    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };
     enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::_eEmptyMode:
            return svFaildEmptyObject;

        case enMode::_eUpdateMode:
            _Update();
            return svSucceeded;

        }


    }


     void Deposit(double Amount) {

         _AccountBalance += Amount;
         Save();
     }

     bool Withdraw(double Amount) {
         
         if (Amount > _AccountBalance) {
             return false;
         }
         else {
             _AccountBalance -= Amount;
             Save();
         }
         
     }
     static bool IsClientExist(string AccountNumber, string AccountPassword)
     {

         clsPerson Client = clsPerson::Find(AccountNumber, AccountPassword );
         return (!Client.IsEmpty());
     }
     
};