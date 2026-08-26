//==========================================
//        Project 1 - Bank System 1
//==========================================

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

//========================================
//          Decleration
//========================================

void GoToBackMainMenu();
void StartBankSystem();
void GoToBackTransactionMenu();
//==========================================
//                Data
//==========================================

const string FileName = "BankClients.txt";

struct stClient
{
	string AccountNumber;
	string PinCode;
	string FullName;
	string PhoneNumber;
	double AccountBalance;
	bool MarkForDelete = false;
};

//===========================================
//              Input Data.
//===========================================

string ReadAccountNumber()
{
	string AccountNumber;

	cout << "Enter Account Number ?\n";
	cin >> AccountNumber;

	return AccountNumber;
}

stClient ReadClientData(string AccountNumber)
{
	stClient NewClient;

	NewClient.AccountNumber = AccountNumber;

	cout << "Enter Pin Code ?\n";
	getline(cin>>ws, NewClient.PinCode);

	cout << "Enter Full Name ?\n";
	getline(cin, NewClient.FullName);

	cout << "Enter Phone Number ?\n";
	getline(cin, NewClient.PhoneNumber);

	cout << "Enter Account Balance ?\n";
	cin >> NewClient.AccountBalance;

	return NewClient;
}

short ReadChoice()
{
	short Choice;

	do
	{
		cout << "Choese What do you want to do? [1 to 7]\n";
		cin >> Choice;

	} while (Choice > 7 || Choice < 1);

	return Choice;
}

short ReadTransactionChoice()
{
	short Choice;

	do
	{
		cout << "Choese What do you want to do? [1 to 4]\n";
		cin >> Choice;

	} while (Choice > 4 || Choice < 1);

	return Choice;
}

double ReadDepositeAmount()
{
	double DepositeAmount;

	do
	{
		cout << "\nPlease Enter Deposite Amount ? \n";
		cin >> DepositeAmount;
	} while (DepositeAmount < 1);
	

	return DepositeAmount;
}

double ReadWithdrawAmoun(stClient& Client)
{
	double WithdrawAmount;

	do
	{
		cout << "\nPlease Enter Withraw Amount ? \n";
		cin >> WithdrawAmount;


	} while (WithdrawAmount <= 0 || WithdrawAmount > Client.AccountBalance);

	return WithdrawAmount;
}

//==========================================
//           Conversation                   
//==========================================

vector <string> SplitString(string S, string Sperator="#//#")
{
	vector <string> vSplit;

	short Pos = 0;
	string sWord = "";

	while ((Pos = S.find(Sperator)) != string::npos)
	{
		sWord = S.substr(0, Pos);

		if (sWord != "")
		{
			vSplit.push_back(sWord);
		}

		S.erase(0, Pos + Sperator.length());
	}

	if (S != "")
	{
		vSplit.push_back(S);

	}

	return vSplit;
}

stClient ConvertLineToRecord(string Line)
{
	stClient Client;

	vector <string> vClient = SplitString(Line);

	Client.AccountNumber = vClient[0];
	Client.PinCode = vClient[1];
	Client.FullName = vClient[2];
	Client.PhoneNumber = vClient[3];
	Client.AccountBalance = stod(vClient[4]);

	return Client;
}

string ConvertRecordToLine(stClient Client,string Sperator="#//#")
{
	string Line = "";

	Line += Client.AccountNumber + Sperator;
	Line += Client.PinCode + Sperator;
	Line += Client.FullName + Sperator;
	Line += Client.PhoneNumber + Sperator;
	Line += to_string(Client.AccountBalance);

	return Line;
}

//===========================================
//            File Operation.
//===========================================

vector <stClient> LoadDataFromFileToVecto(string FileName)
{
	vector <stClient> vClients;

	fstream MyFile;

	MyFile.open(FileName, ios::in);

	string Line;

	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			vClients.push_back(ConvertLineToRecord(Line));
		}

		MyFile.close();
	}

	return vClients;
}

void SaveDataToFile(stClient Client)
{
	fstream MyFile;

	MyFile.open(FileName,ios::out|ios::app);

	if (MyFile.is_open())
	{
		MyFile << ConvertRecordToLine(Client) << endl;

		MyFile.close();
	}
}

void SaveClientsDataToFile(vector <stClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		for (const stClient& Client : vClients)
		{
			if (Client.MarkForDelete == false)
			{
				MyFile << ConvertRecordToLine(Client) << endl;
			}
		}

		MyFile.close();
	}
}

