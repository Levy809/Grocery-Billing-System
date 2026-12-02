#include <iostream>
#include <fstream>
#include <cstring> // For strchr
#include <iomanip>
#include <sstream>
#include <vector>
#include <ctime>
#include <limits> // For numeric_limits
#include <regex>
#include <chrono>
#include <string>
#include <conio.h>
#include <algorithm>
#include <cctype>

using namespace std;

class Inventory {
    int itemID;
    char itemName[100];
    int rate;
    char expiryDate[20];
    char line[200]; // Buffer to hold the full line
    
	public:
	
	int getLastItemID() {
		ifstream fin("inventory.txt");
		char lastLine[200];  // A buffer to store the last line read from the file
		if (!fin || fin.eof()) {
		    return 0;  // If the file doesn't exist, start with ID 0
		}
		int lastID = 0;
		while (fin.getline(lastLine, sizeof(lastLine))) {
		    char* start = lastLine;
		    char* end = strchr(start, '|');
		        
		    if (end != nullptr) {
		        *end = '\0';
		        lastID = atoi(start);  // Convert the ID to an integer
		    }
		}
		fin.close();
		return lastID; 
	}
		
	Inventory() {
			itemID = getLastItemID();
	}	

	void addItemDetails() {
	    ofstream fout("inventory.txt", ios::app);
	    if (!fout) {
	        cout << "Error opening file for writing." << endl;
	        return;
	    }
	
	    itemID++; // Increment itemID for each new addition
	
	    // Input item name
	    cout << "Enter the item name: ";
	    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
	    cin.getline(itemName, sizeof(itemName));
	
	    // Input and validate rate
	    cout << "Enter the rate per piece/Kg/Litre: ";
	    while (true) {
	        cin >> rate;
	        if (cin.fail() || rate <= 0) {
	            cin.clear(); // Clear error flag
	            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
	            cout << "Invalid input. Please enter a positive rate: ";
	        } else {
	            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear leftover newline
	            break; // Valid input, exit loop
	        }
	    }
	
	    // Input and validate expiry date
	    regex datePattern(R"(^\d{4}-\d{2}-\d{2}$)");
	    bool validDate = false;
	    while (!validDate) {
	        cout << "Enter the expiry date (YYYY-MM-DD): ";
	        cin.getline(expiryDate, sizeof(expiryDate)); // Read the expiry date
	
	        if (strlen(expiryDate) == 0) {
	            cout << "Input cannot be empty. Please enter a valid expiry date." << endl;
	        } else if (regex_match(expiryDate, datePattern)) {
	            cout << "Valid expiry date format." << endl;
	            validDate = true; // Exit loop if the date is valid
	        } else {
	            cout << "Invalid expiry date format. Please enter in the format YYYY-MM-DD." << endl;
	        }
	    }
	
	    // Write details to file
	  fout << itemID << "|" << itemName << "|" << rate << "|" << expiryDate << endl;
	    cout << "Item added successfully with Item ID: " << itemID << endl;
	
	    // Pause to allow the user to view the output
	    system("pause");
	
	    fout.close();
	}
	
	void displayItemDetails() {
	    ifstream fin("inventory.txt");
	    if (!fin) {
	        cout << "File does not exist or is empty." << endl;
	        return;
	    }
	
	    cout << left << setw(5) << "ID"
	        << setw(15) << "Name"
	        << setw(10) << "Rate"
	        << setw(15) << "Expiry Date" << endl;
	    cout << "-----------------------------------------------------" << endl;
	
	    while (fin.getline(line, sizeof(line))) {
	        char* start = line;
	        char* end = nullptr;
	
	        // Extract ID
	        end = strchr(start, '|');
	        if (end != nullptr) {
	            *end = '\0';
	            cout << left << setw(5) << start;
	            start = end + 1;
	    	}
	
	        // Extract Name
	        end = strchr(start, '|');
	        if (end != nullptr) {
	            *end = '\0';
	            cout << setw(15) << start;
	            start = end + 1;
	        }
	
	        // Extract Rate
	        end = strchr(start, '|');
	        if (end != nullptr) {
	            *end = '\0';
	            cout << setw(10) << start;
	            start = end + 1;
	        }
				
	        // Extract Expiry Date
	        cout << setw(15) << start << endl;
	
	    }
		system("pause");	
	    fin.close();
	}
	
