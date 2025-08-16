#include<iostream>
#include<iomanip>
#include<fstream>  // FOR FILE HANDLING
#include<ctime> //FOR GETTING CURRENT DATE
#include<vector>
#include <conio.h> // For getch() to hide password

using namespace std;

const int msize = 3;	 // Maximum number of MYKAD ticket categories
const int fsize = 2;	 // Maximum number of foreigner ticket categories
const int size = 99;	 // Maximum number of users or tickets

// ARRAY TO TRACK THE TOTAL NUMBER OF TICKETS AND TOTAL AMOUNT FOR BOTH MYKAD AND FOREIGNER TICKETS
int totalTicketsMYKAD[size] = {0};				// Total tickets sold for MYKAD
double totalAmountMYKAD[size] = {0.0};			// Total revenue for MYKAD tickets
int totalTicketsForeigner[size] = {0};			// Total tickets sold for foreigners
double totalAmountForeigner[size] = {0.0};		// Total revenue for foreigner tickets
int userIndex = 0;                              // TO TRACK THE NUMBER OF USERS
double totalDiscountPerUser[size] = {0.0};		// Tracks total discounts applied per user
const string validPromoCode = "DISCOUNT30";     // PROMO CODE
const double promoDiscount = 0.30; 				// Discount percentage (30%)

struct mykadticket            // STRUCT 1
{
    string category;	// Ticket category (e.g., Adult, Child, Senior)
    double price;		// Ticket price
};

struct foreignerticket        // STRUCT 2
{
    string category;	// Ticket category (e.g., Adult, Child)
    double price;		// Ticket price
};

// FUNCTION PROTOTYPE
void displayticket(); 
void ticketdata(mykadticket m[], foreignerticket f[]);    
void userInputmykad(mykadticket m[], foreignerticket f[], int ticket, ofstream &file);
void userInputforeigner(mykadticket m[], foreignerticket f[], int ticket, ofstream &file);
void printsummary(ofstream &file);
void readDataFromFile();
void frontpage();
void usercall (int &user);
void staffdisplay();
void printfileSummary(ofstream &file);
void editFileContent();
void deleteFileContent();

