/*
 * Project: Real Estate Management System
 * Language: C++
 * Storage Mechanism: In-memory linked lists + flat text files
 * Date: 2026-05-20
 *
 * Description:
 *   A lightweight real estate application with owner and admin workflows.
 *   Data is loaded from flat text files, managed in linked lists at runtime,
 *   and persisted back to text files for storage.
 */
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

/**
 * @brief Represents a system user, either an owner or an admin.
 * @details Includes authentication fields, contact information, user type,
 *          and a linked-list pointer for runtime storage.
 */
class User {
public:
    int User_Id;
    string Name;
    string Password;
    string Contact;
    int Usertype;
    User* Pnext;
};

/**
 * @brief Holds property metadata for sale or rent.
 * @details Tracks ownership, pricing, location, type, current status,
 *          and provides a linked-list pointer for runtime management.
 */
class Property {
public:
    int Property_Id;
    string Type;
    string Location;
    int Price;
    string Status;
    int Owner_Id;
    Property* Pnext;
};

/**
 * @brief Records a completed property sale.
 * @details Includes sale identifiers, buyer reference, final sale price,
 *          and the sale date stored as day/month/year.
 */
class Sales {
public:
    int Sale_Id;
    int Property_Id;
    int Buyer_Id;
    int Price; 
    int Date[3];
    Sales* Pnext;
};

/**
 * @brief Records a property rental transaction.
 * @details Includes rental identifiers, tenant name, rental price,
 *          duration, start date, and a linked-list pointer.
 */
class Rentals {
public:
    int Rental_Id;
    int Property_Id;
    string Tenant_Name;
    int Rent_Price;
    int Duration;
    int Date[3];
    Rentals* Pnext;
};

User* userHead = NULL;
Property* propHead = NULL;
Sales* saleHead = NULL;
Rentals* rentHead = NULL;

/**
 * @brief Loads all users from users.txt into the in-memory linked list.
 * @details Parses comma-delimited user records and appends them to the user list.
 */
void loadUsers() {
    ifstream readfile("users.txt");
    if (!readfile.is_open()) return;
    string line; string temp[5];

    while (getline(readfile, line)) {
        int k = 0;
        for (int i = 0; i < 5; i++) temp[i] = "";
        
        for (int i = 0; i < line.length(); i++) {
            if (line[i] == ',' && k < 4) k++;
            else if (line[i] != '\r') temp[k] += line[i];
        }
        
        if (temp[0] != "" && isdigit(temp[0][0])) {
            User* pnn = new User;
            pnn->User_Id = stoi(temp[0]);
            pnn->Name = temp[1];
            pnn->Password = temp[2];
            pnn->Contact = temp[3];
            pnn->Usertype = stoi(temp[4]);
            pnn->Pnext = NULL;
            
            if (userHead == NULL) userHead = pnn;
            else {
                User* trav = userHead;
                while (trav->Pnext != NULL) trav = trav->Pnext;
                trav->Pnext = pnn;
            }
        }
    }
    readfile.close();
}

/**
 * @brief Loads property records from properties.txt into memory.
 * @details Each property is stored as a linked list node for runtime processing.
 */
void loadProperties() {
    ifstream readfile("properties.txt");
    if (!readfile.is_open()) return;
    string line; string temp[6];

    while (getline(readfile, line)) {
        int k = 0;
        for (int i = 0; i < 6; i++) temp[i] = "";
        
        for (int i = 0; i < line.length(); i++) {
            if (line[i] == ',' && k < 5) k++;
            else if (line[i] != '\r') temp[k] += line[i];
        }
        
        if (temp[0] != "" && isdigit(temp[0][0])) {
            Property* pnn = new Property;
            
            pnn->Property_Id = stoi(temp[0]);
            pnn->Owner_Id = stoi(temp[1]);
            pnn->Price = stoi(temp[2]);
            pnn->Location = temp[3];
            pnn->Type = temp[4];
            pnn->Status = temp[5];
            
            pnn->Pnext = NULL;
            
            if (propHead == NULL) propHead = pnn;
            else {
                Property* trav = propHead;
                while (trav->Pnext != NULL) trav = trav->Pnext;
                trav->Pnext = pnn;
            }
        }
    }
    readfile.close();
}

