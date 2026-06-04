#include "../include/PropertyCatalog.h"
#include "../include/House.h"
#include "../include/Apartment.h"
#include "../include/colors.h"
#include "../include/config.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

// Internal helpers

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return s;
}

static std::vector<std::string> splitPipe(const std::string& line) {
    std::vector<std::string> tokens;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, '|')) {
        tokens.push_back(token);
    }
    return tokens;
}

static std::shared_ptr<Property> makeProperty(
        const std::string& type,
        const std::string& title, const std::string& desc, int price,
        const std::string& loc,   int size,  int rooms, int baths,
        int floors, int parking,  int year)
{
    std::string t = toLower(type);
    if (t == "house")     return std::make_shared<House>    (title, desc, price, loc, size, rooms, baths, floors, parking, year);
    if (t == "apartment") return std::make_shared<Apartment>(title, desc, price, loc, size, rooms, baths, floors, parking, year);
    return nullptr;
}

void PropertyCatalog::initDefaultAds() {
    struct Seed {
        const char* type;
        const char* title;
        const char* desc;
        int price;
        const char* loc;
        int size, rooms, baths, floors, parking, year;
    };

    static const Seed seeds[] = {
        {"House",     "Modern Family House",    "Spacious modern home with large garden and open living area.",      320000, "Cluj-Napoca, Romania",  180, 5, 3, 2, 2, 2016},
        {"Apartment", "City Center Apartment",  "Bright apartment close to shops, restaurants and public transport.",145000, "Timisoara, Romania",     75, 3, 2, 1, 1, 2010},
        {"House",     "Luxury Villa",           "Premium villa with swimming pool and large terrace.",               780000, "Bucharest, Romania",    420, 8, 5, 3, 4, 2018},
        {"House",     "Cozy Suburban Home",     "Quiet residential area with backyard and garage.",                  210000, "Arad, Romania",         140, 4, 2, 2, 2, 2005},
        {"Apartment", "Downtown Studio Loft",   "Compact loft perfect for young professionals.",                      98000, "Brasov, Romania",        45, 1, 1, 1, 0, 2014},
        {"House",     "Mountain View Chalet",   "Beautiful chalet with wooden interior and mountain views.",         350000, "Sinaia, Romania",        200, 6, 3, 2, 2, 2012},
        {"House",     "Lakeside Cottage",       "Relaxing cottage near the lake with private dock.",                 265000, "Oradea, Romania",        160, 5, 2, 2, 2, 2008},
        {"House",     "Modern Duplex",          "Stylish duplex with separate entrances and garden.",                295000, "Iasi, Romania",          190, 6, 3, 2, 2, 2017},
        {"House",     "Historic Townhouse",     "Renovated historic property with classic architecture.",            410000, "Sibiu, Romania",         220, 7, 3, 3, 1, 1935},
        {"House",     "Eco Smart Home",         "Energy-efficient home with solar panels and smart systems.",        360000, "Timisoara, Romania",     170, 5, 3, 2, 2, 2021},
    };

    for (const auto& s : seeds) {
        auto p = makeProperty(s.type, s.title, s.desc, s.price, s.loc,
                              s.size, s.rooms, s.baths, s.floors, s.parking, s.year);
        if (p) allProperties.push_back(p);
    }
}

void PropertyCatalog::resetAllFlags() {
    for (auto& p : allProperties) {
        p->setIsFavorite(false);
        p->setIsBought(false);
    }
}

// Persistence