int main()
{
    mykadticket mlist[msize];		// Array for MYKAD ticket categories
    foreignerticket flist[fsize];	// Array for foreigner ticket categories
    string userSummary, password;
    int inputTicket;
    char anotherUser,menu;
	char exitstaff;
    int interface,contstaff;
    

    ticketdata(mlist, flist);        // FUNCTION CALL
	
	
	// OPEN A FILE TO WRITE USER INPUTS
    ofstream file("TicketSales.txt", ios::app);  // OPEN IN APPEND MODE
    if (!file) 
	{
        cerr << "Error opening file!";
        return 1;
    }
    file << "---- Ticket Sales Record ----\n";
    
    cout<<endl<<endl;

	do
	{
		usercall (interface);	// Prompt user for interface selection
		cout<<endl;
		if (interface==1)		// User ticket purchasing interface
		{
			do
    		{
      		 	cout << endl << endl;
       			frontpage();
        		displayticket();            // FUNCTION CALL DISPLAY TICKET ADMISSION
        		cout << "Enter [ 1 - MYKAD ticket | 0 - Foreigner ticket ] : ";
        		cin >> inputTicket;

        		// Validate input
        		while (inputTicket != 1 && inputTicket != 0) 
       			{
            		cout << "Invalid input! \nPlease enter [ 1 - MYKAD ticket | 0 - Foreigner ticket ] : ";
           			cin >> inputTicket;
        		}

        		if(inputTicket == 1)
        		{	
        			// Process MYKAD ticket purchase
            		userInputmykad(mlist, flist, inputTicket, file);        // FUNC CALL BUY TICKET FOR MYKAD AND PRINT RECEIPT
        		}

        		if(inputTicket == 0)
        		{
        			// Process foreigner ticket purchase
        	   		userInputforeigner(mlist, flist, inputTicket, file);    // FUNC CALL BUY TICKET FOR FOREIGNER AND PRINT RECEIPT
      		  	}
	
        		userIndex++;	// Increment user count
        
        		// ASK IF ANOTHER USER WANTS TO BUY TICKETS
        		cout << "\nIs there another user? (Y/N): ";
        		cin >> anotherUser;

    		} while (anotherUser == 'Y' || anotherUser == 'y');
		}
		
		
		else if (interface==2)		// Staff management interface
		{
			cout<<"Please enter password:";
			password = ""; // Clear the password variable
    		char ch;
    		
    		while (true) 
			{
        		ch = _getch(); // Capture a single character without displaying it
        	
        		if (ch == '\r') // Enter key (newline)
				{ 
         			break;
       		 	}
        	
        		if (ch == '\b') // Backspace key
				{ 
           		 	if (!password.empty()) 
					{
            	    	password.pop_back(); // Remove the last character
           		     	cout << "\b \b"; // Move the cursor back, overwrite with a space, and move back again
            		}
        		} 
				
				else 
				{
            		password.push_back(ch); // Add the character to the password
            		cout << '*'; // Display an asterisk
        		}
   	 		}
    		cout << endl;
			
			if (password=="sayurcampur884")		// Validate password
			{
				do
				{
					staffdisplay();		// Display staff menu
					cin>>contstaff;
					cout<<endl;
			
					if(contstaff==1)
					{
						// Print summary to console
						printsummary(file); 
					}
					
					else if(contstaff==2)
					{
						// READ EXISTING DATA FROM FILE
    					readDataFromFile();	
						printsummary(file);	
					}
					
					else if (contstaff == 3)
					{
						//edit existing data
   						editFileContent(); 
   					}
   					
   					else if (contstaff == 4)
   					{
   						// Delete specific data
               			deleteFileContent();
					}
					
					else
					{
						cout << "Quitting System.\nThank you for using the system." << endl;	
						return 0;
					}
					
					cout<<endl;
					cout<<" Do You Want To Continue In Staff System? [Y-Yes ||N-No] : ";
					cin>>exitstaff;
					
				} while( exitstaff=='y'||exitstaff=='Y');
			}
			else
			{
			cout<<"Wrong Password!"<<endl;
			}	
		}
		
		cout<<endl;
 		cout<<"Go Back To Menu? [Y-Yes ||N-No (Quit System)] : ";
		cin>>menu;
 
	} while (menu=='Y'|| menu=='y');

	cout << "\n\nThank you for using the ticketing system!"<<endl;
	
	// WRITE SUMMARY AND CLOSE THE FILE
   	printfileSummary(file);   
    file.close();
    
    return 0;
}

// FUNCTION DEFINITION

// System's Interface Function

void usercall (int &user)
{
	cout<<"-_-_-_-_-_-_-_-_-_-_-_________MENU_________-_-_-_-_-_-_-_-_-_-_-"<<endl;
	cout<<endl;
	cout<<"     _______________________________________________________"<<endl;
	cout<<"     ||  1- CUSTOMER SYSTEM    ||    2- STAFF SYSTEM      ||"<<endl;
	cout<<"     ||________________________||_________________________||"<<endl;
	cout<<endl;
	cout<<"-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-"<<endl;
	cout<<endl;
	cout<<"SELECTION: ";
	cin>> user;
}


void frontpage()
{
	cout<<"_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_"<<endl;
	cout<<endl;
	cout<<endl;
    cout << "      W   W  EEEEE  L       CCCC  OOO   M   M  EEEEE    TTTTT  OOO     TTTTT  H   H  EEEEE    ZZZZZ   OOO    OOO"<<endl;
    cout << "      W   W  E      L      C     O   O  MM MM  E          T   O   O      T    H   H  E           Z   O   O  O   O"<<endl;
    cout << "      W W W  EEEE   L      C     O   O  M M M  EEEE       T   O   O      T    HHHHH  EEEE       Z    O   O  O   O"<<endl;
    cout << "      WW WW  E      L      C     O   O  M   M  E          T   O   O      T    H   H  E         Z     O   O  O   O"<<endl;
    cout << "      W   W  EEEEE  LLLLL   CCCC  OOO   M   M  EEEEE      T    OOO       T    H   H  EEEEE    ZZZZZ   OOO    OOO"<<endl;
    cout<<endl;
    cout<<"_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_"<<endl;
    cout<<endl;
    
}