/**
 * @brief Loads completed sale transactions from sales.txt.
 * @details Supports historical reporting and commission calculations.
 */
void loadSales() {
    ifstream readfile("sales.txt");
    if (!readfile.is_open()) return;
    string line; string temp[7];

    while (getline(readfile, line)) {
        int k = 0;
        for (int i = 0; i < 7; i++) temp[i] = "";
        
        for (int i = 0; i < line.length(); i++) {
            if ((line[i] == ',' || line[i] == '/') && k < 6) k++;
            else if (line[i] != '\r') temp[k] += line[i];
        }
        
        if (temp[0] != "" && isdigit(temp[0][0])) {
            Sales* pnn = new Sales;
            pnn->Sale_Id = stoi(temp[0]);
            pnn->Property_Id = stoi(temp[1]);
            pnn->Buyer_Id = stoi(temp[2]);
            pnn->Price = stoi(temp[3]);
            pnn->Date[0] = stoi(temp[4]);
            pnn->Date[1] = stoi(temp[5]);
            pnn->Date[2] = stoi(temp[6]);
            pnn->Pnext = NULL;
            
            if (saleHead == NULL) saleHead = pnn;
            else {
                Sales* trav = saleHead;
                while (trav->Pnext != NULL) trav = trav->Pnext;
                trav->Pnext = pnn;
            }
        }
    }
    readfile.close();
}

/**
 * @brief Loads rental transaction records from rentals.txt.
 * @details Rental history is preserved for conflict checks and reporting.
 */
void loadRentals() {
    ifstream readfile("rentals.txt");
    if (!readfile.is_open()) return;
    string line; string temp[8];

    while (getline(readfile, line)) {
        int k = 0;
        for (int i = 0; i < 8; i++) temp[i] = "";
        
        for (int i = 0; i < line.length(); i++) {
            if ((line[i] == ',' || line[i] == '/') && k < 7) k++;
            else if (line[i] != '\r') temp[k] += line[i];
        }
        
        if (temp[0] != "" && isdigit(temp[0][0])) {
            Rentals* pnn = new Rentals;
            pnn->Rental_Id = stoi(temp[0]);
            pnn->Property_Id = stoi(temp[1]);
            pnn->Tenant_Name = temp[2];
            pnn->Rent_Price = stoi(temp[3]);
            pnn->Duration = stoi(temp[4]);
            pnn->Date[0] = stoi(temp[5]);
            pnn->Date[1] = stoi(temp[6]);
            pnn->Date[2] = stoi(temp[7]);
            pnn->Pnext = NULL;
            
            if (rentHead == NULL) rentHead = pnn;
            else {
                Rentals* trav = rentHead;
                while (trav->Pnext != NULL) trav = trav->Pnext;
                trav->Pnext = pnn;
            }
        }
    }
    readfile.close();
}

/**
 * @brief Persists all in-memory data back to the flat text files.
 * @details Writes users, properties, sales, and rentals into their source files.
 */
void saveAll() {
    ofstream uFile("users.txt");
    uFile << "User_Id,Name,Password,Contact,Usertype\n";
    User* uTrav = userHead;
    while (uTrav != NULL) {
        uFile << uTrav->User_Id << "," << uTrav->Name << "," << uTrav->Password << "," << uTrav->Contact << "," << uTrav->Usertype << "\n";
        uTrav = uTrav->Pnext;
    }
    uFile.close();

    ofstream pFile("properties.txt");
    pFile << "Property_Id,Owner_Id,Price,Location,Type,Status\n";
    Property* pTrav = propHead;
    while (pTrav != NULL) {
        pFile << pTrav->Property_Id << "," << pTrav->Owner_Id << "," << pTrav->Price << "," << pTrav->Location << "," << pTrav->Type << "," << pTrav->Status << "\n";
        pTrav = pTrav->Pnext;
    }
    pFile.close();

    ofstream sFile("sales.txt");
    sFile << "Sale_Id,Property_Id,Buyer_Id,Sale_Price,Day/Month/Year\n";
    Sales* sTrav = saleHead;
    while (sTrav != NULL) {
        sFile << sTrav->Sale_Id << "," << sTrav->Property_Id << "," << sTrav->Buyer_Id << "," << sTrav->Price << "," << sTrav->Date[0] << "/" << sTrav->Date[1] << "/" << sTrav->Date[2] << "\n";
        sTrav = sTrav->Pnext;
    }
    sFile.close();

    ofstream rFile("rentals.txt");
    rFile << "Rental_Id,Property_Id,Tenant_Name,Rent_Price,Duration,Day/Month/Year\n";
    Rentals* rTrav = rentHead;
    while (rTrav != NULL) {
        rFile << rTrav->Rental_Id << "," << rTrav->Property_Id << "," << rTrav->Tenant_Name << "," << rTrav->Rent_Price << "," << rTrav->Duration << "," << rTrav->Date[0] << "/" << rTrav->Date[1] << "/" << rTrav->Date[2] << "\n";
        rTrav = rTrav->Pnext;
    }
    rFile.close();
}