//===========================================
//           DisPlay
//===========================================

void PrintClientCard(stClient Client)
{
	cout << "\n----------------------------------------------------\n";
	cout << "\nAccount Number |" << Client.AccountNumber << endl;
	cout << "Pin Code |" << Client.PinCode << endl;
	cout << "Full Name |" << Client.FullName << endl;
	cout << "Phone Number |" << Client.PhoneNumber << endl;
	cout << "Account Balance |" << Client.AccountBalance << endl;
	cout << "\n----------------------------------------------------\n";


}

//===========================================
//         Operation  : Update Client Data
//===========================================

bool CheckClienExiestByAccountNumberAndReturnStruct(string AccountNumber,stClient& Client)
{
	vector <stClient> vClients = LoadDataFromFileToVecto(FileName);

	for (const stClient& CurrentClient : vClients)
	{
		if (CurrentClient.AccountNumber == AccountNumber)
		{
			Client = CurrentClient;
			return true;
		}
	}

	return false;

}

void UpdateClientData()
{

	system("cls");

	cout << "============================================\n"
		<< "             Update Clients Data  :\n"
		<< "============================================\n\n";


	string AccountNumber;

	char Answer = 'n';
	char ConfirmUpdate = 'n';
	stClient Client;
	vector <stClient> vClients = LoadDataFromFileToVecto(FileName);

	do
	{
		AccountNumber = ReadAccountNumber();

		if (CheckClienExiestByAccountNumberAndReturnStruct(AccountNumber, Client))
		{
			PrintClientCard(Client);

			cout << "\nAre you sure you want to update this client? Y/N?\n";
			std::cin >> ConfirmUpdate;

			if (ConfirmUpdate == 'y' || ConfirmUpdate == 'Y')
			{
				for (stClient& CurrentClient : vClients)
				{
					if (CurrentClient.AccountNumber == AccountNumber)
					{
						CurrentClient = ReadClientData(AccountNumber);

						SaveClientsDataToFile(vClients);

						cout << "\n\nUpdated Successfully !\n";
						break;
					}
				
				}
			
			}

		}

		else
		{
			cout << "This Cliet For this Account Number  [" << AccountNumber << "] not Exiest\n";
		}

		cout << "\nDo you Want Updat Another Client Data ? Y/N ?\n";
		cin >> Answer;

	} while (Answer == 'y' || Answer == 'Y');
	
	GoToBackMainMenu();

}

//============================================
//        Operation  : Add New Client.
//============================================


bool CheckClienExiestByAccountNumber(string AccountNumber)
{
	vector <stClient> vClients = LoadDataFromFileToVecto(FileName);

	for (const stClient& CurrentClient : vClients)
	{
		if (CurrentClient.AccountNumber == AccountNumber)
		{
			//Client = CurrentClient;
			return true;
		}
	}

	return false;

}

void AddNewClient()
{

	system("cls");

	cout << "============================================\n"
		<< "             Add New Clients :\n"
		<< "============================================\n\n";

	
	char AddAnother = 'n';

	stClient AddClient;

	do
	{
		string AccountNumber = ReadAccountNumber();

		if (!CheckClienExiestByAccountNumber(AccountNumber))
		{
			AddClient = ReadClientData(AccountNumber);
			SaveDataToFile(AddClient);

			cout << "\nAdded Successfully!\n";
			
		}

		else
		{
			cout << "\nClient With [" << AccountNumber << "] already exiest !\n";
			
		}


		cout << "\nEnter another Client ? Y/N \n";
		cin >> AddAnother;
		
	}while (AddAnother == 'Y' || AddAnother == 'y');
	
	GoToBackMainMenu();

}

//============================================
//           Operation  : Delete Clients       
//============================================

bool MarkForDelete(string AccountNumber, vector <stClient>& vClients)
{
	for (stClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.MarkForDelete = true;
			return true;
		}
	}

	return false;
}

void DeleteClient()
{
	system("cls");

	cout << "============================================\n"
		<< "             Delete Clients :\n"
		<< "============================================\n\n";

	string AccountNumber = ReadAccountNumber();
	stClient Client;

	vector <stClient> vClients = LoadDataFromFileToVecto(FileName);

	char ConfirmAnswer = 'n';

	if(!CheckClienExiestByAccountNumberAndReturnStruct(AccountNumber,Client))
	{
		cout << "\nClient With Account Number (" << AccountNumber << ") is Not Found !\n";
		
	}
	else
	{
		PrintClientCard(Client);

		cout << "\nAre You Sure you Want To Delete This Client ? Y/N ?\n";
		cin >> ConfirmAnswer;

		if (ConfirmAnswer == 'y' || ConfirmAnswer == 'Y')
		{
			MarkForDelete(AccountNumber, vClients);

			SaveClientsDataToFile(vClients);

			cout << "\nDelete Client Successfully\n";
		}
		else
		{
			cout << "\nDeleted Operation Canceled \n";

		}
	}
	

	GoToBackMainMenu();


	
	
}

