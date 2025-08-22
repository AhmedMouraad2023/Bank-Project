#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";
void ShowHeader(string HeadLine);
void StartProgram();

struct sClient
{
	string AccountNumber;
	string PINCode;
	string Name;
	string Phone;
	double Balance;
	bool MarkForDelete = false;
};

enum eMainMenu { ShowList = 1, AddNew = 2, Delete = 3, Update = 4, Find = 5, Exit = 6 };

string ReadAccountNumber()
{
	string AccountN;

	cout << "Enter account number: ";
	getline(cin >> ws, AccountN);

	return AccountN;
}

eMainMenu ReadUserChoice()
{
	short Number;

	do
	{
		cout << "Choose what do you want to do? [1 to 6]: ";
		cin >> Number;

	} while (Number < 1 || Number > 6);

	return (eMainMenu)Number;
}

vector<string> SplitString(string Line, string Delim = "#//#")
{
	short Pos = 0;
	string Word = "";
	vector<string> vWords;

	while ((Pos = Line.find(Delim)) != Line.npos)
	{
		Word = Line.substr(0, Pos);

		if (Word != "")
			vWords.push_back(Word);

		Line.erase(0, Pos + Delim.length());
	}

	if (Line != "")
		vWords.push_back(Line);

	return vWords;
}

string ConvertRecordToLine(sClient Client, string Delim = "#//#")
{
	string Line;

	Line += Client.AccountNumber + Delim;
	Line += Client.PINCode + Delim;
	Line += Client.Name + Delim;
	Line += Client.Phone + Delim;
	Line += to_string(Client.Balance);

	return Line;
}

sClient ConvertLineToRecord(string Line)
{
	vector<string> vWords = SplitString(Line);
	sClient Client;

	Client.AccountNumber = vWords[0];
	Client.PINCode = vWords[1];
	Client.Name = vWords[2];
	Client.Phone = vWords[3];
	Client.Balance = stod(vWords[4]);

	return Client;
}

vector<sClient> LoadDataFromFile(string FileName)
{
	string Line;
	sClient Client;
	vector<sClient> vClients;

	fstream ClientsFile;
	ClientsFile.open(ClientsFileName, ios::in);

	if (ClientsFile.is_open())
	{
		while (getline(ClientsFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}

		ClientsFile.close();
	}

	return vClients;
}

sClient ReadUpdateToClientData(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "Enter client data: \n\n";

	cout << "Enter PIN code: ";
	getline(cin >> ws, Client.PINCode);

	cout << "Enter name    : ";
	getline(cin, Client.Name);

	cout << "Enter phone   : ";
	getline(cin, Client.Phone);

	cout << "Enter Balance : ";
	cin >> Client.Balance;

	return Client;
}

bool FindClientByAccountNumber(string AccountNumber, sClient& Client, vector<sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (AccountNumber == C.AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

void UpdateClient(string AccountNumber, vector<sClient>& vClients)
{
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client = ReadUpdateToClientData(AccountNumber);
			return;
		}
	}
}

void MarkClientForDelete(string AccountNumber, vector<sClient>& vClients)
{
	for (sClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.MarkForDelete = true;
			return;
		}

	}
}

void PrintClientCard(sClient Client)
{
	cout << "The following are the client details: \n";
	cout << "------------------------------------\n";
	cout << "Account number: " << Client.AccountNumber << endl;
	cout << "PIN Code      : " << Client.PINCode << endl;
	cout << "Name          : " << Client.Name << endl;
	cout << "Phone         : " << Client.Phone << endl;
	cout << "Balance       : " << Client.Balance << endl;
	cout << "------------------------------------\n";
}

void SaveDataLineToFile(vector<sClient>& vClients)
{
	string Line;
	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::out);

	if (ClientsFile.is_open())
	{
		for (sClient& C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				Line = ConvertRecordToLine(C);
				ClientsFile << Line << endl;
			}
		}

		ClientsFile.close();
	}

}

void DeleteClientByAccountNumber(vector<sClient>& vClients)
{
	sClient Client;
	char Confermaion;

	system("cls");

	ShowHeader("Delete Client Screen");

	string AccountNumber = ReadAccountNumber();

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		PrintClientCard(Client);

		cout << "Are you sure you want to delete this client? Y/N: ";
		cin >> Confermaion;

		if (toupper(Confermaion) == 'Y')
		{
			MarkClientForDelete(AccountNumber, vClients);
			SaveDataLineToFile(vClients);
			cout << "Client deleted successfully.\n";
		}
	}
	else
		cout << "Client with account number [" << AccountNumber << "] is not found.\n";
}