void PropertyCatalog::loadData() {
    // 1. Load ads
    {
        std::ifstream file(ADS_FILE);
        if (!file.is_open()) {
            initDefaultAds();
            saveAds();
        } else {
            std::string line;
            while (std::getline(file, line)) {
                if (line.empty()) continue;
                if (!line.empty() && line.back() == '\r') line.pop_back();

                auto tok = splitPipe(line);
                // Format: type|title|desc|price|loc|size|rooms|baths|floors|parking|year
                if (tok.size() < 11) {
                    if (tok.size() == 10) tok.insert(tok.begin(), "House");
                    else continue;
                }
                try {
                    auto p = makeProperty(
                        tok[0], tok[1], tok[2], std::stoi(tok[3]),
                        tok[4],  std::stoi(tok[5]),  std::stoi(tok[6]),
                        std::stoi(tok[7]),  std::stoi(tok[8]),
                        std::stoi(tok[9]),  std::stoi(tok[10]));
                    if (p) allProperties.push_back(p);
                } catch (...) {
                }
            }
            // If nothing loaded, fall back to defaults
            if (allProperties.empty()) {
                initDefaultAds();
                saveAds();
            }
        }
    }

    // 2. Load flags
    {
        std::ifstream file(DATA_FILE, std::ios::binary);
        if (!file.is_open()) {
            resetAllFlags();
            saveData();
            return;
        }

        int flags[MAX_PROPERTIES][2] = {};
        file.read(reinterpret_cast<char*>(flags), sizeof(flags));
        file.close();

        int idx = 0;
        for (auto& p : allProperties) {
            if (idx >= MAX_PROPERTIES) break;
            bool fav    = (flags[idx][0] != 0);
            bool bought = (flags[idx][1] != 0);
            p->setIsBought(bought);
            p->setIsFavorite(false);
            if (fav && !bought) {
                favorites.add(p);
            }
            ++idx;
        }
    }
}

void PropertyCatalog::saveAds() {
    std::ofstream file(ADS_FILE);
    if (!file.is_open()) {
        std::cerr << COLOR_ERR << "Error: cannot write to " << ADS_FILE << COLOR_RESET << "\n";
        return;
    }
    for (const auto& p : allProperties) {
        file << p->getType()        << "|"
             << p->getTitle()       << "|"
             << p->getDescription() << "|"
             << p->getPrice()       << "|"
             << p->getLocation()    << "|"
             << p->getSize()        << "|"
             << p->getRooms()       << "|"
             << p->getBathrooms()   << "|"
             << p->getFloors()      << "|"
             << p->getParking()     << "|"
             << p->getYear()        << "\n";
    }
}

void PropertyCatalog::saveData() {
    int flags[MAX_PROPERTIES][2] = {};
    int idx = 0;
    for (const auto& p : allProperties) {
        if (idx >= MAX_PROPERTIES) break;
        flags[idx][0] = p->getIsFavorite() ? 1 : 0;
        flags[idx][1] = p->getIsBought()   ? 1 : 0;
        ++idx;
    }
    std::ofstream file(DATA_FILE, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << COLOR_ERR << "Error: cannot write to " << DATA_FILE << COLOR_RESET << "\n";
        return;
    }
    file.write(reinterpret_cast<const char*>(flags), sizeof(flags));
}

// Catalog management

bool PropertyCatalog::addProperty(
        const std::string& type,
        const std::string& title, const std::string& desc, int price,
        const std::string& loc,   int size,  int rooms, int baths,
        int floors, int parking,  int year)
{
    if (static_cast<int>(allProperties.size()) >= MAX_PROPERTIES) {
        std::cerr << COLOR_ERR << "Error: catalog is full (max " << MAX_PROPERTIES << " properties).\n" << COLOR_RESET;
        return false;
    }
    auto p = makeProperty(type, title, desc, price, loc, size, rooms, baths, floors, parking, year);
    if (!p) {
        std::cerr << COLOR_ERR << "Error: unknown property type \"" << type
                  << "\". Use \"House\" or \"Apartment\".\n" << COLOR_RESET;
        return false;
    }
    allProperties.push_back(p);
    saveAds();
    saveData();
    return true;
}

bool PropertyCatalog::deleteProperty(int index) {
    if (index < 0 || index >= getTotalCount()) {
        std::cerr << COLOR_ERR << "Error: index " << index << " is out of range [0, " << getTotalCount() - 1 << "].\n" << COLOR_RESET;
        return false;
    }
    auto it = allProperties.begin();
    std::advance(it, index);
    if ((*it)->getIsBought()) {
        std::cerr << COLOR_ERR << "Error: cannot delete a property that has already been purchased.\n" << COLOR_RESET;
        return false;
    }
    favorites.removeByPtr(*it);
    allProperties.erase(it);
    saveAds();
    saveData();
    return true;
}

