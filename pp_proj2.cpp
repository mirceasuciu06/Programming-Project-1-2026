#include <iostream>
#include <fstream>
#include <vector>
#include <list>
#include <string>
#include <iomanip>
#include <cstring>
#include <cstdlib>

using namespace std;

// Color definitions
#define COLOR_RESET   "\033[0m"
#define COLOR_TITLE   "\033[1;33m"
#define COLOR_PRICE   "\033[1;32m"
#define COLOR_LOC     "\033[1;36m"
#define COLOR_FAV     "\033[1;35m"
#define COLOR_ERR     "\033[1;31m"

const int NUM_ADS = 10;
const string ADS_FILE = "ads.txt";
const string DATA_FILE = "favorites.dat";

// ==================== Property Classes ====================

class Property {
protected:
    string title;
    string description;
    int price;
    string location;
    int size, rooms, bathrooms, floors, parking, year;
    bool isFavorite;
    bool isBought;

public:
    Property();
    Property(string t, string d, int p, string l, int s, int r, int b, int f, int pk, int y);
    virtual ~Property() {}

    // Getters
    string getTitle() const { return title; }
    string getDescription() const { return description; }
    int getPrice() const { return price; }
    string getLocation() const { return location; }
    int getSize() const { return size; }
    int getRooms() const { return rooms; }
    int getBathrooms() const { return bathrooms; }
    int getFloors() const { return floors; }
    int getParking() const { return parking; }
    int getYear() const { return year; }
    bool getIsFavorite() const { return isFavorite; }
    bool getIsBought() const { return isBought; }

    // Setters
    void setTitle(string t) { title = t; }
    void setDescription(string d) { description = d; }
    void setPrice(int p) { price = p; }
    void setLocation(string l) { location = l; }
    void setSize(int s) { size = s; }
    void setRooms(int r) { rooms = r; }
    void setBathrooms(int b) { bathrooms = b; }
    void setFloors(int f) { floors = f; }
    void setParking(int pk) { parking = pk; }
    void setYear(int y) { year = y; }
    void setIsFavorite(bool f) { isFavorite = f; }
    void setIsBought(bool b) { isBought = b; }

    virtual void display() const = 0;
    virtual string getType() const = 0;

    friend ostream& operator<<(ostream& os, const Property& p);
};

Property::Property() : price(0), size(0), rooms(0), bathrooms(0), floors(0), 
                       parking(0), year(0), isFavorite(false), isBought(false) {}

Property::Property(string t, string d, int p, string l, int s, int r, int b, int f, int pk, int y)
    : title(t), description(d), price(p), location(l), size(s), rooms(r), 
      bathrooms(b), floors(f), parking(pk), year(y), isFavorite(false), isBought(false) {}

// ==================== House Class ====================

class House : public Property {
public:
    House() : Property() {}
    House(string t, string d, int p, string l, int s, int r, int b, int f, int pk, int y)
        : Property(t, d, p, l, s, r, b, f, pk, y) {}

    void display() const override;
    string getType() const override { return "House"; }
};

void House::display() const {
    cout << COLOR_TITLE << "Title:       " << title << COLOR_RESET << "\n";
    cout << "Description: " << description << "\n";
    cout << COLOR_PRICE << "Price:       " << price << " EUR" << COLOR_RESET << "\n";
    cout << COLOR_LOC << "Location:    " << location << COLOR_RESET << "\n";
    cout << "Size:        " << size << " m^2\n";
    cout << "Rooms:       " << rooms << "\n";
    cout << "Bathrooms:   " << bathrooms << "\n";
    cout << "Floors:      " << floors << "\n";
    cout << "Parking:     " << parking << "\n";
    cout << "Year built:  " << year << "\n";
}

// ==================== Apartment Class ====================

class Apartment : public Property {
public:
    Apartment() : Property() {}
    Apartment(string t, string d, int p, string l, int s, int r, int b, int f, int pk, int y)
        : Property(t, d, p, l, s, r, b, f, pk, y) {}

    void display() const override;
    string getType() const override { return "Apartment"; }
};