	void displayItemByID() {
	    int searchID;
	    cout << "Enter item ID to display: ";
	    cin >> searchID;
	
	    ifstream fin("inventory.txt");
	    if (!fin) {
	        cout << "File does not exist or is empty." << endl;
	        return;
	    }
	
	    bool found = false;
	        
	    cout << left << setw(5) << "ID"
	        << setw(15) << "Name"
	        << setw(10) << "Rate"
	        << setw(15) << "Expiry Date" << endl;
	    cout << "-----------------------------------------------------" << endl;
	
	    while (fin.getline(line, sizeof(line))) {
	        char* start = line;
	        char* end = nullptr;
	        int id;
	
	        // Extract ID
	        end = strchr(start, '|');
	        if (end != nullptr) {
	            *end = '\0';
	            id = atoi(start);  // Convert to integer ID
	            if (id == searchID) {
	                cout << left << setw(5) << id;
	
	                start = end + 1;
	
	                // Extract and display other fields (Name, Rate, Expiry Date)
	                end = strchr(start, '|');
	                *end = '\0'; cout << setw(15) << start;
	                start = end + 1;
	
	                end = strchr(start, '|');
	                *end = '\0'; cout << setw(10) << start;
	                start = end + 1;
	
	                cout << setw(15) << start << endl; // Remaining is expiry date
	                found = true;
	                break;
	            }
	        }
	    }
	
	    if (!found) {
	        cout << "Item with ID " << searchID << " not found." << endl;
	    }
		system("pause");
	    fin.close();
	}
	
	void updateItemDetails() {
		ifstream fin("inventory.txt"); // Open the original file for reading
		ofstream temp("Temp.txt");    // Open a temporary file for writing
		
		if (!fin || !temp) {
		    cout << "Error opening file for update." << endl;
		    return;
		}
		
		int searchID;
		cout << "Enter the item ID to update: ";
		cin >> searchID;
		
		bool found = false;
		char line[200]; // Buffer for storing each line
		
		while (fin.getline(line, sizeof(line))) {
		    char* start = line;
		    char* delimiter = strchr(start, '|'); // Find the first delimiter '|'
		
		    int id = atoi(start); // Convert ID to an integer
		
		    if (id == searchID) {
		        // Prompt user for new details
		        cout << "Enter new item name: ";
		        cin.ignore();
		        cin.getline(itemName, sizeof(itemName));
		
		        do {
		            cout << "Enter new rate per piece/Kg/Litre (must be positive): ";
		            cin >> rate;
		        } while (rate <= 0);
		
		        cout << "Enter new expiry date (YYYY-MM-DD): ";
		        cin.ignore();
		        cin.getline(expiryDate, sizeof(expiryDate));
		
		        // Write the updated record to the temporary file
		        temp << id << "|" << itemName << "|" << rate << "|" << expiryDate << endl;
		        found = true;
		        cout << "Item updated successfully!" << endl;
		    }
			else {
		        // Write unchanged record to the temporary file
		        temp << line << endl;
		    }
		}
		
		if (!found) {
		    cout << "Item with ID " << searchID << " not found." << endl;
		}
		
		fin.close();
		temp.close();
		
		// Replace the original file with the updated file
		if (remove("inventory.txt") != 0 || rename("Temp.txt", "inventory.txt") != 0) {
		    cout << "Error replacing the file!" << endl;
		}
	}	
};

// Item class definition
class Item{
private:
  string itemID;
  string itemName;
  int quantity;
  string expirationDate; // Format: YYYY-MM-DD

public:
  // Constructor
  Item(const string &id, const string &name, int rate, const string &expDate)
      : itemID(id), itemName(name), quantity(rate), expirationDate(expDate) {}

  // Getters
  string getID() const { return itemID; }
  string getName() const { return itemName; }
  int getQuantity() const { return quantity; }
  string getExpirationDate() const { return expirationDate; }

  // Check if the item is expiring soon (within one month)
  bool isExpiringSoon() const{
    return isWithinDateRange(0, 30); // Within 0 to 30 days
  }

  // Check if the item is already expired
  bool isExpired() const{
    return isWithinDateRange(-10000, -1); // Any date before today
  }