/**
 * @brief Displays available properties with optional filters.
 * @details Supports location, type, and price range filtering for owners.
 */
void browseProperties() {
    int locFilter, typeFilter, priceFilter;
    string loc, type;
    int minP = 0, maxP = 0;

    cout << "\nFilter by Location? (1 for Yes, 0 for No): "; cin >> locFilter;
    if (locFilter == 1) { cout << "Enter Location: "; getline(cin >> ws, loc); }

    cout << "Filter by Type? (1 for Yes, 0 for No): "; cin >> typeFilter;
    if (typeFilter == 1) { cout << "Enter Type (Apartment/Villa/Shop): "; getline(cin >> ws, type); }

    cout << "Filter by Price Range? (1 for Yes, 0 for No): "; cin >> priceFilter;
    if (priceFilter == 1) { cout << "Min Price: "; cin >> minP; cout << "Max Price: "; cin >> maxP; }

    cout << "\n--- AVAILABLE PROPERTIES ---\n";
    Property* trav = propHead;
    int count = 0;
    while (trav != NULL) {
        if (trav->Status == "Available") {
            int match = 1;
            if (locFilter == 1 && trav->Location != loc) match = 0;
            if (typeFilter == 1 && trav->Type != type) match = 0;
            if (priceFilter == 1 && (trav->Price < minP || trav->Price > maxP)) match = 0;

            if (match == 1) {
                cout << "ID: " << trav->Property_Id << " | Type: " << trav->Type << " | Loc: " << trav->Location << " | Price: " << trav->Price << "\n";
                count++;
            }
        }
        trav = trav->Pnext;
    }
    if (count == 0) cout << "No available properties matched.\n";
}

/**
 * @brief Searches the current owner's properties by property type.
 * @param currentOwnerId The ID of the logged-in owner.
 */
void searchProperty(int currentOwnerId) {
    string searchType;
    cout << "Enter Type to Search (Apartment/Villa/Shop): ";
    getline(cin >> ws, searchType);

    cout << "\n--- YOUR PROPERTIES (" << searchType << ") ---\n";
    Property* trav = propHead;
    int count = 0;
    while (trav != NULL) {
        if (trav->Owner_Id == currentOwnerId && trav->Type == searchType) {
            cout << "ID: " << trav->Property_Id << " | Loc: " << trav->Location << " | Status: " << trav->Status << "\n";
            count++;
        }
        trav = trav->Pnext;
    }
    if (count == 0) cout << "You don't own any properties of this type.\n";
}

/**
 * @brief Executes a property purchase transaction.
 * @details Only available properties may be purchased. The property status is
 *          updated to Sold, owner assignment is changed, and the sale is recorded.
 * @param currentUserId The buyer's user ID.
 */