void Apartment::display() const {
    cout << COLOR_TITLE << "Title:       " << title << COLOR_RESET << "\n";
    cout << "Description: " << description << "\n";
    cout << COLOR_PRICE << "Price:       " << price << " EUR" << COLOR_RESET << "\n";
    cout << COLOR_LOC << "Location:    " << location << COLOR_RESET << "\n";
    cout << "Size:        " << size << " m^2\n";
    cout << "Rooms:       " << rooms << "\n";
    cout << "Bathrooms:   " << bathrooms << "\n";
    cout << "Floors:      " << floors << "\n";
    cout << "Parking:     " << parking << "\n";
    cout << "Year built:  " << year << "\n";
}

// ==================== Operator Overloading ====================

ostream& operator<<(ostream& os, const Property& p) {
    p.display();
    return os;
}

// ==================== FavoriteList Class ====================

class FavoriteList {
private:
    vector<Property*> favoriteProperties;

public:
    FavoriteList() {}
    ~FavoriteList() {}

    void add(Property* p) {
        if (p && !p->getIsFavorite()) {
            p->setIsFavorite(true);
            favoriteProperties.push_back(p);
        }
    }

    void remove(int index) {
        if (index >= 0 && index < favoriteProperties.size()) {
            favoriteProperties[index]->setIsFavorite(false);
            favoriteProperties.erase(favoriteProperties.begin() + index);
        }
    }

    void display() const {
        cout << COLOR_FAV << "Favorite Properties:\n" << COLOR_RESET;
        if (favoriteProperties.empty()) {
            cout << "No favorites yet.\n";
            return;
        }
        for (size_t i = 0; i < favoriteProperties.size(); i++) {
            cout << i << ". " << COLOR_TITLE << favoriteProperties[i]->getTitle() 
                 << COLOR_RESET << "\n";
        }
    }

    int getSize() const { return favoriteProperties.size(); }
    Property* getAt(int index) { 
        if (index >= 0 && index < favoriteProperties.size()) {
            return favoriteProperties[index];
        }
        return nullptr;
    }

    vector<Property*>& getAll() { return favoriteProperties; }
};

// ==================== PropertyCatalog Class ====================

class PropertyCatalog {
private:
    list<Property*> allProperties;
    FavoriteList favorites;

public:
    PropertyCatalog() {}
    ~PropertyCatalog() {
        for (auto p : allProperties) {
            delete p;
        }
    }

    // Friend function for command-line handler
    friend void handleCommandLineMode(int argc, char* argv[], PropertyCatalog& catalog);

    void addProperty(Property* p) {
        if (p) {
            allProperties.push_back(p);
        }
    }

    void loadAds() {
        ifstream file(ADS_FILE);
        if (!file.is_open()) {
            initDefaultAds();
            saveAds();
            return;
        }

        string line;
        int count = 0;
        while (getline(file, line) && count < NUM_ADS) {
            if (line.empty()) continue;

            // Parse pipe-delimited format
            size_t pos = 0;
            string tokens[10];
            int tokenCount = 0;

            while (pos < line.length() && tokenCount < 10) {
                size_t nextPos = line.find('|', pos);
                if (nextPos == string::npos) {
                    tokens[tokenCount++] = line.substr(pos);
                    break;
                } else {
                    tokens[tokenCount++] = line.substr(pos, nextPos - pos);
                    pos = nextPos + 1;
                }
            }

            if (tokenCount == 10) {
                try {
                    string title = tokens[0];
                    string desc = tokens[1];
                    int price = stoi(tokens[2]);
                    string loc = tokens[3];
                    int size = stoi(tokens[4]);
                    int rooms = stoi(tokens[5]);
                    int baths = stoi(tokens[6]);
                    int floors = stoi(tokens[7]);
                    int parking = stoi(tokens[8]);
                    int year = stoi(tokens[9]);

                    Property* p = new House(title, desc, price, loc, size, rooms, baths, floors, parking, year);
                    p->setIsFavorite(false);
                    p->setIsBought(false);
                    addProperty(p);
                    count++;
                } catch (...) {
                    continue;
                }
            }
        }
        file.close();

        if (count != NUM_ADS) {
            for (auto p : allProperties) delete p;
            allProperties.clear();
            initDefaultAds();
            saveAds();
        }
    }

    void saveAds() {
        ofstream file(ADS_FILE);
        if (!file.is_open()) {
            cerr << "Failed to open ads file for writing\n";
            return;
        }

        for (auto p : allProperties) {
            file << p->getTitle() << "|"
                 << p->getDescription() << "|"
                 << p->getPrice() << "|"
                 << p->getLocation() << "|"
                 << p->getSize() << "|"
                 << p->getRooms() << "|"
                 << p->getBathrooms() << "|"
                 << p->getFloors() << "|"
                 << p->getParking() << "|"
                 << p->getYear() << "\n";
        }
        file.close();
    }