bool PropertyCatalog::modifyProperty(int index, const std::string& field, const std::string& value) {
    if (index < 0 || index >= getTotalCount()) {
        std::cerr << COLOR_ERR << "Error: index " << index << " is out of range.\n" << COLOR_RESET;
        return false;
    }
    auto it = allProperties.begin();
    std::advance(it, index);
    auto& p = *it;

    std::string f = toLower(field);
    try {
        if      (f == "title")       p->setTitle(value);
        else if (f == "description") p->setDescription(value);
        else if (f == "price")       p->setPrice(std::stoi(value));
        else if (f == "location")    p->setLocation(value);
        else if (f == "size")        p->setSize(std::stoi(value));
        else if (f == "rooms")       p->setRooms(std::stoi(value));
        else if (f == "bathrooms")   p->setBathrooms(std::stoi(value));
        else if (f == "floors")      p->setFloors(std::stoi(value));
        else if (f == "parking")     p->setParking(std::stoi(value));
        else if (f == "year")        p->setYear(std::stoi(value));
        else {
            std::cerr << COLOR_ERR << "Error: unknown field \"" << field
                      << "\". Valid fields: title description price location "
                         "size rooms bathrooms floors parking year\n" << COLOR_RESET;
            return false;
        }
    } catch (const std::exception&) {
        std::cerr << COLOR_ERR << "Error: \"" << value
                  << "\" is not a valid integer for field \"" << field << "\".\n" << COLOR_RESET;
        return false;
    }

    saveAds();
    return true;
}

// User interactions

std::shared_ptr<Property> PropertyCatalog::getAvailableAt(int index) const {
    int count = 0;
    for (const auto& p : allProperties) {
        if (!p->getIsBought()) {
            if (count == index) return p;
            ++count;
        }
    }
    return nullptr;
}

bool PropertyCatalog::addToFavorites(int index) {
    auto p = getAvailableAt(index);
    if (!p) {
        std::cerr << COLOR_ERR << "Error: no available property at index " << index << ".\n" << COLOR_RESET;
        return false;
    }
    if (p->getIsFavorite()) {
        std::cerr << COLOR_ERR << "Error: property is already in your favourites.\n" << COLOR_RESET;
        return false;
    }
    favorites.add(p);
    saveData();
    return true;
}

bool PropertyCatalog::removeFromFavorites(int index) {
    if (index < 0 || index >= favorites.getSize()) {
        std::cerr << COLOR_ERR << "Error: no favourite at index " << index << ".\n" << COLOR_RESET;
        return false;
    }
    favorites.remove(index);
    saveData();
    return true;
}

bool PropertyCatalog::buyProperty(int index) {
    auto p = getAvailableAt(index);
    if (!p) {
        std::cerr << COLOR_ERR << "Error: no available property at index " << index << ".\n" << COLOR_RESET;
        return false;
    }
    favorites.removeByPtr(p);
    p->setIsBought(true);
    p->setIsFavorite(false);
    saveData();
    return true;
}

// Display helpers

void PropertyCatalog::viewAvailableProperties() const {
    std::cout << COLOR_INFO << "=== Available Properties ===\n" << COLOR_RESET;
    int count = 0;
    for (const auto& p : allProperties) {
        if (!p->getIsBought()) {
            std::cout << "  " << count << ". "
                      << COLOR_TITLE << p->getTitle() << COLOR_RESET
                      << "  [" << p->getType() << "]"
                      << "  " << COLOR_PRICE << p->getPrice() << " EUR" << COLOR_RESET
                      << (p->getIsFavorite() ? (std::string("  ") + COLOR_FAV + "*" + COLOR_RESET) : "")
                      << "\n";
            ++count;
        }
    }
    if (count == 0) std::cout << "  No properties available.\n";
}

void PropertyCatalog::viewSoldProperties() const {
    std::cout << COLOR_INFO << "=== Sold / Purchased Properties ===\n" << COLOR_RESET;
    int count = 0;
    for (const auto& p : allProperties) {
        if (p->getIsBought()) {
            std::cout << "  " << count++ << ". "
                      << COLOR_TITLE << p->getTitle() << COLOR_RESET
                      << "  [" << p->getType() << "]"
                      << "  " << COLOR_PRICE << p->getPrice() << " EUR" << COLOR_RESET << "\n";
        }
    }
    if (count == 0) std::cout << "  No properties purchased yet.\n";
}

void PropertyCatalog::displayFavorites() const {
    favorites.display();
}

// Accessors

int PropertyCatalog::getAvailableCount() const {
    int c = 0;
    for (const auto& p : allProperties) if (!p->getIsBought()) ++c;
    return c;
}

int PropertyCatalog::getTotalCount() const {
    return static_cast<int>(allProperties.size());
}
