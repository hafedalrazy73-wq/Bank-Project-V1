// Bank project1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<fstream>
using namespace std;

const string FileName = "BankClients.txt";

enum enOptionType { ShowAllClient=1,AddClients=2,DeleteClient=3,UpdateClient=4,FindClient=5,Exit=6};

struct stClient {
    string Name = "";
    string AccountNumber = "";
    string PinCode = "";
    string Phone = "";
    double AccountBalance = 0;
    bool IsMarkToDelete = false;
    bool IsMarkToUpdate = false;

   
};


vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    size_t pos = 0;
    string sWord; // define a string variable
    // use find() function to get the position of the delimiters
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length()); /* erase() until
        positon and move to next word. */
    }
    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }
    return vString;
}

string ConvertRecordToLine(stClient ClientData,string del="#//#")
{
    string line = "";
    
    line += ClientData.AccountNumber + del;
    line += ClientData.PinCode + del;
    line += ClientData.Name + del;
    line += ClientData.Phone + del;
    line += to_string(ClientData.AccountBalance);
    return line;

}
stClient ConvertLineToRecord(string line,string del= "#//#")
{
    stClient ClientData;
    vector<string > vClient;

    
    vClient = SplitString(line,del);
    ClientData.AccountNumber = vClient[0];
    ClientData.PinCode = vClient[1];
    ClientData.Name = vClient[2];
    ClientData.Phone = vClient[3];
    ClientData.AccountBalance =stod(vClient[4]);
    return ClientData;

}

bool ClientAlradyExist(string AccountNumber)
{

    fstream File;
    File.open(FileName, ios::in);
    if (File.is_open())
    {
        stClient ClientData;
        string DataLine;
        while (getline(File, DataLine))
        {
            ClientData = ConvertLineToRecord(DataLine);
            if (ClientData.AccountNumber == AccountNumber)
                return true;
        }
        File.close();
    }

    return false;
}
string ReadClientAccounNumber()
{
    stClient ClientData;

    bool IsFailed = false;
    cout << "\n\nAdd Client:\n";


    do {
        if (IsFailed)
            cout << "\nClient whith has already exist enter another one: ";
        else
        {
            cout << "\nEnter account number: ";

        }
        getline(cin >> ws, ClientData.AccountNumber);
        IsFailed = ClientAlradyExist(ClientData.AccountNumber);

    } while (IsFailed);

    return ClientData.AccountNumber;
}

stClient ReadClientData(bool  WantAccountNumber =  true,string AccountNumber=" ")
{
    stClient ClientData;
    //ClientData.AccountNumber = AccountNumber;
    ClientData.AccountNumber = AccountNumber;
    if (WantAccountNumber == true)
    {
        ClientData.AccountNumber = ReadClientAccounNumber();
    }

    cout << "\nEnter Name: ";
    getline(cin>>ws , ClientData.Name);

    cout << "\nEnter PinCode: ";
    getline(cin, ClientData.PinCode);

    cout << "\nEnter phone number: ";
    getline(cin, ClientData.Phone);
    cout << "\nEnter account balance: ";
    cin >> ClientData.AccountBalance;
    return ClientData;
}

vector <stClient> LoadCleintsDataFromFile(string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);//read Mode
    if (MyFile.is_open())
    { 
        string Line;
        stClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}

void AddNewClient(string FileNmae,stClient ClientData)
{ 
    string DataLine;
    fstream File;
    
    
        
            File.open(FileName, ios::app );
            if (File.is_open())
            {
                DataLine = ConvertRecordToLine(ClientData);
                File << DataLine << endl;

                File.close();
            }
  
       
 }


void AddClient(vector<stClient>&vClient)
{
    char answer = 'u';
    
    
    do {
        AddNewClient(FileName, ReadClientData());
        vClient = LoadCleintsDataFromFile(FileName);

        cout << "\n\033[32mClient added successfully :-)\033[0m,do you want to another client? (Y/n)\n";
        cin >> answer;

    } while (answer == 'y' || answer == 'Y');

}
void ShowAddNewClientScreen(vector<stClient>&vClient)
{
    cout << "\n------------------------------------------\n";
    cout << "\t\tAdd new client screen\n";
    cout << "------------------------------------------\n";
    AddClient(vClient);
    
}