  // Display item details
  void display() const{
    cout << "   " << left << setw(10) << itemID
         << setw(20) << itemName
         << setw(10) << quantity
         << setw(15) << expirationDate << endl;
  }

private:
  // Helper function to check if the expiration date is within a range of days from today
  bool isWithinDateRange(int startDays, int endDays) const{
    // Parse expiration date
    int year, month, day;
    sscanf(expirationDate.c_str(), "%d-%d-%d", &year, &month, &day);
    chrono::system_clock::time_point now = chrono::system_clock::now();

    // Get current year, month, day
    time_t t = chrono::system_clock::to_time_t(now);
    tm *currentDate = localtime(&t);

    // Construct expiration date as a chrono time_point
    tm expDate = {0};
    expDate.tm_year = year - 1900;
    expDate.tm_mon = month - 1;
    expDate.tm_mday = day;
    time_t expTime = mktime(&expDate);

    // Compute time_point for expiration date
    chrono::system_clock::time_point expiration = chrono::system_clock::from_time_t(expTime);

    // Compute the range
    chrono::system_clock::time_point startRange = now + chrono::hours(24 * startDays);
    chrono::system_clock::time_point endRange = now + chrono::hours(24 * endDays);

    return expiration >= startRange && expiration <= endRange;
  }
};

// Function declarations
vector<Item> readInventory(const string &filename);
void checkExpiration(const vector<Item> &items);


// Function to read inventory from file
vector<Item> readInventory(const string &filename) {
  vector<Item> items;
  ifstream inFile(filename);
  if (!inFile){
    cerr << "Error: Could not open file " << filename << endl;
    return items;
  }

  string line;
  while (getline(inFile, line)) {
    stringstream ss(line);
    string id, name, expDate;
    int rate;

    getline(ss, id, '|');
    getline(ss, name, '|');
    ss >> rate;
    ss.ignore(); // Skip delimiter
    getline(ss, expDate, '|');

    items.emplace_back(id, name, rate, expDate);
  }

  inFile.close();
  return items;
}

// Function to check expiration dates and alert for expiring/expired items
void checkExpiration(const vector<Item> &items) {
  cout << "\n\n   ===========     Expiration Date Checker     ===========\n\n";

  bool alertGenerated = false;

  for (const auto &item : items) {
    if (item.isExpired()) {
      cout << "   ";
      cout << string(55, '-') << endl;
      cout << "   ";
      cout << left << setw(10) << "Item ID"
           << setw(20) << "Item Name"
           << setw(10) << "Quantity"
           << setw(15) << "Expiration Date" << endl;
      cout << "   ";
      cout << string(55, '-') << endl;
      alertGenerated = true;
      item.display();
      cout << "\n   >> ALERT: This item has already expired!\n";
      cout << "   >> Please remove it from the inventory.\n\n";
    }
    else if (item.isExpiringSoon()) {
      cout << "   ";
      cout << string(55, '-') << endl;
      cout << "   ";
      cout << left << setw(10) << "Item ID"
           << setw(20) << "Item Name"
           << setw(10) << "Rate"
           << setw(15) << "Expiration Date" << endl;
      cout << "   ";
      cout << string(55, '-') << endl;
      alertGenerated = true;
      item.display();
      cout << "\n   >> ALERT: This item is expiring within 1 month.\n";
      cout << "   >> Consider putting it on a Buy One Get One Free sale.\n\n";
      
    }
  }

  if (!alertGenerated){
    cout << "\n   All items are safe from expiration within the next month.\n\n\n";
  }
  system("pause");
}

// Supplier class definition
class Supplier {
private:
  string supplierID;
  string name;
  string address;
  string contactNumber;
  const string FILE_NAME = "supplier.txt";


public:

  // Default constructor
  Supplier() {}

  // Constructor with parameters
  Supplier(const string &id, const string &name, const string &address, const string &contact)
      : supplierID(id), name(name), address(address), contactNumber(contact) {}

  // Method to input supplier details with validation
  void inputDetails(const vector<string> &existingIDs) {
    cout << "\n";
    while (true) {
      cout << "\n Enter Supplier ID: ";
      cin >> supplierID;

      // Check uniqueness of supplier ID
      if (find(existingIDs.begin(), existingIDs.end(), supplierID) != existingIDs.end())
      {
        cout << "\n Error: Supplier ID already exists. Please enter a unique ID.\n";
        continue;
      }
      break;
    }

    cin.ignore(); // Handle the newline character
    while (true) {
      cout << "\n Enter Name: ";
      getline(cin, name);
      if (name.empty())
      {
        cout << "\n Error: Name cannot be empty. Please enter a valid name.\n";
        continue;
      }
      break;
    }

    cout << "\n Enter Address: ";
    getline(cin, address);

    while (true) {
      cout << "\n Enter Contact Number: ";
      getline(cin, contactNumber);
      if (!regex_match(contactNumber, regex("\\d{10}")))
      {
        cout << "\n Error: Contact Number must be 10 digits.\n";
        continue;
      }
      break;
    }
  }