// Customer's Interface Function
void displayticket()  
{

    cout<<"                                                   ENTRANCE TICKET"<<endl;
    cout<<"\n                                             Ticket Price for Day Zoo"<<endl;
    cout<<"                 _____________________________________________________________________________________"<<endl;
    cout<<"                |                                    ADMISSION TICKET                                 |"<<endl;
    cout<<"                |_____________________________________________________________________________________|"<<endl;
    cout<<"                |              MYKAD            |   PRICE  |          FOREIGNER            |   PRICE  |"<<endl;
    cout<<"                |_______________________________|__________|_______________________________|__________|"<<endl;
    cout<<"                | Adult (age 13-59)             | RM 45.00 | Adult (age 13-59)             | RM 60.00 |"<<endl;
    cout<<"                | Children (age 4-12)           | RM 30.00 | Children (age 4-12)           | RM 40.00 |"<<endl;
    cout<<"                | Senior Citizen (age 60 above) | RM 30.00 |_______________________________|__________|"<<endl;
    cout<<"                |_______________________________|__________|"<<endl<<endl<<endl;
}


void ticketdata(mykadticket m[],foreignerticket f[])        //FUNC DEF 2 INITIALIZE DATA
{
    m[0].category = "Adult";
    m[0].price=45.00;
    m[1].category = "Children";
    m[1].price= 30.00;    
    m[2].category = "Senior Citizen";
    m[2].price= 30.00;

    f[0].category = "Adult";
    f[0].price= 60.00;
    f[1].category= "Children";
    f[1].price= 40.00;    
}    


void userInputmykad(mykadticket m[], foreignerticket f[], int ticket,  ofstream &file) 
{
    int typeTicket[size], buyTicket[size];
    double tp = 0.0,discount=0.0;
    bool proceed = true;
    string promoCode,name;
    string summary = " \t-MYKAD ticket-\n";
    
    cout<<endl;
	cout<<"Enter Customer Name: ";
    cin>>name;
    
 	//GET CURRENT TIME
    time_t now = time(0);
    tm*localTime = localtime(&now);
    
    //FORMAT DATE AND TIME MANUALLY
	char dateTime[20];
	strftime(dateTime, sizeof(dateTime), "%Y-%m-%d %H:%M:%S", localTime);

	file <<endl;
    file << "\n--- User " << name << " ---\n";
    file << "Date: " << dateTime <<endl;
    file << "MYKAD Tickets Purchased:\n";

    int i = 0;
    while (proceed && i < size) 
    {
    	
        cout << "\n-Category-" << endl;
        cout << " 1 : Adult" << endl;
        cout << " 2 : Children" << endl;
        cout << " 3 : Senior Citizen" << endl;
        cout << "Type : ";
        cin >> typeTicket[i];

        // VALIDATE TYPETICKET INPUT
        while (typeTicket[i] < 1 || typeTicket[i] > 3) 
		{
            cout << "\nInvalid choice! Please select \n 1 : Adult \n 2 : Children \n 3 : Senior Citizen : " << endl;
            cin >> typeTicket[i];
        }

        // ASK USER ABOUT QUANTITY
        cout << "\nHow many tickets do you want to buy for " << m[typeTicket[i] - 1].category << " ticket? : ";
        cin >> buyTicket[i];

        // CALCULATE TOTAL PAYMENT
        tp += buyTicket[i] * m[typeTicket[i] - 1].price;

        // STORE THE TICKET DATA
        totalTicketsMYKAD[userIndex] += buyTicket[i];
        totalAmountMYKAD[userIndex] += buyTicket[i] * m[typeTicket[i] - 1].price;

        // WRITE TO FILE
        file << buyTicket[i] << " x " << m[typeTicket[i] - 1].category<< " tickets @ RM " << m[typeTicket[i] - 1].price << " each"<<endl;

        // ASK IF USER WANTS TO BUY ANOTHER MYKAD TICKETS
        cout << "\nDo you want to buy another MYKAD ticket? [ 1 - YES | 0 - NO ] : ";
        cin >> proceed;

        i++;
    }

    // ASK FOR PROMO CODE
    cout << "\nDo you have a promo code? (Enter code or press Enter to skip): ";
    cin.ignore();
    getline(cin, promoCode);

    // VALIDATE PROMO CODE
    if (promoCode == validPromoCode) 
    {
        discount = tp * promoDiscount;
        cout << "\nPromo code applied! You received a 30% discount." << endl;
    } 

    else if (!promoCode.empty()) 
    {
        cout << "\nInvalid promo code. No discount applied." << endl;
        discount=0.0;
    }

    // WRITE TOTAL PAYMENT AND DISCOUNT TO FILE
    file << "Total Payment: RM " << fixed << setprecision(2) << tp << "\n\n";

    tp -= discount;        // APPLY DISCOUNT
    totalDiscountPerUser[userIndex] = discount;

    file << "Discount Applied: RM " << fixed << setprecision(2) << discount << endl;
    file << "Total After Discount: RM " << fixed << setprecision(2) << tp << endl;
    file<<endl;

    // DISPLAY RECEIPT
    cout << "\n\n" << summary;
    cout << "----------------------------------------------------------" << endl;
    cout << setw(10) << "QUANTITY" << setw(20) << "TICKET" << setw(20) << "AMOUNT (RM)" << endl;
    cout << "----------------------------------------------------------" << endl;
    
    for (int j = 0; j < i; j++)
    {
        cout << setw(10) << buyTicket[j] 
             << setw(20) << m[typeTicket[j] - 1].category 
             << setw(20) << fixed << setprecision(2) 
             << buyTicket[j] * m[typeTicket[j] - 1].price << endl;
    }
    
    cout << "----------------------------------------------------------" << endl;
    cout << setw(30) << "DISCOUNT" << setw(20) << -discount << endl;
    cout << setw(30) << "TOTAL PAYMENT" << setw(20) << tp << endl;
    cout << "----------------------------------------------------------" << endl;
    cout<<"ENJOY YOUR VISIT "<<name<< "! ^_^"<<endl<<endl;
}