//============================================
//           Operation  : Find Client      
//============================================

void  FindClient()
{
	system("cls");

	cout << "============================================\n"
		<< "             Find Clients :\n"
		<< "============================================\n\n";

	string AccountNumber = ReadAccountNumber();
	stClient Client;

	if (!CheckClienExiestByAccountNumberAndReturnStruct(AccountNumber, Client))
	{
		cout << "\nClient With Account Number (" << AccountNumber << ") Not Exiest \n";
	}
	else
	{
		cout << "\nThe following are the client details :\n";
		PrintClientCard(Client);
	}

	GoToBackMainMenu();
}

//============================================
//           Operation  : Exiet      
//============================================

void ExietProgram()
{
	system("cls");

	cout << "============================================\n"
		<< "             Program End :-)\n"
		<< "============================================\n\n";

}

//===========================================
//            Show Clients List
//===========================================

void PrintClientRecord(stClient Client)
{
	cout << "|" << setw(15) << left << Client.AccountNumber;
	cout << "|" << setw(10) << left << Client.PinCode;
	cout << "|" << setw(40) << left << Client.FullName;
	cout << "|" << setw(12) << left << Client.PhoneNumber;
	cout << "|" << setw(12) << left << Client.AccountBalance;

}

void  ShowClientsList()
{
	system("cls");

	cout << "============================================\n"
		<< "              Show Clients List  :\n"
		<< "============================================\n\n";

	vector <stClient> vClients;
	vClients = LoadDataFromFileToVecto(FileName);

	cout << "\n\t\t\t\t\tClients List (" << vClients.size() << ") Clients.\n";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(10) << "Pin Code";
	cout << "|" << left << setw(40) << "Full Name";
	cout << "|" << left << setw(12) << "Phone";
	cout << "|" << left << setw(12) << "Account Balance";
	
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (stClient& Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	GoToBackMainMenu();
}

//============================================
//          Transaction 1 : Deposit
//============================================

void AddDepositeAmount(string AccountNumber, double DepositeAmount, vector <stClient>& vClients)
{
	for (stClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.AccountBalance = Client.AccountBalance + DepositeAmount;
			break;
		}
	}
}

void DepositeTransaction()
{
	string AccountNumber;
	stClient Client;
	vector <stClient> vClients;

	double DepositeAmount;

	bool ClientFound = false;

	char Confirm = 'n';
	

	do
	{
		AccountNumber = ReadAccountNumber();

		ClientFound = CheckClienExiestByAccountNumberAndReturnStruct(AccountNumber, Client);

		if (ClientFound==false)
		{
			cout << "\nThis Client With Account Number (" << AccountNumber << ") Not Found ! \n";
		}

	} while (ClientFound==false);

	
	PrintClientCard(Client);

	DepositeAmount = ReadDepositeAmount();

	cout << "\nAre You Sure you want Perfrom this transaction ? Y/N ?\n";
	cin >> Confirm;

	if (Confirm == 'y'||Confirm == 'Y')
	{
		vClients = LoadDataFromFileToVecto(FileName);
		AddDepositeAmount(AccountNumber, DepositeAmount, vClients);

		SaveClientsDataToFile(vClients);

		cout << "\nDeposite Transaction Successfully\n";
	}

	GoToBackTransactionMenu();
	
}

void ShowDepositeScreen()
{
	system("cls");

	cout << "============================================\n"
		 << "             Deposite Screen :\n"
		 << "============================================\n\n";
	
	DepositeTransaction();
}

//============================================
//          Transaction 2 : Withdraw
//============================================

void Withdraw(string AccountNumber, double WithdrawAmount, vector <stClient>& vClients)
{
	for (stClient& Client : vClients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.AccountBalance = Client.AccountBalance - WithdrawAmount;
			break;
		}
	}
}

