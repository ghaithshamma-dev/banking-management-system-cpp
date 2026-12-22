#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsString.h"
#include "clsPerson.h"
#include "clsUtil.h"
#include "clsInputValidate.h"
using namespace std;

class clsBankClient:public clsPerson 
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1 ,AddNewMode=2};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
    bool _MarkedForDelete = false;

    string _PreparTransferLogRecord(float Amount,clsBankClient DestinationClient,string UserName, string Seperator = "#//#") {
        string TransferLogRecord = "";
       TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
       TransferLogRecord += AccountNumber() + Seperator;
       TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
       TransferLogRecord += to_string(Amount)+Seperator;
       TransferLogRecord += to_string(AccountBalance) + Seperator;
       TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
       TransferLogRecord += UserName;
        return TransferLogRecord;
    }
    void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName) {

        string stDataLine = _PreparTransferLogRecord(Amount,DestinationClient,UserName);
        fstream MyFile;
        MyFile.open("TransfersLog.txt",ios::out|ios::app);
        if (MyFile.is_open()) {

            MyFile << stDataLine << endl;
            MyFile.close();
        }


    }
	static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

	}
    struct stTrnsferLogRecord;

    static stTrnsferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#")
    {
        stTrnsferLogRecord TrnsferLogRecord;

        vector <string> vTrnsferLogRecordLine = clsString::Split(Line, Seperator);
        TrnsferLogRecord.DateTime = vTrnsferLogRecordLine[0];
        TrnsferLogRecord.SourceAccountNumber = vTrnsferLogRecordLine[1];
        TrnsferLogRecord.DestinationAccountNumber = vTrnsferLogRecordLine[2];
        TrnsferLogRecord.Amount = stod(vTrnsferLogRecordLine[3]);
        TrnsferLogRecord.srcBalanceAfter = stod(vTrnsferLogRecordLine[4]);
        TrnsferLogRecord.destBalanceAfter = stod(vTrnsferLogRecordLine[5]);
        TrnsferLogRecord.UserName = vTrnsferLogRecordLine[6];

        return TrnsferLogRecord;

    }
   
    static string _ConvertClientObjecttoLine(clsBankClient Client, string Seperator = "#//#")
    {
        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance) ;
        return stClientRecord;
    }
    static vector<clsBankClient> _LoadClientDataFromFile() {
        vector <clsBankClient> vClient;
        fstream MyFile;
        MyFile.open("Clients.txt",ios::in);
        if (MyFile.is_open()) {

            string Line;

            while (getline(MyFile, Line)) {
               
                clsBankClient Client=_ConvertLinetoClientObject(Line);
                vClient.push_back(Client);

            }
            MyFile.close();

        }
        return vClient;

    }
	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }
    static void _SaveClientsDataToFile(vector <clsBankClient> vClients) {

        fstream MyFile;
        MyFile.open("Clients.txt",ios::out);
        string DataLine;
        if (MyFile.is_open()) {
            
            for (clsBankClient C : vClients) {
                if (C.MarkedForDeleted() == false) {
                  
                    DataLine = _ConvertClientObjecttoLine(C);
                    
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }



    }
    void _Update() {
        vector <clsBankClient>_vClient;
        _vClient = _LoadClientDataFromFile();
        for (clsBankClient& C : _vClient) {
            if (C.AccountNumber() == AccountNumber()) {
                C = *this;
                break;
            }
        }
        _SaveClientsDataToFile(_vClient);
    }
    void _AddNew() {
        _AddDataLineToFile(_ConvertClientObjecttoLine(*this));
    }
public:

    struct stTrnsferLogRecord
    {
        string DateTime;
        string SourceAccountNumber;
        string DestinationAccountNumber;
        float Amount;
        float srcBalanceAfter;
        float destBalanceAfter;
        string UserName;

    };

	clsBankClient(enMode Mode, string FirstName, string LastName,
		string Email, string Phone, string AccountNumber, string PinCode,
		float AccountBalance) :
		clsPerson(FirstName, LastName, Email, Phone)

	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

   
    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }


    string AccountNumber()
    {
        return _AccountNumber;
    }
    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }
    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    
    static clsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }
    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }
   
    enum enSaveResult {svFaildEmptyObject=0,svSucceeded=1,svFaildAccountNumberExist=2};
    enSaveResult Save() {
        switch (_Mode) {
        case enMode::EmptyMode: {
            return enSaveResult::svFaildEmptyObject;
            
        }
        case enMode::UpdateMode: {
            _Update();
            return enSaveResult::svSucceeded;
            break;
        }
        case enMode::AddNewMode:
            if (clsBankClient::IsClientExist(_AccountNumber)) {
                return enSaveResult::svFaildAccountNumberExist;
            }
            else {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResult::svSucceeded;
            }

        }

    }
    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber) {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }
    bool Delete() {
        vector<clsBankClient>vClient = _LoadClientDataFromFile();
        for (clsBankClient& C : vClient) {
            if (C.AccountNumber() == _AccountNumber) {

                C._MarkedForDelete = true;
                break;
            }

        }
        _SaveClientsDataToFile(vClient);
        *this = _GetEmptyClientObject();
        return true;
    }
    static vector <clsBankClient> GetClientsList() {
        return _LoadClientDataFromFile();
    }
    static double GetTotalBalances()
    {
        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        double TotalBalances = 0;

        for (clsBankClient Client : vClients)
        {

            TotalBalances += Client.AccountBalance;
        }

        return TotalBalances;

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
    bool Transfer(float Amount,clsBankClient & DestinationClient, string UserName) {

        if (Amount > AccountBalance)
        {
            return false;
        }
        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        _RegisterTransferLog(Amount, DestinationClient, UserName);
        return true;
    }

    static  vector <stTrnsferLogRecord> GetTransfersLogList()
    {
        vector <stTrnsferLogRecord> vTransferLogRecord;

        fstream MyFile;
        MyFile.open("TransfersLog.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;

            stTrnsferLogRecord TransferRecord;

            while (getline(MyFile, Line))
            {

                TransferRecord = _ConvertTransferLogLineToRecord(Line);

                vTransferLogRecord.push_back(TransferRecord);

            }

            MyFile.close();

        }

        return vTransferLogRecord;

    }


};