    void loadData() {
        loadAds();

        ifstream file(DATA_FILE, ios::binary);
        if (!file.is_open()) {
            resetAllFlags();
            saveData();
            return;
        }

        int flags[NUM_ADS][2];
        file.read(reinterpret_cast<char*>(flags), sizeof(flags));
        file.close();

        int idx = 0;
        for (auto p : allProperties) {
            if (idx < NUM_ADS) {
                p->setIsFavorite(flags[idx][0] != 0);
                p->setIsBought(flags[idx][1] != 0);
                if (p->getIsFavorite() && !p->getIsBought()) {
                    favorites.add(p);
                }
                idx++;
            }
        }
    }

    void saveData() {
        int flags[NUM_ADS][2];
        int idx = 0;
        for (auto p : allProperties) {
            if (idx < NUM_ADS) {
                flags[idx][0] = p->getIsFavorite() ? 1 : 0;
                flags[idx][1] = p->getIsBought() ? 1 : 0;
                idx++;
            }
        }

        ofstream file(DATA_FILE, ios::binary);
        if (!file.is_open()) {
            cerr << "Failed to open data file for writing\n";
            return;
        }
        file.write(reinterpret_cast<char*>(flags), sizeof(flags));
        file.close();
    }

    void initDefaultAds() {
        Property* defaults[] = {
            new House("Modern Family House", "Spacious modern home with large garden and open living area.", 
                     320000, "Cluj-Napoca, Romania", 180, 5, 3, 2, 2, 2016),
            new Apartment("City Center Apartment", "Bright apartment close to shops, restaurants and public transport.",
                         145000, "Timisoara, Romania", 75, 3, 2, 1, 1, 2010),
            new House("Luxury Villa", "Premium villa with swimming pool and large terrace.",
                     780000, "Bucharest, Romania", 420, 8, 5, 3, 4, 2018),
            new House("Cozy Suburban Home", "Quiet residential area with backyard and garage.",
                     210000, "Arad, Romania", 140, 4, 2, 2, 2, 2005),
            new Apartment("Downtown Studio Loft", "Compact loft perfect for young professionals.",
                         98000, "Brasov, Romania", 45, 1, 1, 1, 0, 2014),
            new House("Mountain View Chalet", "Beautiful chalet with wooden interior and mountain views.",
                     350000, "Sinaia, Romania", 200, 6, 3, 2, 2, 2012),
            new House("Lakeside Cottage", "Relaxing cottage near the lake with private dock.",
                     265000, "Oradea, Romania", 160, 5, 2, 2, 2, 2008),
            new House("Modern Duplex", "Stylish duplex with separate entrances and garden.",
                     295000, "Iasi, Romania", 190, 6, 3, 2, 2, 2017),
            new House("Historic Townhouse", "Renovated historic property with classic architecture.",
                     410000, "Sibiu, Romania", 220, 7, 3, 3, 1, 1935),
            new House("Eco Smart Home", "Energy-efficient home with solar panels and smart systems.",
                     360000, "Timisoara, Romania", 170, 5, 3, 2, 2, 2021)
        };

        for (int i = 0; i < NUM_ADS; i++) {
            defaults[i]->setIsFavorite(false);
            defaults[i]->setIsBought(false);
            addProperty(defaults[i]);
        }
    }

    void resetAllFlags() {
        for (auto p : allProperties) {
            p->setIsFavorite(false);
            p->setIsBought(false);
        }
    }

    void viewAvailableProperties() {
        cout << "Available Properties:\n";
        int count = 0;
        for (auto p : allProperties) {
            if (!p->getIsBought()) {
                cout << count << ". " << COLOR_TITLE << p->getTitle() << COLOR_RESET << "\n";
                count++;
            }
        }
        if (count == 0) {
            cout << "No properties available.\n";
        }
    }

    void displayFavorites() {
        favorites.display();
    }