void WithdrawTransaction()
{
	string AccountNumber;
	stClient Client;
	vector <stClient> vClients;

	double WithdrawAmount;

	bool ClientFound = false;

	char Confirm = 'n';


	do
	{
		AccountNumber = ReadAccountNumber();

		ClientFound = CheckClienExiestByAccountNumberAndReturnStruct(AccountNumber, Client);

		if (ClientFound == false)
		{
			cout << "\nThis Client With Account Number (" << AccountNumber << ") Not Found ! \n";
		}

	} while (ClientFound == false);

	PrintClientCard(Client);

	WithdrawAmount = ReadWithdrawAmoun(Client);

	cout << "\nAre You Sure you want Perfrom this transaction ? Y/N ?\n";
	cin >> Confirm;

	if (Confirm == 'Y' || Confirm == 'y')
	{
		vClients = LoadDataFromFileToVecto(FileName);
		Withdraw(AccountNumber, WithdrawAmount, vClients);

		SaveClientsDataToFile(vClients);

		cout << "\nWithdraw Transaction Successfully\n";
	}

	GoToBackTransactionMenu();

}

void ShowWithdrawScreen()
{
	system("cls");

	cout << "============================================\n"
		<< "             Withdraw Screen :\n"
		<< "============================================\n\n";

	WithdrawTransaction();
}

//============================================
//          Transaction 3 : Total Balances
//============================================

void PrintClientBalance(stClient Client)
{
	cout << "|" << setw(15) << left << Client.AccountNumber;
	cout << "|" << setw(40) << left << Client.FullName;
	cout << "|" << setw(12) << left << Client.AccountBalance;
}

void  BalancesClientsList()
{
	vector <stClient> vClients;
	vClients = LoadDataFromFileToVecto(FileName);

	double TotalBalances = 0;

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Clients.\n";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(40) << "Client Name";
	cout << "|" << left << setw(12) << "Account Balance";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (stClient& Client : vClients)
	{
		PrintClientBalance(Client);
		TotalBalances += Client.AccountBalance;
		cout << endl;
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "\n\t\t\t\t\t Total Balances  = " << TotalBalances << endl;

	GoToBackMainMenu();
}

void ShowBalancesScreen()
{
	system("cls");

	cout << "============================================\n"
		<< "             Total Balances   :\n"
		<< "============================================\n\n";

	BalancesClientsList();
}

//============================================
//             Transactions Menu
//============================================

void GoToBackTransactionMenu()
{
	cout << "\n\nPress any key to back to Transaction Menu.....";
	system("pause");
}

void ShowTransactionMenu()
{
	cout << "\n============================================\n"
		<< "	          Transaction Menu\n"
		<< "============================================\n\n";

	cout << "[1] Deposit.\n";
	cout << "[2] Withdraw.\n";
	cout << "[3] Total Balances.\n";
	cout << "[4] Main Menu.\n";
	cout << "\n============================================\n";
}

void StartTransactions()
{
	short TransactionChoice;

	do
	{
		system("cls");

		ShowTransactionMenu();

		TransactionChoice = ReadTransactionChoice();

		switch (TransactionChoice)
		{
		case 1:
			ShowDepositeScreen();
			break;

		case 2:
			ShowWithdrawScreen();
			break;

		case 3:
			ShowBalancesScreen();
			break;
		}

	} while (TransactionChoice !=4);

}

//============================================
//               Main Menu
//============================================

void GoToBackMainMenu()
{
	cout << "\n\nPress any key to back to Main Menu.....";
	system("pause");
}

void ShowMainMunu()
{
	

	cout << "\n============================================\n"
	   	 << "	             Main Menu\n"
		 << "============================================\n\n";

	cout  << "[1] Show Clients List.\n";
	cout  << "[2] Add New Client.\n";
	cout  << "[3] Delete Client.\n";
	cout  << "[4] Update Client Info.\n";
	cout  << "[5] Find Client.\n";
	cout  << "[6] Transaction Menu.\n";
	cout  << "[7] Exit.\n";

	cout << "\n============================================\n";

	
}

void StartBankSystem()
{
	short Choice;

	do
	{
		system("cls");

		ShowMainMunu();

		Choice = ReadChoice();

		switch (Choice)
		{
		case 1:
			ShowClientsList();
			break;

		case 2:
			AddNewClient();
			break;

		case 3:
			DeleteClient();
			break;
		case 4:
			UpdateClientData();
			break;
		case 5:
			FindClient();
			break;
		case 6:
			StartTransactions();
			break;
		case 7:
			ExietProgram();
			break;
		}

	} while (Choice != 7);
	
}

int main()
{

	StartBankSystem();

	return 0;
}