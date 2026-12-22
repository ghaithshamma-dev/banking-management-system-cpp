#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"
#include <fstream>
class clsLoginScreen :protected clsScreen
{

private:
     
    static  bool _Login()
    {
        bool LoginFaild = false;

        string Username, Password;
        short Counter = 0;
        do
        {
           
            if (LoginFaild)
            {
                Counter++;
                cout << "\nInvlaid Username/Password!";
                cout << "\nYou have "<<(3-Counter)<<" Trials to Login \n\n";
            }
            if (Counter == 3) {
                cout << "You Are Locked after 3 Faild trials \n";
                return false;
            }
           
            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

            

        } while (LoginFaild);
        CurrentUser.RegisterLogin();
        clsMainScreen::ShowMainMenue();
        return true;
    }
   
public:


    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");
        return _Login();

    }


};