    void addToFavorites(int index) {
        int count = 0;
        for (auto p : allProperties) {
            if (!p->getIsBought()) {
                if (count == index) {
                    if (!p->getIsFavorite()) {
                        favorites.add(p);
                        saveData();
                        cout << COLOR_FAV << "Property added to favorites!\n" << COLOR_RESET;
                    } else {
                        cout << COLOR_ERR << "Property is already in favorites!\n" << COLOR_RESET;
                    }
                    return;
                }
                count++;
            }
        }
        cout << COLOR_ERR << "Invalid property index.\n" << COLOR_RESET;
    }

    void removeFromFavorites(int index) {
        if (index >= 0 && index < favorites.getSize()) {
            favorites.remove(index);
            saveData();
            cout << COLOR_FAV << "Property removed from favorites!\n" << COLOR_RESET;
        }
    }

    void buyProperty(int index) {
        int count = 0;
        for (auto p : allProperties) {
            if (!p->getIsBought()) {
                if (count == index) {
                    p->setIsBought(true);
                    p->setIsFavorite(false);
                    favorites.remove(index);
                    saveData();
                    cout << COLOR_PRICE << "Congratulations! You have purchased \"" 
                         << p->getTitle() << "\" for " << p->getPrice() << " EUR.\n" << COLOR_RESET;
                    return;
                }
                count++;
            }
        }
        cout << COLOR_ERR << "Invalid property index.\n" << COLOR_RESET;
    }

    Property* getPropertyAt(int index) {
        int count = 0;
        for (auto p : allProperties) {
            if (!p->getIsBought()) {
                if (count == index) {
                    return p;
                }
                count++;
            }
        }
        return nullptr;
    }

    int getAvailableCount() {
        int count = 0;
        for (auto p : allProperties) {
            if (!p->getIsBought()) count++;
        }
        return count;
    }

    FavoriteList& getFavorites() { return favorites; }
};

// ==================== Utility Functions ====================

int readInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore();
            return val;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << COLOR_ERR << "Invalid input – please enter a whole number.\n" << COLOR_RESET;
    }
}

int readIntRange(const string& prompt, int lo, int hi) {
    int val;
    while (true) {
        val = readInt(prompt);
        if (val >= lo && val <= hi) {
            return val;
        }
        cout << COLOR_ERR << "Out of range – enter a number between " << lo << " and " << hi << ".\n" << COLOR_RESET;
    }
}

void waitEnter() {
    cout << "Press ENTER to go back: ";
    cin.ignore();
}

void displayHeader() {
    cout << "--------------\n";
    cout << "1 - View properties\n";
    cout << "2 - " << COLOR_FAV << "Favorites list" << COLOR_RESET << "\n";
    cout << "0 - Exit\n";
    cout << "--------------\n";
}

void viewProperties(PropertyCatalog& catalog) {
    system("clear");
    catalog.viewAvailableProperties();
    
    int available = catalog.getAvailableCount();
    if (available == 0) {
        waitEnter();
        return;
    }

    int choice = readIntRange(
        "Property number to view details (-1 to go back, 0-" + to_string(available - 1) + " for a property): ",
        -1, available - 1);

    if (choice == -1) return;

    Property* prop = catalog.getPropertyAt(choice);
    if (!prop) {
        system("clear");
        cout << COLOR_ERR << "Invalid property selection.\n" << COLOR_RESET;
        waitEnter();
        return;
    }

    system("clear");
    cout << *prop << "\n";
    cout << "1 - Add to favorites\n";
    cout << "2 - Buy property\n";
    cout << "0 - Back to menu\n";

    int action = readIntRange("Enter option (0, 1 or 2): ", 0, 2);

    if (action == 1) {
        catalog.addToFavorites(choice);
    } else if (action == 2) {
        cout << "Are you sure you want to buy " << COLOR_TITLE << prop->getTitle() << COLOR_RESET
             << " for " << COLOR_PRICE << prop->getPrice() << " EUR" << COLOR_RESET << "?\n";
        int confirm = readIntRange("Confirm purchase (1 = Yes, 0 = No): ", 0, 1);
        if (confirm == 1) {
            catalog.buyProperty(choice);
        } else {
            cout << "Purchase cancelled.\n";
        }
    }

    if (action != 0) waitEnter();
}