  void updateDetails() {
    cout << "\n Enter Supplier ID: ";
    cin >> supplierID;
    cin.ignore(); // To handle the newline character
    while (true) {
      cout << "\n Enter Name: ";
      getline(cin, name);
      if (name.empty()) {
        cout << "\n Error: Name cannot be empty. Please enter a valid name.\n";
        continue;
      }
      break;
    }

    cout << "\n Enter Address: ";
    getline(cin, address);

    while (true) {
      cout << "\n Enter Contact Number: ";
      getline(cin, contactNumber);
      if (!regex_match(contactNumber, regex("\\d{10}")))
      {
        cout << "\n Error: Contact Number must be 10 digits.\n";
        continue;
      }
      break;
    }
  }

  // Method to display supplier details
  void displayDetails() const {
    cout << " " << left << setw(15) << supplierID
         << setw(20) << name
         << setw(20) << address
         << setw(15) << contactNumber << endl;
  }

  // Method to get Supplier ID
  string getID() const {
    return supplierID;
  }

  // Serialize supplier data to string for saving in file
  string serialize() const {
    return supplierID + "|" + name + "|" + address + "|" + contactNumber + "\n";
  }

  // Deserialize supplier data from string
  static Supplier deserialize(const string &data) {
    size_t pos1 = data.find('|');
    size_t pos2 = data.find('|', pos1 + 1);
    size_t pos3 = data.find('|', pos2 + 1);

    string id = data.substr(0, pos1);
    string name = data.substr(pos1 + 1, pos2 - pos1 - 1);
    string address = data.substr(pos2 + 1, pos3 - pos2 - 1);
    string contact = data.substr(pos3 + 1);

    return Supplier(id, name, address, contact);
  }
  
	  // Function to add a supplier
	void addSupplier() {
	  vector<string> existingIDs = getExistingSupplierIDs();
	  Supplier supplier;
	  supplier.inputDetails(existingIDs);
	
	  ofstream outFile(FILE_NAME, ios::app);
	  if (!outFile) {
	    cerr << "\n Error: Could not open file for writing!" << endl;
	    return;
	  }
	
	  outFile << supplier.serialize();
	  outFile.close();
	
	  cout << "\n Supplier added successfully!" << endl;
	}
	
	// Function to view supplier details
	void viewSupplier() {
	  string id;
	  cout << "\n Enter Supplier ID to view: ";
	  cin >> id;
	
	  ifstream inFile(FILE_NAME);
	  if (!inFile) {
	    cerr << "\n Error: Could not open file for reading!" << endl;
	    return;
	  }
	
	  string line;
	  bool found = false;
	
	  while (getline(inFile, line)) {
	    Supplier supplier = Supplier::deserialize(line);
	    if (supplier.getID() == id)
	    {
	      cout << "\n Supplier Details:" << endl;
	      displayHeader();
	      supplier.displayDetails();
	      found = true;
	      break;
	    }
	  }
	
	  inFile.close();
	
	  if (!found) {
	    cout << "\n Supplier with ID " << id << " not found!" << endl;
	  }
	  system("pause");
	}
	
	// Function to update supplier details
	void updateSupplier() {
	  string id;
	  cout << "\n Enter Supplier ID to update: ";
	  cin >> id;
	
	  ifstream inFile(FILE_NAME);
	  if (!inFile) {
	    cerr << "\n Error: Could not open file for reading!" << endl;
	    return;
	  }
	
	  vector<Supplier> suppliers;
	  string line;
	  bool found = false;
	
	  while (getline(inFile, line)) {
	    Supplier supplier = Supplier::deserialize(line);
	    if (supplier.getID() == id) {
	      cout << "\n Enter new details for the supplier:" << endl;
	      supplier.updateDetails();
	      found = true;
	    }
	    suppliers.push_back(supplier);
	  }
	  
	
	  inFile.close();
	
	  if (!found) {
	    cout << "\n Supplier with ID " << id << " not found!" << endl;
	    return;
	  }
	
	  ofstream outFile(FILE_NAME);
	  if (!outFile) {
	    cerr << "\n Error: Could not open file for writing!" << endl;
	    return;
	  }
	
	  for (const auto &supplier : suppliers) {
	    outFile << supplier.serialize();
	  }
	
	  outFile.close();
	
	  cout << "\n Supplier updated successfully!" << endl;
	  system("pause");
	}
	