void UpdateClientByAccountNumber(vector<sClient>& vClients)
{
	sClient Client;
	char Confermation;

	system("cls");

	ShowHeader("Update Client Info Screen");

	string AccountNumber = ReadAccountNumber();

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		PrintClientCard(Client);

		cout << "Are you sure you want to update this client? Y/N: ";
		cin >> Confermation;

		if (toupper(Confermation) == 'Y')
		{
			UpdateClient(AccountNumber, vClients);
			SaveDataLineToFile(vClients);
			cout << "Clients updated successfully.\n";
		}
	}
	else
		cout << "Client with account number[" << AccountNumber << "] Is not found.\n";
}

void ShowHeader(string HeadLine)
{
	cout << "================================================================\n";
	cout << "\t\t\t" << HeadLine << "\n";
	cout << "================================================================\n";
}

void AddNewClient(vector<sClient>& vClients)
{
	sClient Client;
	char AddMore = 'Y';

	while (toupper(AddMore) == 'Y')
	{
		system("cls");

		ShowHeader("Add New Clients Screen");

		cout << "Adding new client: \n\n";

		cout << "Enter account number: ";
		getline(cin >> ws, Client.AccountNumber);

		for (sClient& C : vClients)
		{
			if (Client.AccountNumber == C.AccountNumber)
			{
				cout << "Client with account number [" << Client.AccountNumber << "] Already exists, Enter another account number: ";
				getline(cin >> ws, Client.AccountNumber);
				cout << endl;
			}
		}

		cout << "Enter PIN code      : ";
		getline(cin, Client.PINCode);

		cout << "Enter name          : ";
		getline(cin, Client.Name);

		cout << "Enter phone         : ";
		getline(cin, Client.Phone);

		cout << "Enter balance       : ";
		cin >> Client.Balance;

		vClients.push_back(Client);
		SaveDataLineToFile(vClients);

		cout << "Client added successfully, Do you want to add more clients? Y/N: ";
		cin >> AddMore;

	}

}

void FindClient(vector<sClient> vClients)
{
	system("cls");

	ShowHeader("Find Client Screen");

	string AccountNumber = ReadAccountNumber();
	sClient Client;

	if (FindClientByAccountNumber(AccountNumber, Client, vClients))
	{
		PrintClientCard(Client);
	}
	else
		cout << "Client with account number[" << AccountNumber << "] Is not found.\n";
}

void ShowClientRecord(sClient Client)
{
	cout << "| " << left << setw(15) << Client.AccountNumber;
	cout << "| " << left << setw(10) << Client.PINCode;
	cout << "| " << left << setw(50) << Client.Name;
	cout << "| " << left << setw(12) << Client.Phone;
	cout << "| " << left << setw(12) << Client.Balance;
}

void ShowClientsList(vector<sClient> vClients)
{
	system("cls");
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).\n";
	cout << "__________________________________________________________________________________________________________\n\n";
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "PIN Code";
	cout << "| " << left << setw(50) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n__________________________________________________________________________________________________________\n\n";

	for (sClient& Client : vClients)
	{
		ShowClientRecord(Client);
		cout << endl;
	}

	cout << "__________________________________________________________________________________________________________\n\n";
}

void ShowMainMenuScreen()
{
	cout << "================================================================\n";
	cout << "\t\t\tMain Menu Screen\n";
	cout << "================================================================\n";
	cout << " [1] Show clients list.\n";
	cout << " [2] Add new client.\n";
	cout << " [3] Delete client.\n";
	cout << " [4] Update client.\n";
	cout << " [5] Find client.\n";
	cout << " [6] Exit.\n";
	cout << "================================================================\n";
}

void GoBackToMainMenuScreen()
{
	cout << "\nPress any key to go back to main menu screen...\n";
	system("pause");

	system("cls");

	StartProgram();
}

void StartProgram()
{
	vector<sClient> vClients;
	
	ShowMainMenuScreen();

	eMainMenu MainMenuOptions = ReadUserChoice();

	switch (MainMenuOptions)
	{
	case ::ShowList:
		vClients = LoadDataFromFile(ClientsFileName);
		ShowClientsList(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::AddNew:
		vClients = LoadDataFromFile(ClientsFileName);
		AddNewClient(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::Delete:
		vClients = LoadDataFromFile(ClientsFileName);
		DeleteClientByAccountNumber(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::Update:
		vClients = LoadDataFromFile(ClientsFileName);
		UpdateClientByAccountNumber(vClients);
		GoBackToMainMenuScreen();
		break;

	case ::Find:
		vClients = LoadDataFromFile(ClientsFileName);
		FindClient(vClients);
		GoBackToMainMenuScreen();
		break;
	case ::Exit:
		system("cls");
		ShowHeader("Program Ends :-)");
		break;
	}

}

int main()
{
	StartProgram();
}