void userInputforeigner(mykadticket m[], foreignerticket f[], int ticket, ofstream &file)
{
    int typeTicket[size], buyTicket[size];
    double tp = 0.0,discount=0.0;
    bool proceed = true;
    string promoCode,name;
    string summary = " \t-Foreigner ticket-\n";
    
    cout<<endl;
    cout<<"Enter Customer Name: ";
    cin>>name;
    
    //GET CURRENT TIME
    time_t now = time(0);
    tm*localTime = localtime(&now);
    
    //FORMAT DATE AND TIME MANUALLY
	char dateTime[20];
	strftime(dateTime, sizeof(dateTime), "%Y-%m-%d %H:%M:%S", localTime);

	file <<endl;
    file << "\n--- User " << name << " ---\n";
    file << "Date: " << dateTime <<endl;
    file << "Foreigner Tickets Purchased:\n";

    int i = 0;
    while (proceed && i < size) 
    {
        cout << "\n-Category-" << endl;
        cout << " 1 : Adult" << endl;
        cout << " 2 : Children" << endl;
        cout << "Type : ";
        cin >> typeTicket[i];

        // VALIDATE TYPETICKET INPUT
        while (typeTicket[i] < 1 || typeTicket[i] > 2) 
        {
            cout << "\nInvalid choice! Please select \n 1 : Adult \n 2 : Children : " << endl;
            cin >> typeTicket[i];
        }

        // ASK USER ABOUT QUANTITY
        cout << "\nHow many tickets do you want to buy for " << f[typeTicket[i] - 1].category << " ticket? : ";
        cin >> buyTicket[i];

        // CALCULATE TOTAL PAYMENT
        tp += buyTicket[i] * f[typeTicket[i] - 1].price;

        // STORE THE TICKET DATA
        totalTicketsForeigner[userIndex] += buyTicket[i];
        totalAmountForeigner[userIndex] += buyTicket[i] * f[typeTicket[i] - 1].price;

        // WRITE TO FILE
        file << buyTicket[i] << " x " << f[typeTicket[i] - 1].category<< " tickets @ RM " << f[typeTicket[i] - 1].price << " each"<<endl;

        // ASK IF USER WANTS TO BUY ANOTHER FOREIGNER TICKETS
        cout << "\nDo you want to buy another Foreigner ticket? [ 1 - YES | 0 - NO ] : ";
        cin >> proceed;

        i++;
    }

    // ASK FOR PROMO CODE
    cout << "\nDo you have a promo code? (Enter code or press Enter to skip): ";
    cin.ignore();
    getline(cin, promoCode);

    // VALIDATE PROMO CODE
    if (promoCode == validPromoCode) 
    {
        discount = tp * promoDiscount;
        cout << "\nPromo code applied! You received a 30% discount." << endl;
    } 

    else if (!promoCode.empty()) 
    {
        cout << "\nInvalid promo code. No discount applied." << endl;
        discount=0.0;
    }

    // WRITE TOTAL PAYMENT AND DISCOUNT TO FILE
    file << "Total Payment: RM " << fixed << setprecision(2) << tp << "\n\n";
    
    tp -= discount;  // APPLY DISCOUNT
    totalDiscountPerUser[userIndex] = discount; 

    file << "Discount Applied: RM " << fixed << setprecision(2) << discount << endl;
    file << "Total After Discount: RM " << fixed << setprecision(2) << tp << "\n\n";
    file<<endl;
    
    // DISPLAY RECEIPT
    cout << "\n\n" << summary;
    cout << "----------------------------------------------------------" << endl;
    cout << setw(10) << "QUANTITY" << setw(20) << "TICKET" << setw(20) << "AMOUNT (RM)" << endl;
    cout << "----------------------------------------------------------" << endl;
    
    for (int j = 0; j < i; j++)
    {
        cout << setw(10) << buyTicket[j] 
             << setw(20) << f[typeTicket[j] - 1].category 
             << setw(20) << fixed << setprecision(2) 
             << buyTicket[j] * f[typeTicket[j] - 1].price << endl;
    }
    
    cout << "----------------------------------------------------------" << endl;
    cout << setw(30) << "DISCOUNT" << setw(20) << -discount << endl;
    cout << setw(30) << "TOTAL PAYMENT" << setw(20) << tp << endl;
    cout << "----------------------------------------------------------" << endl;
    cout<<endl;
    cout<<"ENJOY YOUR VISIT "<<name<< "! ^_^"<<endl;
}