void PrintClientRecod(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;

}

void PrintAllClient(vector<stClient>&vClient)
{
    cout << "\n-------------------------------------------------------------------------------------------------------\n";

    cout << "\n\t\t\t\t\t\033[35mClient list(" << vClient.size() << ")\033[0m\t\t\t\t\n";
    cout << "\n-------------------------------------------------------------------------------------------------------\n";
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n-------------------------------------------------------------------------------------------------------\n";

    if (vClient.size() == 0)
    {
        cout << "File is empty.\n";
    }

    else

    {
        for (stClient c : vClient)
        {
            PrintClientRecod(c);
            cout << endl;
        }
    }
    cout << "\n-------------------------------------------------------------------------------------------------------\n";

}

vector<stClient>  SaveClientToFile(string FileName, vector<stClient>vClient)
{

    fstream File;
    File.open(FileName, ios::out);
    if (File.is_open())
    {
        string Data;
        
            for (stClient c : vClient)
 {
                if (c.IsMarkToDelete == false) {
                    Data = ConvertRecordToLine(c);
                    File << Data << endl;
                }


            }
            File.close();

        }
        return vClient;
    
}

bool FindClientInFile(string AccountNumber,stClient& Client, vector<stClient>vClientData)
{
    
    for (stClient c : vClientData)
    {
        if (c.AccountNumber == AccountNumber)
        {
            Client = c;
            return true;
        }
        
    }
    
        return false;
}

bool MarkToDelete(string AccountNumber, vector<stClient> &vClient)
{
    
    for (stClient &c : vClient)
    {
        if (c.AccountNumber == AccountNumber)
        {
            c.IsMarkToDelete = true;
            return true;
        }

    }
    return false;


  } 

void PrintClientCard(stClient ClientData)
{
    cout << "\nThe following are the client details: \n";
    cout << "Client account Number: " << ClientData.AccountNumber << endl;
    cout << "Client pin code      : " << ClientData.PinCode << endl;
    cout << "Client name          : " << ClientData.Name << endl;
    cout << "Client phone number  : " << ClientData.Phone << endl;
    cout << "Client balance       : " << ClientData.AccountBalance << endl;

}

bool DeleteClientFromFile( vector<stClient> &vClient,string AccountNumber)
{
    stClient Client;
    char answer='u';
    if (FindClientInFile(AccountNumber, Client,vClient))
    {
        PrintClientCard(Client);
        cout << "Are you sure,you want to delete this client? (Y/N)  ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
           
            MarkToDelete(AccountNumber, vClient);
            SaveClientToFile(FileName,vClient);
            vClient = LoadCleintsDataFromFile(FileName);
            cout << "\n\033[32mClient deleted successfully.\033[0m\n";
            return true;
        }
        
    }
    else {

        cout << "Client with(" << AccountNumber << ") not found in file.\n";
            return false;

    }
}

string Readstring(string message)
{
    string st;
    cout << message ;
    getline(cin>>ws, st);
    return st;

} 

bool UpateClientInfo(string AccountNumber, vector<stClient>&vClient)
{
    stClient ClientData;
    char answer = 'o';

    if (FindClientInFile(AccountNumber, ClientData, vClient))
    {
        PrintClientCard(ClientData);

        cout << "Are you sure, you want to update this client? (Y/N) ";
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
        {
            for (stClient &c : vClient)
            {
                if (c.AccountNumber == AccountNumber)
                {
                    c = ReadClientData(false,AccountNumber);//This will replace by ReadClientData c is vClient becuase &
                    break;

                }
                
            }
            SaveClientToFile(FileName, vClient);

            vClient = LoadCleintsDataFromFile(FileName);

            return true;

                }

           
    }

    else
    {
        cout << "\033[31mClient with account number(" << AccountNumber << ") is not found\330[0m.\n";
        return false;
    }
}