	// Helper function to get all existing supplier IDs
	vector<string> getExistingSupplierIDs() {
	  vector<string> ids;
	  ifstream inFile(FILE_NAME);
	  if (!inFile) {
	    return ids;
	  }
	
	  string line;
	  while (getline(inFile, line)) {
	    Supplier supplier = Supplier::deserialize(line);
	    ids.push_back(supplier.getID());
	  }
	  inFile.close();
	
	  return ids;
	}
	
	// Function to display header for supplier details
	void displayHeader() {
	  cout << "\n";
	  cout << left << setw(15) << " Supplier ID"
	       << setw(20) << "Name"
	       << setw(20) << "Address"
	       << setw(15) << "Contact Number" << endl;
	  cout << " " << string(70, '-') << endl;
	}

};

vector<string> getExistingSupplierIDs();


class Menu {
protected:
	int choice;
public:
    virtual void display() = 0;
};


class InventoryMenu : public Menu, public Inventory {
public:
    void display() override {
	    do {
	    	system("cls");
		    cout << "\n\n";
		    cout << " ============== Inventory =================" << endl;
		    cout << " |                                        |" << endl;
		    cout << " |    1. Add Item                         |" << endl;
		    cout << " |    2. View Items                       |" << endl;
		    cout << " |    3. View Item by ID                  |" << endl;
		    cout << " |    4. Update Item Details              |" << endl;
		    cout << " |    5. Return to Main Menu              |" << endl;
		    cout << " |                                        |" << endl;
		    cout << " ==========================================" << endl;
		    cout << "Enter your choice: ";
		    cin>>choice;
		    
		    switch (choice) {
		        case 1:
		        	system("cls");
		            addItemDetails();
		            break;
		        case 2:
		        	system("cls");
		            displayItemDetails();
		            break;
		        case 3:
		        	system("cls");
		            displayItemByID();
		            break;
		        case 4:
		        	system("cls");
		            updateItemDetails();
		            break;
		        case 5:
		            cout << "\n Exiting inventory..." << endl;
		            system("cls");
		            break;
		        default:
		            cout << "\n Invalid choice! Please try again." << endl;
		    }
	    } while (choice != 5);
	}
};


class SupplierMenu : public Menu, public Supplier{
public:
    void display() override {
		do{
			system("cls");
			cout << "\n\n";
			cout << " =========== Supplier Information =========" << endl;
			cout << " |                                        |" << endl;
			cout << " |    1. Add Supplier                     |" << endl;
			cout << " |    2. View Supplier                    |" << endl;
			cout << " |    3. Update Supplier's Information    |" << endl;
			cout << " |    4. Return to Main Menu              |" << endl;
			cout << " |                                        |" << endl;
			cout << " ==========================================" << endl;
			cout << "Enter your choice: ";
			cin>>choice;
		    
		    switch (choice) {
		        case 1:
		        	system("cls");
		            addSupplier();
		            break;
		        case 2:
		        	system("cls");
		            viewSupplier();
		            break;
		        case 3:
		        	system("cls");
		            updateSupplier();
		            break;
		        case 4:
		            cout << "\n Exiting Supplier Information..." << endl;
		            system("cls");
		            break;
		        default:
		            cout << "\n Invalid choice! Please try again." << endl;
		        }
	    } while (choice != 4);
	}
};
class UtilityFunctions {
public:
string getCurrentDate() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    stringstream dateStream;
    dateStream << (now->tm_year + 1900) << "-"
               << (now->tm_mon + 1 < 10 ? "0" : "") << (now->tm_mon + 1) << "-"
               << (now->tm_mday < 10 ? "0" : "") << now->tm_mday;
    return dateStream.str();
}