void readDataFromFile() 	// Staff's Interface Function
{
    ifstream file("TicketSales.txt");
    if (!file) 
	{
        cout << "No existing ticket sales data found. Starting fresh." << endl;
        return;
    }
    
    cout<<endl;
    cout<<"-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-"<<endl;
    cout<<endl;
    cout<<"                         PAST TRANSACTION"<<endl;
    cout<<endl;
    cout<<"-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-__-"<<endl;
    cout<<endl;
    string line; 
    
    while (getline(file, line)) 
	{
        cout << line << endl;
    }

    file.close();
}


void staffdisplay()
{
    cout << "  _____________________________________________________________________________________________________" << endl;
    cout << " || 1- Current   || 2- Past's Transactions  || 3- Edit File    || 4- Delete Specific || 6- Quit System ||" << endl;
    cout << " ||   Session's  ||                         ||   Content       ||   Content          ||                ||" << endl;
    cout << " ||   Summary    ||                         ||                 ||                    ||                ||" << endl;
    cout << " ||______________||_________________________||_________________||____________________||________________||" << endl<<endl;
    
    cout << "SELECTION: ";
}


void printsummary(ofstream &file) 
{
    cout << fixed << setprecision(2);
    int totalTickets = 0;
    double totalAmount = 0.0;
    double totalDiscount = 0.0;

    for (int i = 0; i < userIndex; i++) 
    {
        totalTickets += totalTicketsMYKAD[i]; 
        totalTickets += totalTicketsForeigner[i];

        totalAmount += totalAmountMYKAD[i]; 
        totalAmount += totalAmountForeigner[i];

        totalDiscount += totalDiscountPerUser[i]; 
    }
    
    //GET CURRENT TIME
    time_t now = time(0);
    tm*localTime = localtime(&now);
    
    //FORMAT DATE AND TIME MANUALLY
	char dateTime[20];

    cout << "\nSUMMARY OF TICKET SALES:\n";
    cout << setw(37) << left << "Total Tickets Of The Day " 
         << ": " << totalTickets << endl;
    cout << setw(37) << left << "Total Amount Before Discount" 
         << ": RM " << totalAmount << endl;
    cout << setw(37) << left << "Total Discount Given" 
         << ": RM " << totalDiscount << endl;
    cout << setw(37) << left << "Total Amount Collected After Discount" 
         << ": RM " << (totalAmount - totalDiscount) << endl;
}