void viewFavorites(PropertyCatalog& catalog) {
    system("clear");
    catalog.displayFavorites();

    FavoriteList& favorites = catalog.getFavorites();
    if (favorites.getSize() == 0) {
        waitEnter();
        return;
    }

    int choice = readIntRange(
        "Property number to view details (-1 to go back, 0-" + to_string(favorites.getSize() - 1) + " for a property): ",
        -1, favorites.getSize() - 1);

    if (choice == -1) return;

    Property* prop = favorites.getAt(choice);
    if (!prop) {
        system("clear");
        cout << COLOR_ERR << "Invalid property selection.\n" << COLOR_RESET;
        waitEnter();
        return;
    }

    system("clear");
    cout << *prop << "\n";
    cout << "1 - Remove from favorites\n";
    cout << "2 - Buy property\n";
    cout << "0 - Back to menu\n";

    int action = readIntRange("Enter option (0, 1 or 2): ", 0, 2);

    if (action == 1) {
        catalog.removeFromFavorites(choice);
    } else if (action == 2) {
        cout << "Are you sure you want to buy " << COLOR_TITLE << prop->getTitle() << COLOR_RESET
             << " for " << COLOR_PRICE << prop->getPrice() << " EUR" << COLOR_RESET << "?\n";
        int confirm = readIntRange("Confirm purchase (1 = Yes, 0 = No): ", 0, 1);
        if (confirm == 1) {
            catalog.buyProperty(choice);
        } else {
            cout << "Purchase cancelled.\n";
        }
    }

    if (action != 0) waitEnter();
}

void handleMenu(int option, PropertyCatalog& catalog) {
    switch (option) {
        case 1: viewProperties(catalog); break;
        case 2: viewFavorites(catalog); break;
        case 0: cout << "EXIT!\n"; break;
        default: cout << COLOR_ERR << "Invalid option!\n" << COLOR_RESET; break;
    }
}

// ==================== Template Function ====================

template<typename T>
void printIfAvailable(const vector<T*>& items, int index) {
    if (index >= 0 && index < items.size() && items[index] != nullptr) {
        cout << *items[index] << "\n";
    } else {
        cout << COLOR_ERR << "Property not found.\n" << COLOR_RESET;
    }
}

// ==================== Command-Line Handler ====================

void handleCommandLineMode(int argc, char* argv[], PropertyCatalog& catalog) {
    if (argc < 2) return;

    string command = argv[1];

    if (command == "view") {
        cout << "Available Properties:\n\n";
        int idx = 0;
        for (auto p : catalog.allProperties) {
            if (!p->getIsBought()) {
                cout << "=== Property " << idx++ << " ===\n" << *p << "\n\n";
            }
        }
    } 
    else if (command == "favorites") {
        cout << COLOR_FAV << "Favorite Properties:\n\n" << COLOR_RESET;
        FavoriteList& fav = catalog.getFavorites();
        for (int i = 0; i < fav.getSize(); i++) {
            cout << "=== Favorite " << i << " ===\n" << *fav.getAt(i) << "\n\n";
        }
    } 
    else if (command == "favorite" && argc == 3) {
        int idx = atoi(argv[2]);
        if (idx >= 0 && idx < NUM_ADS) {
            catalog.addToFavorites(idx);
            cout << COLOR_FAV << "Property added to favorites.\n" << COLOR_RESET;
        } else {
            cout << COLOR_ERR << "Invalid index.\n" << COLOR_RESET;
            exit(1);
        }
    } 
    else if (command == "buy" && argc == 3) {
        int idx = atoi(argv[2]);
        if (idx >= 0 && idx < NUM_ADS) {
            Property* p = catalog.getPropertyAt(idx);
            if (p && !p->getIsBought()) {
                catalog.buyProperty(idx);
                cout << COLOR_PRICE << "Purchase successful.\n" << COLOR_RESET;
            } else {
                cout << COLOR_ERR << "Property not available for purchase.\n" << COLOR_RESET;
                exit(1);
            }
        } else {
            cout << COLOR_ERR << "Invalid index.\n" << COLOR_RESET;
            exit(1);
        }
    } 
    else {
        return;
    }
    exit(0);
}

// ==================== Main ====================

int main(int argc, char* argv[]) {
    PropertyCatalog catalog;
    catalog.loadData();

    // Handle command-line modes
    if (argc > 1) {
        handleCommandLineMode(argc, argv, catalog);
        return 0;
    }

    // Interactive menu mode
    int option;
    do {
        system("clear");
        displayHeader();
        option = readIntRange("Enter option (0 to exit, 1 or 2): ", 0, 2);
        system("clear");
        handleMenu(option, catalog);
    } while (option > 0 && option <= 2);

    return 0;
}