// Function to search for a grocery item and retrieve its price
bool searchWordInFileAndGetPrice(const string& filename, const string& grocery, double& price) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Could not open the file: " << filename << endl;
        return false;
    }

    string line, name;
    double rate;
    while (getline(file, line))
  {
    stringstream ss(line);
    string id, name, expDate;
    int rate;

    getline(ss, id, '|');
    getline(ss, name, '|');
    ss >> rate;
    ss.ignore(); // Skip delimiter
    getline(ss, expDate, '|');

  		 string nameLower = name, groceryLower = grocery;
         transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
         transform(groceryLower.begin(), groceryLower.end(), groceryLower.begin(), ::tolower);

       if (nameLower == groceryLower) {
            price = rate;
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Function to generate total sales for a specified month
void generateMonthlySalesReport(const string& salesFile, const string& monthYear) {
    ifstream file(salesFile);
    if (!file.is_open()) {
        cout << "Could not open the file: " << salesFile << endl;
        return;
    }

    string line, date;
    double totalCost, monthlyTotal = 0.0;

    while (getline(file, line)) {
        stringstream ss(line);
        ss >> date >> totalCost;

        if (date.substr(0, 7) == monthYear) { // Match "YYYY-MM"
            monthlyTotal += totalCost;
        }
    }

    file.close();

    cout << "\n--- Monthly Sales Report for " << monthYear << " ---\n";
    cout << "Total Sales: $" << monthlyTotal << endl;
    system("pause");
}



};
// Class to manage items and calculate total cost
class ItemManager: public UtilityFunctions { 
private:
    vector<pair<string, int>> items;

public:
    void addItem(const string& item, int quantity) {
        items.emplace_back(item, quantity);
    }

    // Print Invoice and Save Total Sale
    void printInvoice(const string& filename, const string& salesFile) {
        double totalCost = 0.0;
        double price;
        string currentDate = getCurrentDate();

        cout << "\n--- INVOICE ---\n";
        cout << "Item Name\tQuantity\tPrice\tTotal\n";
        cout << "-------------------------------------------\n";

        for (const auto& item : items) {
            if (searchWordInFileAndGetPrice(filename, item.first, price)) {
                double itemTotal = price * item.second;
                totalCost += itemTotal;
                cout << item.first << "\t\t" << item.second << "\t\t$" << price << "\t$" << itemTotal << endl;
            } else {
                cout << "Price not found for " << item.first << endl;
            }
        }

        cout << "-------------------------------------------\n";
        cout << "Total Cost: $" << totalCost << endl;

        // Save total sale to file
        ofstream salesFileOut(salesFile, ios::app);
        if (salesFileOut.is_open()) {
            salesFileOut << currentDate << " " << totalCost << "\n";
            salesFileOut.close();
        } else {
            cout << "Error: Unable to record the sale to file.\n";
        }
		system("pause");
        // Clear items after invoice
        items.clear();
    }
    // Fixed selectItem Function
void selectItem(ItemManager& manager) {
    string itemName;
    int quantity;
    char addMore;
    do {
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer
        cout << "Enter the item name: ";
        getline(cin, itemName);

        cout << "Enter the quantity: ";
        while (!(cin >> quantity) || quantity <= 0) {
            cout << "Invalid quantity. Please enter a positive integer: ";
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        }

        manager.addItem(itemName, quantity);

        cout << "Would you like to select another item? (y/n): ";
        cin >> addMore;
    } while (addMore == 'y' || addMore == 'Y');
}
};


class BillingMenu : public Menu , public ItemManager{
public:
 void display() override {
        cout << "Displaying billing menu..." << endl;
    }
    
// Menu Functions
void displayMenu(ItemManager& manager, const string& inventoryFile, const string& salesFile) {
    int choice;
    do {
    	system("cls");
         cout << "\n\n";
			cout << " =========== Billing ======================" << endl;
			cout << " |                                        |" << endl;
			cout << " |    1. Select item                      |" << endl;
			cout << " |    2. Print Invoice                    |" << endl;
			cout << " |    3. Generate monthly sales record    |" << endl;
			cout << " |    4. Return to Main menu              |" << endl;
			cout << " |                                        |" << endl;
			cout << " ==========================================" << endl;
			cout << "Enter your choice: ";
			cin>>choice;
        

        switch (choice) {
            case 1:
                selectItem(manager);
                break;
            case 2:
                manager.printInvoice(inventoryFile, salesFile);
                break;
            case 3: {
                string monthYear;
                cout << "Enter the month and year (YYYY-MM) to generate the report: ";
                cin >> monthYear;
                generateMonthlySalesReport(salesFile, monthYear);
                break;
            }
            case 4:
                cout << "Exiting Billing!\n";
                system("cls");
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}
	
};

class Security {
    char userinput[10];
    char p_word[10];
    int k;
    int i;
    char ch;

public:
    void setpin() {   
        // Open the password file for writing
        ofstream fout("password.txt");
        if (!fout) {
            cout << "Error opening file for writing." << endl;
            return;
        }
        cout << "Enter new password: ";
        cin.ignore();
        cin.getline(p_word, sizeof(p_word));
        fout << p_word;  // Save the password to the file
        system("pause");
    }

    void convert() {
        k = 0; // Reset k to start fresh each time
        while (true) {
            ch = getch();  // Get the character input
            if (ch == '\r' || ch == '\n')   
                break;

            if (ch == '\b') { 
                if (k > 0) { // Ensure we don't go out of bounds
                    k--;  // Move the cursor back
                    cout << "\b \b";  // Erase the previous character visually
                }
            } 
            else {// If it's a regular character, add it
            	userinput[k] = ch;
                k++;
                cout << '*';  // Display an asterisk
            }
        }

        userinput[k] = '\0';  // Null-terminate the string
        cout << endl;
    }

    void check() {
        ifstream fin("password.txt", ios::in);
        if (!fin) {
            cout << "Error opening file for reading." << endl;
            return;
        }

 

        // Check if the file is empty
        if (fin.peek() == EOF) {
            cout << "Password file is empty, setting default password..." << endl;
            strcpy(p_word, "Grocery");  // Set default password

            // Write the default password to the file
            ofstream fout("password.txt", ios::out);
            if (!fout) {
                cout << "Error opening file for writing." << endl;
                return;
            }
            fout << p_word;  // Save the default password to the file
        }
        else {
        	fin.getline(p_word, sizeof(p_word));
		}

        // Ask user for the password
        cout << "Enter password: ";
        convert(); 

        // Check if the entered password matches the stored one
        if (strcmp(userinput, p_word) == 0) {    
            cout << "Password Accepted... "; 
        }
        else {
            // Allow 2 more attempts
            for (i = 2; i > 0; i--) {
                if (strcmp(userinput, p_word) != 0) {    
                    cout << "Password Invalid... \nYou have " << i << " more attempts. Try Again: ";
                    convert();  // Get password input again
                    
                    // Recheck the password after the new input
                    if (strcmp(userinput, p_word) == 0) {
                        cout << "Password Accepted... "; 
                        break;
                    }
                }
                else {
                    cout << "Password Accepted... "; 
                    break;
                }
            }
            // If the password is still incorrect after 3 attempts, print failure message
            if (strcmp(userinput, p_word) != 0) {
            	cout << "\nPassword attempts exceeded. Please try again later.";
                exit(0);
			}
                
        }
    }
};


int main() {
    int choice;
    string salesFile = "monthly_sales.txt"; // File to record total sales
    string inventoryFile = "inventory.txt"; // Add this declaration
    vector<Item> inventory; // Inventory declaration

    BillingMenu billingMenu;
    InventoryMenu inventoryMenu;
    SupplierMenu supplierMenu;
    
    Inventory inventoryClass;
    Supplier supplier;
    ItemManager manager;
    
    Security security;
    security.check();
    system("pause");
    system("cls");
    
    do {
        cout << "\n\n";
        cout << " =================== Menu =================" << endl;
        cout << " |                                        |" << endl;
        cout << " |    1. Print Bill                       |" << endl;
        cout << " |    2. Add Item                         |" << endl;
        cout << " |    3. View to Be Expired Items         |" << endl;
        cout << " |    4. Supplier Information             |" << endl;
        cout << " |    5. Change Password                  |" << endl;
        cout << " |    6. Exit                             |" << endl;
        cout << " |                                        |" << endl;
        cout << " ==========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system("cls");
                billingMenu.displayMenu(manager, inventoryFile, salesFile);
                break;
            case 2:
                system("cls");
                inventoryMenu.display();
                break;
            case 3:
                system("cls");
                // Ensure you have defined the readInventory and checkExpiration functions properly
                inventory = readInventory(inventoryFile); // Assuming this function is defined elsewhere
                checkExpiration(inventory); // Assuming this function is defined elsewhere
                system("cls");
                break;
            case 4:
                system("cls");
                supplierMenu.display();
                break;
            case 5:
                system("cls");
                security.setpin();
                system("cls");
                break;
            case 6:
                cout << "\n Exiting program..." << endl;
                exit(0);
            default:
                cout << "\n Invalid choice! Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}