void buyProperty(int currentUserId) {
    int pId;
    cout << "Enter Property ID to Buy: "; cin >> pId;

    Property* trav = propHead;
    while (trav != NULL) {
        if (trav->Property_Id == pId) {
            if (trav->Status == "Available") {
                Sales* ns = new Sales;
                
                if (saleHead == NULL) {
                    ns->Sale_Id = 1;
                } else {
                    ns->Sale_Id = saleHead->Sale_Id + 1;
                }
                
                ns->Property_Id = pId;
                ns->Buyer_Id = currentUserId;
                ns->Price = trav->Price;
                cout << "Enter Date (DD MM YYYY): ";
                cin >> ns->Date[0] >> ns->Date[1] >> ns->Date[2];
                ns->Pnext = saleHead;
                saleHead = ns;

                trav->Status = "Sold";
                trav->Owner_Id = currentUserId;
                saveAll();
                cout << "Property Bought Successfully!\n";
            } else {
                cout << "Property is not Available.\n";
            }
            return;
        }
        trav = trav->Pnext;
    }
    cout << "Property not found.\n";
}

/**
 * @brief Executes a property rental transaction.
 * @details Validates rental availability and rental timeline conflicts. If the
 *          property is already rented, the new rental start date must occur after
 *          the current rental end date.
 * @param tenantName The tenant name associated with the rental.
 */
void rentProperty(string tenantName) {
    int pId;
    cout << "Enter Property ID to Rent: "; cin >> pId;

    Property* trav = propHead;
    while (trav != NULL) {
        if (trav->Property_Id == pId) {
            int canRent = 0;

            if (trav->Status == "Available") {
                canRent = 1;
            } else if (trav->Status == "Rented") {
                Rentals* rTrav = rentHead;
                Rentals* activeRent = NULL;
                while (rTrav != NULL) {
                    if (rTrav->Property_Id == pId) activeRent = rTrav;
                    rTrav = rTrav->Pnext;
                }

                int nd, nm, ny;
                cout << "Enter new Rental Start Date (DD MM YYYY): ";
                cin >> nd >> nm >> ny;

                if (activeRent != NULL) {
                    int oldEndDays = (activeRent->Date[2] * 365) + (activeRent->Date[1] * 30) + activeRent->Date[0] + activeRent->Duration;
                    int newStartDays = (ny * 365) + (nm * 30) + nd;

                    if (newStartDays > oldEndDays) {
                        canRent = 1;
                    } else {
                        cout << "Cannot rent. Current rental end date has not passed.\n";
                    }
                }
            }

            if (canRent == 1) {
                Rentals* nr = new Rentals;
                
                if (rentHead == NULL) {
                    nr->Rental_Id = 1;
                } else {
                    nr->Rental_Id = rentHead->Rental_Id + 1;
                }
                
                nr->Property_Id = pId;
                nr->Tenant_Name = tenantName;
                nr->Rent_Price = trav->Price;
                
                cout << "Enter Duration (Number of Days): "; cin >> nr->Duration;
                if (trav->Status == "Available") {
                    cout << "Enter Start Date (DD MM YYYY): ";
                    cin >> nr->Date[0] >> nr->Date[1] >> nr->Date[2];
                } else {
                    cout << "Re-enter Start Date to confirm (DD MM YYYY): ";
                    cin >> nr->Date[0] >> nr->Date[1] >> nr->Date[2];
                }
                
                nr->Pnext = rentHead;
                rentHead = nr;

                trav->Status = "Rented";
                saveAll();
                cout << "Property Rented Successfully!\n";
            }
            return;
        }
        trav = trav->Pnext;
    }
    cout << "Property not found.\n";
}

/**
 * @brief Displays the logged-in owner's purchase and rental history.
 * @param currentUserId The ID of the logged-in user.
 * @param currentName The display name of the logged-in user.
 */
void viewTransactions(int currentUserId, string currentName) {
    cout << "\n--- YOUR PURCHASES ---\n";
    Sales* sTrav = saleHead;
    while (sTrav != NULL) {
        if (sTrav->Buyer_Id == currentUserId) {
            cout << "Sale ID: " << sTrav->Sale_Id << " | Prop ID: " << sTrav->Property_Id << " | Price: " << sTrav->Price << "\n";
        }
        sTrav = sTrav->Pnext;
    }

    cout << "\n--- YOUR RENTALS ---\n";
    Rentals* rTrav = rentHead;
    while (rTrav != NULL) {
        if (rTrav->Tenant_Name == currentName) {
            cout << "Rental ID: " << rTrav->Rental_Id << " | Prop ID: " << rTrav->Property_Id << " | Rent: " << rTrav->Rent_Price << " | Duration: " << rTrav->Duration << "\n";
        }
        rTrav = rTrav->Pnext;
    }
}

