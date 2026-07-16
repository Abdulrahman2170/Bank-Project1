#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
#include<vector>

using namespace std;
string FileName = "Clients.txt";

struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkDelete = false;
};

enum enMainMenuOptions
{
	ShowClientList = 1,
	AddNewClientt = 2,
	DeleteClient = 3,
	UpdateClient = 4,
	FindClient = 5,
	Exit = 6
};

void PerformMainMenuOption(enMainMenuOptions Choice);

string ReadAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease Enter Account Number? ";
	cin >> AccountNumber;
	return AccountNumber;
}

sClient ReadNewClient()
{
	sClient Client;
	cout << "Enter Account Number:";
	getline(cin >> ws, Client.AccountNumber);
	cout << "Enter PinCode:";
	getline(cin, Client.PinCode);
	cout << "Enter Name";
	getline(cin, Client.Name);
	cout << "Enter Phone:";
	getline(cin, Client.Phone);
	cout << "Enter Account Balanc:";
	cin >> Client.AccountBalance;
	return Client;
}


vector<string> SplitString(string S1, string Delim)
{
	vector <string> vString;
	short pos = 0;
	string sWord;
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);

		}
		S1.erase(0, pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

string ConvertRecordToLine(const sClient& Client, string Separator = "#//#")
{
	string stClientRecord;
	stClientRecord += Client.AccountNumber + Separator;
	stClientRecord += Client.PinCode + Separator;
	stClientRecord += Client.Name + Separator;
	stClientRecord += Client.Phone + Separator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

sClient ConvertLineToRecord(string Line, string Separator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Separator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);
	return Client;
}

vector<sClient> LoadClientsDatafromFile(string FileName)
{
	vector<sClient>vClient;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		sClient Client;
		string Line;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClient.push_back(Client);
		}

		MyFile.close();
	}
	return vClient;
}

void SaveClientsDataToFile(string FileName, const vector<sClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string DataLine;
	if (MyFile.is_open())
	{
		for (const sClient& C : vClients)
		{
			if (C.MarkDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}

}

bool FindClientByAccountNumber(string AccountNumber, const vector<sClient>& vClients, sClient& Client)
{
	for (const sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkDelete = true;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\n\nEnter PinCode? ";
	getline(cin >> ws, Client.PinCode);
	cout << "Enter Name? ";
	getline(cin, Client.Name);
	cout << "Enter Phone? ";
	getline(cin, Client.Phone);
	cout << "Enter AccountBalance? ";
	cin >> Client.AccountBalance;
	return Client;
}

void PrintClientRecord(const sClient& Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(const vector<sClient>& vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ")Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (const sClient& Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client = ReadNewClient();
	AddDataLineToFile(FileName, ConvertRecordToLine(Client));
}

void AddClients()
{
	char addmore = 'Y';
	do
	{
		system("cls");
		cout << "Adding New Client:";
		AddNewClient();
		cout << "Client added successfully,do u want to add more client? Y/N?";
		cin >> addmore;
	} while (toupper(addmore) == 'Y');
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccountNumber(AccountNumber,
				vClients);
			SaveClientsDataToFile(FileName, vClients);

			vClients = LoadClientsDatafromFile(FileName);
			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
		return false;
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';
	if (FindClientByAccountNumber(AccountNumber, vClients,
		Client))
	{
		PrintClientRecord(Client);
		cout << "\n\nAre you sure you want update this client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientsDataToFile(FileName, vClients);
			cout << "\n\nClient Updated Successfully.";
			return true;
		}
		return false;
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
		return false;
	}
}

void ShowFindClientScreen(const vector<sClient>& vClients)
{
	sClient Client;
	string AccountNumber = ReadAccountNumber();
	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nThe following are the client details:\n";
		PrintClientRecord(Client);
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
	}
}

void ShowDeleteClientScreen(vector<sClient>& vClients)
{
	cout << "\n-------------------------------------\n";
	cout << "\tDelete Client Screen";
	cout << "\n-------------------------------------\n";

	string AccountNumber = ReadAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen(vector<sClient>& vClients)
{
	cout << "\n-------------------------------------\n";
	cout << "\tUpdate Client Screen";
	cout << "\n-------------------------------------\n";

	string AccountNumber = ReadAccountNumber();

	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowAddNewClientsScreen()
{
	cout << "\n-----------------------------------------\n";
	cout << "\tAdd New Clients Screen";
	cout << "\n-----------------------------------------\n";

	AddClients();
}

void ShowEndScreen()
{
	cout << "\n---------------------------------\n";
	cout << "\tProgram Ends :-)";
	cout << "\n---------------------------------\n";
}

short ReadMainMenuOption()
{
	short Choice;

	cout << "Choose what do you want to do? [1 to 6]? ";
	cin >> Choice;

	return Choice;
}

void ShowMainMenu()
{
	system("cls");

	cout << "===========================================\n";
	cout << "\t\tMain Menu Screen\n";
	cout << "===========================================\n";

	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Exit.\n";

	cout << "===========================================\n";

	PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOption());
}

void PerformMainMenuOption(enMainMenuOptions Choice)
{
	vector<sClient> vClients = LoadClientsDatafromFile(FileName);

	switch (Choice)
	{
	case ShowClientList:
		system("cls");
		PrintAllClientsData(vClients);
		break;

	case AddNewClientt:
		system("cls");
		ShowAddNewClientsScreen();
		break;

	case DeleteClient:
		system("cls");
		ShowDeleteClientScreen(vClients);
		break;

	case UpdateClient:
		system("cls");
		ShowUpdateClientScreen(vClients);
		break;

	case FindClient:
		system("cls");
		ShowFindClientScreen(vClients);
		break;

	case Exit:
		system("cls");
		ShowEndScreen();
		return;
	}

	cout << "\n\nPress any key to go back to Main Menu...";
	system("pause>0");

	ShowMainMenu();
}

int main()
{
	ShowMainMenu();

	return 0;
}