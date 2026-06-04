#include "../include/cli.h"
#include "../include/colors.h"
#include "../include/config.h"
#include "../include/utils.h"

#include <iostream>
#include <string>
#include <stdexcept>

// Local helpers

static void usageError(const std::string& msg) {
    std::cerr << COLOR_ERR << "Error: " << msg << COLOR_RESET << "\n" << "Run ./real_estate with no arguments to see all available commands.\n";
}

static int parseIndex(const std::string& s, const std::string& context) {
    try {
        int v = std::stoi(s);
        if (v < 0) throw std::invalid_argument("negative");
        return v;
    } catch (...) {
        throw std::invalid_argument(
            "\"" + s + "\" is not a valid non-negative integer for <" + context + ">.");
    }
}

static int parsePositiveInt(const std::string& s, const std::string& field) {
    try {
        int v = std::stoi(s);
        if (v <= 0) throw std::invalid_argument("non-positive");
        return v;
    } catch (...) {
        throw std::invalid_argument(
            "\"" + s + "\" is not a valid positive integer for <" + field + ">.");
    }
}

// Main

bool handleCLI(int argc, char* argv[], PropertyCatalog& catalog) {
    if (argc < 2) return false;

    const std::string cmd = argv[1];

    // view
    if (cmd == "view") {
        catalog.viewAvailableProperties();
        // Also print full detail for each available property
        std::cout << "\n";
        int idx = 0;
        for (const auto& p : catalog.getAllProperties()) {
            if (!p->getIsBought()) {
                printSeparator();
                std::cout << "Property #" << idx++ << "\n";
                std::cout << *p << "\n";
            }
        }
        return true;
    }

    // favorites
    if (cmd == "favorites") {
        catalog.displayFavorites();
        // Full detail for each favourite
        FavoriteList& fav = catalog.getFavorites();
        if (fav.getSize() > 0) {
            std::cout << "\n";
            for (int i = 0; i < fav.getSize(); ++i) {
                printSeparator();
                std::cout << "Favourite #" << i << "\n";
                std::cout << *fav.getAt(i) << "\n";
            }
        }
        return true;
    }

    // sold
    if (cmd == "sold") {
        catalog.viewSoldProperties();
        return true;
    }

    // favorite <index>
    if (cmd == "favorite") {
        if (argc != 3) {
            usageError("'favorite' requires exactly one argument: <index>");
            std::exit(1);
        }
        int idx;
        try { idx = parseIndex(argv[2], "index"); }
        catch (const std::invalid_argument& e) {
            usageError(e.what());
            std::exit(1);
        }
        if (!catalog.addToFavorites(idx)) std::exit(1);
        std::cout << COLOR_FAV << "* Property #" << idx << " added to favourites.\n" << COLOR_RESET;
        return true;
    }

    // buy <index>
    if (cmd == "buy") {
        if (argc != 3) {
            usageError("'buy' requires exactly one argument: <index>");
            std::exit(1);
        }
        int idx;
        try { idx = parseIndex(argv[2], "index"); }
        catch (const std::invalid_argument& e) {
            usageError(e.what());
            std::exit(1);
        }
        const auto& all = catalog.getAllProperties();
        std::string title; int price = 0;
        {
            int avail = 0;
            for (const auto& p : all) {
                if (!p->getIsBought()) {
                    if (avail == idx) { title = p->getTitle(); price = p->getPrice(); break; }
                    ++avail;
                }
            }
        }
        if (!catalog.buyProperty(idx)) std::exit(1);
        std::cout << COLOR_PRICE
                  << "* Congratulations! You purchased \"" << title
                  << "\" for " << price << " EUR.\n"
                  << COLOR_RESET;
        return true;
    }

    // add <type> <title> <desc> <price> <loc> <size> <rooms> <baths> <floors> <parking> <year>
    if (cmd == "add") {
        if (argc != 13) {
            usageError("'add' requires 11 arguments:\n"
                       "  add <type> <title> <description> <price> <location>\n"
                       "      <size> <rooms> <bathrooms> <floors> <parking> <year>");
            std::exit(1);
        }
        try {
            std::string type  = argv[2];
            std::string title = argv[3];
            std::string desc  = argv[4];
            int price         = parsePositiveInt(argv[5],  "price");
            std::string loc   = argv[6];
            int size          = parsePositiveInt(argv[7],  "size");
            int rooms         = parsePositiveInt(argv[8],  "rooms");
            int baths         = parsePositiveInt(argv[9],  "bathrooms");
            int floors        = parsePositiveInt(argv[10], "floors");
            int parking       = std::stoi(std::string(argv[11]));
            int year          = parsePositiveInt(argv[12], "year");

            if (!catalog.addProperty(type, title, desc, price, loc, size, rooms, baths, floors, parking, year))
                std::exit(1);

            std::cout << COLOR_INFO << "* Property \"" << title << "\" added successfully.\n" << COLOR_RESET;
        } catch (const std::invalid_argument& e) {
            usageError(e.what());
            std::exit(1);
        }
        return true;
    }

    // delete <index>
    if (cmd == "delete") {
        if (argc != 3) {
            usageError("'delete' requires exactly one argument: <index>");
            std::exit(1);
        }
        int idx;
        try { idx = parseIndex(argv[2], "index"); }
        catch (const std::invalid_argument& e) {
            usageError(e.what());
            std::exit(1);
        }
        if (!catalog.deleteProperty(idx)) std::exit(1);
        std::cout << COLOR_INFO << "* Property #" << idx << " deleted.\n" << COLOR_RESET;
        return true;
    }

    // modify <index> <field> <new_value>
    if (cmd == "modify") {
        if (argc != 5) {
            usageError("'modify' requires three arguments: <index> <field> <new_value>\n"
                       "  Valid fields: title description price location\n"
                       "               size rooms bathrooms floors parking year");
            std::exit(1);
        }
        int idx;
        try { idx = parseIndex(argv[2], "index"); }
        catch (const std::invalid_argument& e) {
            usageError(e.what());
            std::exit(1);
        }
        std::string field = argv[3];
        std::string value = argv[4];
        if (!catalog.modifyProperty(idx, field, value)) std::exit(1);
        std::cout << COLOR_INFO << "* Property #" << idx << ": field \"" << field
                  << "\" updated to \"" << value << "\".\n" << COLOR_RESET;
        return true;
    }

    // Unknown command message
    usageError("unknown command \"" + cmd + "\".");
    std::exit(1);
}