/**
 * @brief Adds a new system user and assigns an auto-incremented ID.
 * @details New users are inserted at the front of the user list and saved.
 */
void addUser() {
    User* nu = new User;
    int maxId = 0;
    User* trav = userHead;
    while (trav != NULL) {
        if (trav->User_Id > maxId) maxId = trav->User_Id;
        trav = trav->Pnext;
    }
    nu->User_Id = maxId + 1;
    
    cout << "Enter User's Name: "; getline(cin >> ws, nu->Name);
    cout << "Enter User's password: "; getline(cin >> ws, nu->Password);
    cout << "Enter User's Contact: "; getline(cin >> ws, nu->Contact);
    cout << "Enter UserType (1-Owner/2-Admin): "; cin >> nu->Usertype;
    
    nu->Pnext = userHead;
    userHead = nu;
    saveAll();
    cout << "User added successfully with ID: " << nu->User_Id << "\n";
}

/**
 * @brief Provides CRUD management for property records.
 * @details Supports adding, updating, deleting, and viewing properties.
 *          Deleting a property also removes related sales and rental records.
 */
void manageProperties() {
    int sub;
    cout << "\n1. Add Property\n2. Update Property\n3. Delete Property & Related\n4. View Properties\nChoice: ";
    cin >> sub;

    if (sub == 1) {
        Property* np = new Property;
        int maxId = 0;
        Property* pTrav = propHead;
        while (pTrav != NULL) { if (pTrav->Property_Id > maxId) maxId = pTrav->Property_Id; pTrav = pTrav->Pnext; }
        np->Property_Id = maxId + 1;
        
        cout << "Type (Apartment/Villa/Shop): "; getline(cin >> ws, np->Type);
        cout << "Location: "; getline(cin >> ws, np->Location);
        cout << "Price: "; cin >> np->Price;
        np->Status = "Available";
        np->Owner_Id = 0;
        np->Pnext = propHead;
        propHead = np;
        saveAll();
        cout << "Added Property ID: " << np->Property_Id << "\n";
    }
    else if (sub == 2) {
        int id; cout << "Enter Property_Id to Update: "; cin >> id;
        Property* trav = propHead;
        while (trav != NULL) {
            if (trav->Property_Id == id) {
                cout << "New Price: "; cin >> trav->Price;
                cout << "New Status (Available/Sold/Rented): "; getline(cin >> ws, trav->Status);
                saveAll(); cout << "Updated.\n"; return;
            }
            trav = trav->Pnext;
        }
        cout << "Not found.\n";
    }
    else if (sub == 3) {
        int id; cout << "Enter Property_Id to Delete: "; cin >> id;
        Property* curr = propHead; Property* prev = NULL;
        int found = 0;
        while (curr != NULL) {
            if (curr->Property_Id == id) {
                if (prev == NULL) propHead = curr->Pnext;
                else prev->Pnext = curr->Pnext;
                delete curr; found = 1; break;
            }
            prev = curr; curr = curr->Pnext;
        }
        if (found == 1) {
            Sales* sCurr = saleHead; Sales* sPrev = NULL;
            while (sCurr != NULL) {
                if (sCurr->Property_Id == id) {
                    Sales* temp = sCurr;
                    if (sPrev == NULL) saleHead = sCurr->Pnext;
                    else sPrev->Pnext = sCurr->Pnext;
                    sCurr = sCurr->Pnext;
                    delete temp;
                } else { sPrev = sCurr; sCurr = sCurr->Pnext; }
            }
            
            Rentals* rCurr = rentHead; Rentals* rPrev = NULL;
            while (rCurr != NULL) {
                if (rCurr->Property_Id == id) {
                    Rentals* temp = rCurr;
                    if (rPrev == NULL) rentHead = rCurr->Pnext;
                    else rPrev->Pnext = rCurr->Pnext;
                    rCurr = rCurr->Pnext;
                    delete temp;
                } else { rPrev = rCurr; rCurr = rCurr->Pnext; }
            }
            saveAll();
            cout << "Property and related records deleted.\n";
        } else { cout << "Not found.\n"; }
    }
    else if (sub == 4) {
        Property* trav = propHead;
        while (trav != NULL) {
            cout << "ID: " << trav->Property_Id << " | Type: " << trav->Type << " | Loc: " << trav->Location << " | Status: " << trav->Status << "\n";
            trav = trav->Pnext;
        }
    }
}