void printfileSummary(ofstream &file) 
{
    cout << fixed << setprecision(2);
    int totalTickets = 0;
    double totalAmount = 0.0;
    double totalDiscount = 0.0;

    for (int i = 0; i < userIndex; i++) 
    {
        totalTickets += totalTicketsMYKAD[i]; 
        totalTickets += totalTicketsForeigner[i];

        totalAmount += totalAmountMYKAD[i]; 
        totalAmount += totalAmountForeigner[i];

        totalDiscount += totalDiscountPerUser[i]; 
    }
    
    //GET CURRENT TIME
    time_t now = time(0);
    tm*localTime = localtime(&now);
    
    //FORMAT DATE AND TIME MANUALLY
	char dateTime[20];
	strftime(dateTime, sizeof(dateTime), "%Y-%m-%d %H:%M:%S", localTime);

    file << "\nSUMMARY OF TICKET SALES FOR THE DAY:\n";
    file << "Date: " << dateTime <<endl;
    file << setw(37) << left << "Total Tickets" 
         << ": " << totalTickets << endl;
    file << setw(37) << left << "Total Amount Before Discount" 
         << ": RM " << totalAmount << endl;
    file << setw(37) << left << "Total Discount Given" 
         << ": RM " << totalDiscount << endl;
    file << setw(37) << left << "Total Amount Collected After Discount" 
         << ": RM " << (totalAmount - totalDiscount) << endl;
}


void editFileContent() 
{
    fstream file("TicketSales.txt", ios::in | ios::out);
    
    if (!file) 
	{
        cerr << "Error opening file for editing!" << endl;
        return;
    }

    // Read and display the content of the file first
    cout << "\n----- Current File Content -----\n";
    string line;
    vector<string> fileContent;  // To temporarily store file lines4
    while (getline(file, line)) 
	{
        fileContent.push_back(line);
        cout << fileContent.size() << ": " << line << endl; // Show line numbers
    }

    file.clear();  // Clear EOF flag to allow editing
    file.close();

    cout << "\nSelect a line number to edit (or 0 to exit): ";
    int lineNumber;
    cin >> lineNumber;

    // Validate line number
    if (lineNumber < 1 || lineNumber > fileContent.size()) 
	{
        cout << "Invalid line number! Exiting edit mode." << endl;
        return;
    }

    // Prompt the user to edit the selected line
    cout << "Enter the new content for line " << lineNumber << ": ";
    cin.ignore();
    string newContent;
    getline(cin, newContent);

    // Update the specific line in the file content
    fileContent[lineNumber - 1] = newContent;

    // Rewrite the entire file with updated content
    file.open("TicketSales.txt", ios::out | ios::trunc);
    
    if (!file) 
	{
        cerr << "Error opening file for writing!" << endl;
        return;
    }
    
    for (const string &line : fileContent) 
	{
        file << line << endl;
    }

    cout << "Line " << lineNumber << " has been successfully updated." << endl;
    file.close();
}


void deleteFileContent() 
{
    fstream file("TicketSales.txt", ios::in);
    
    if (!file) 
	{
        cerr << "Error opening file for deletion!" << endl;
        return;
    }

    // Read and display the content of the file first
    cout << "\n----- Current File Content -----\n";
    string line;
    vector<string> fileContent; // Temporarily store file lines
    
    while (getline(file, line)) 
	{
        fileContent.push_back(line);
        cout << fileContent.size() << ": " << line << endl; // Show line numbers
    }

    file.close();

    if (fileContent.empty()) 
	{
        cout << "The file is empty! Nothing to delete." << endl;
        return;
    }

    // Prompt the user to select a line number to delete
    cout << "\nSelect a line number to delete (or 0 to exit): ";
    int lineNumber;
    cin >> lineNumber;

    // Validate the line number
    if (lineNumber == 0) 
	{
        cout << "Exiting delete mode." << endl;
        return;
    }
    
    if (lineNumber < 1 || lineNumber > fileContent.size()) 
	{
        cout << "Invalid line number! Exiting delete mode." << endl;
        return;
    }

    // Remove the specific line from the file content
    fileContent.erase(fileContent.begin() + lineNumber - 1);

    // Rewrite the entire file with updated content
    file.open("TicketSales.txt", ios::out | ios::trunc);
    
    if (!file)
	{
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    for (const string &line : fileContent) 
	{
        file << line << endl;
    }

    cout << "Line " << lineNumber << " has been successfully deleted." << endl;
    file.close();
}

 