bool FindClientDeteils(string AccountNumber, vector<stClient>vClient)
{
    stClient ClientData;

    if (FindClientInFile(AccountNumber, ClientData, vClient))
    {
        PrintClientCard(ClientData);
        return true;
    }
    else 
    {
        cout << "\n\033[31mClient with account number(" << AccountNumber << ") is not found\033[0m.\n";
        return false;
    }

}

void PrintMenuScreen()
{
    cout << "\n\033[34m====================================================================\033[0m\n";
    cout  << setw(43) << right <<"Main Menu Screen" ;
    cout << "\n\033[34m====================================================================\033[0m\n";

    cout << "\t\t[1] Show Client List.\n";
    cout << "\t\t[2] Add new Client.\n";
    cout << "\t\t[3] Delete Client.\n";
    cout << "\t\t[4] Update Cleint Info.\n";
    cout << "\t\t[5] Find Client.\n";
    cout << "\t\t[6] Exit.\n";
    cout << "\n\033[34m====================================================================\033[0m\n";



}
short ReadNum()
{
    short Number = 0;
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> Number;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\033[31mInvalid choice,\033[0menter a valid one: ";
        cin >> Number;
    };
        




    return Number;
}
void PerfomMainMenueScrean()
{
    vector<stClient>     vClientData = LoadCleintsDataFromFile(FileName);
    string AccountNumber = "";
    short  Choice = 0;
    do {
        
        PrintMenuScreen();
        Choice = ReadNum();

        int counter = 0;
        
            switch (Choice)
            {
            case enOptionType::ShowAllClient:
            {
                if (counter > 0)//This ensure that if we did add we will load Clients Data again 
                {
                    vClientData = LoadCleintsDataFromFile(FileName);
                }

                system("cls");
                PrintAllClient(vClientData);
                cout << "Press any key to go back to main Menue...";
                system("pause>0");
                system("cls");


                break;
            }
            case enOptionType::AddClients:
            {
                counter++;
                system("cls");
                
                ShowAddNewClientScreen(vClientData);

                cout << "Press any key to go back to main Menue...";
                system("pause>0");
                system("cls");


                break;

            }
            case enOptionType::DeleteClient:
            {
                system("cls");

                AccountNumber = Readstring("Enter an account number to delete: ");
                DeleteClientFromFile(vClientData, AccountNumber);
                cout << "Press any key to go back to main Menue...";
                system("pause>0");
                system("cls");

               // counter++;

                break;
            }
            case UpdateClient:
            {
                system("cls");

                AccountNumber = Readstring("Enter an account number to update: ");

                UpateClientInfo(AccountNumber, vClientData);
                cout << "Press any key to go back to main Menue...";
                system("pause>0");
                system("cls");


                break;
            }
            case FindClient:
            {
                counter++;
                system("cls");

                AccountNumber = Readstring("Enter an account number to look for: ");
                FindClientDeteils(AccountNumber, vClientData);
                cout << "Press any key to go back to main Menue...";
                system("pause>0");
                system("cls");


                break;
            }
            case Exit:
            {
                exit(0);
                
            }
            default:
            {
               // system("cls");

                cout << "\033[31mInvalid choice\033[0m, enter a valid choice again: ";
                cin>>Choice;
            }

            };
        
        } while (Choice <= 6);
    exit(0);

}

void StartMainMenu()
{
    
       string PassWord= Readstring("Enter your password: ");
        
	   for (int i = 1; i < 3; i++)
       {
           if (PassWord == "admin")
           {
               PerfomMainMenueScrean();
               break;
           }
           else
           {
               cout << "\033[31mErorr,invalid password, try again: \033[0m" << endl;;
               PassWord = Readstring("Enter your password: ");
           }
       }
       cout << "\n\t\t\033[31mSorry, you got block :-( \033[0m";

}




int main()
 
{

     StartMainMenu();

    system("pause>0");
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