/**
 * @brief Manages owner records, including update and delete operations.
 * @details Deleting an owner cascades to delete that owner's properties.
 */
void manageOwners() {
    int sub;
    cout << "\n1. Update Owner\n2. Delete Owner & Related\n3. View Owners\nChoice: ";
    cin >> sub;

    if (sub == 1) {
        int id; cout << "Enter Owner Id to update: "; cin >> id;
        User* trav = userHead;
        while (trav != NULL) {
            if (trav->User_Id == id && trav->Usertype == 1) {
                cout << "New Name: "; getline(cin >> ws, trav->Name);
                cout << "New Contact: "; getline(cin >> ws, trav->Contact);
                saveAll(); cout << "Updated.\n"; return;
            }
            trav = trav->Pnext;
        }
        cout << "Owner not found.\n";
    }
    else if (sub == 2) {
        int id; cout << "Enter Owner Id to delete: "; cin >> id;
        User* curr = userHead; User* prev = NULL; int found = 0;
        while (curr != NULL) {
            if (curr->User_Id == id && curr->Usertype == 1) {
                if (prev == NULL) userHead = curr->Pnext;
                else prev->Pnext = curr->Pnext;
                delete curr; found = 1; break;
            }
            prev = curr; curr = curr->Pnext;
        }
        if (found == 1) {
            Property* pCurr = propHead; Property* pPrev = NULL;
            while (pCurr != NULL) {
                if (pCurr->Owner_Id == id) {
                    Property* temp = pCurr;
                    if (pPrev == NULL) propHead = pCurr->Pnext;
                    else pPrev->Pnext = pCurr->Pnext;
                    pCurr = pCurr->Pnext;
                    delete temp;
                } else { pPrev = pCurr; pCurr = pCurr->Pnext; }
            }
            saveAll(); cout << "Owner and related properties deleted.\n";
        } else { cout << "Owner not found.\n"; }
    }
    else if (sub == 3) {
        User* trav = userHead;
        while (trav != NULL) {
            if (trav->Usertype == 1) {
                cout << "Owner ID: " << trav->User_Id << " | Name: " << trav->Name << " | Contact: " << trav->Contact << "\n";
            }
            trav = trav->Pnext;
        }
    }
}

/**
 * @brief Displays sales and rental history for a specific property.
 * @details Includes property metadata and transactions tied to the property ID.
 */
void propertyReports() {
    int id;
    cout << "Enter Property Id: "; cin >> id;

    Property* pTrav = propHead;
    int found = 0;
    while (pTrav != NULL) {
        if (pTrav->Property_Id == id) {
            cout << "\n--- PROPERTY DETAILS ---\n";
            cout << "Type: " << pTrav->Type << "\nLocation: " << pTrav->Location << "\nPrice: " << pTrav->Price << "\nStatus: " << pTrav->Status << "\n";
            found = 1; break;
        }
        pTrav = pTrav->Pnext;
    }
    
    if (found == 1) {
        cout << "\n--- SALES HISTORY ---\n";
        Sales* sTrav = saleHead;
        while (sTrav != NULL) {
            if (sTrav->Property_Id == id) cout << "Buyer ID: " << sTrav->Buyer_Id << " | Date: " << sTrav->Date[0] << "/" << sTrav->Date[1] << "/" << sTrav->Date[2] << "\n";
            sTrav = sTrav->Pnext;
        }

        cout << "\n--- RENTAL HISTORY ---\n";
        Rentals* rTrav = rentHead;
        while (rTrav != NULL) {
            if (rTrav->Property_Id == id) cout << "Tenant: " << rTrav->Tenant_Name << " | Duration: " << rTrav->Duration << " Days\n";
            rTrav = rTrav->Pnext;
        }
    } else {
        cout << "Property not found.\n";
    }
}

/**
 * @brief Calculates commission revenue from transactions within a date range.
 * @details Applies 30% commission for sales and 10% commission for rentals.
 */
void statistics() {
    int sd, sm, sy, ed, em, ey;
    cout << "Enter Start Date (DD MM YYYY): "; cin >> sd >> sm >> sy;
    cout << "Enter End Date (DD MM YYYY): "; cin >> ed >> em >> ey;

    int startDays = (sy * 365) + (sm * 30) + sd;
    int endDays = (ey * 365) + (em * 30) + ed;

    int totalSales = 0, totalRentals = 0;
    double revenue = 0.0;

    Sales* sTrav = saleHead;
    while (sTrav != NULL) {
        int sDays = (sTrav->Date[2] * 365) + (sTrav->Date[1] * 30) + sTrav->Date[0];
        if (sDays >= startDays && sDays <= endDays) {
            totalSales++;
            revenue += (sTrav->Price * 0.30);
        }
        sTrav = sTrav->Pnext;
    }

    Rentals* rTrav = rentHead;
    while (rTrav != NULL) {
        int rDays = (rTrav->Date[2] * 365) + (rTrav->Date[1] * 30) + rTrav->Date[0];
        if (rDays >= startDays && rDays <= endDays) {
            totalRentals++;
            revenue += (rTrav->Rent_Price * 0.10);
        }
        rTrav = rTrav->Pnext;
    }

    cout << "\n--- STATISTICS ---\n";
    cout << "Total Sales: " << totalSales << "\n";
    cout << "Total Rentals: " << totalRentals << "\n";
    cout << "Calculated Revenue: $" << revenue << "\n";
}

/**
 * @brief Application entry point for the Real Estate Management System.
 * @details Loads persistent data, displays login menus, and routes owner/admin workflows.
 */
int main() {
    loadUsers();
    loadProperties();
    loadSales();
    loadRentals();

    while (true) {
        cout << "\n======================================\n";
        cout << "    REAL ESTATE MANAGEMENT SYSTEM\n";
        cout << "======================================\n";
        cout << "1. Login\n2. Exit\nChoice: ";
        
        int choice; 
        cin >> choice;

        if (choice == 1) {
            int inId; string inPass;
            cout << "\nEnter User ID: "; 
            cin >> inId;
            
            cout << "Enter Password: "; 
            getline(cin >> ws, inPass);

            User* trav = userHead;
            int loggedIn = 0;
            
            while (trav != NULL) {
                if (trav->User_Id == inId && trav->Password == inPass) {
                    loggedIn = 1;
                    
                    if (trav->Usertype == 1) { 
                        while (true) {
                            int action;
                            cout << "\n--- Owner Operations ---\n";
                            cout << "3. Browse Properties\n4. Search Property\n5. Buy Property\n6. Rent Property\n7. View Transactions\n2. Logout\nChoice: ";
                            cin >> action;

                            if (action == 3) browseProperties();
                            else if (action == 4) searchProperty(trav->User_Id);
                            else if (action == 5) buyProperty(trav->User_Id);
                            else if (action == 6) rentProperty(trav->Name);
                            else if (action == 7) viewTransactions(trav->User_Id, trav->Name);
                            else if (action == 2) break;
                            else cout << "Invalid choice.\n";
                        }
                    } 
                    else if (trav->Usertype == 2) { 
                        while (true) {
                            int action;
                            cout << "\n--- Admin Operations ---\n";
                            cout << "3. Add User\n4. Manage Properties\n5. Manage Owners\n6. Property Reports\n7. Statistics\n2. Logout\nChoice: ";
                            cin >> action;

                            if (action == 3) addUser();
                            else if (action == 4) manageProperties();
                            else if (action == 5) manageOwners();
                            else if (action == 6) propertyReports();
                            else if (action == 7) statistics();
                            else if (action == 2) break;
                            else cout << "Invalid choice.\n";
                        }
                    }
                    break;
                }
                trav = trav->Pnext;
            }
            if (loggedIn == 0) cout << "Login Failed. Invalid ID or Password.\n";
        } 
        else if (choice == 2) {
            saveAll();
            cout << "Data saved successfully. System exiting...\n";
            break;
        }
        else {
            cout << "Invalid menu choice.\n";
        }
    }
    return 0;
}