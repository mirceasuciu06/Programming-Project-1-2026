#include "../include/utils.h"
#include "../include/colors.h"
#include <iostream>
#include <string>

void printSeparator(int width) {
    for (int i = 0; i < width; ++i) std::cout << '-';
    std::cout << "\n";
}

void printBanner() {
    std::cout << COLOR_TITLE
              << "============================================================\n"
              << "              Real Estate Buying / Selling System           \n"
              << "============================================================\n"
              << COLOR_RESET;
}

void printMainMenu() {
    printBanner();
    std::cout << "\n"
              << COLOR_INFO << "  Interactive mode – run with the commands below:\n" << COLOR_RESET
              << "\n";
    printSeparator(60);
    std::cout
        << "  " << COLOR_TITLE << "VIEWING\n" << COLOR_RESET
        << "    ./real_estate view\n"
        << "    ./real_estate favorites\n"
        << "    ./real_estate sold\n"
        << "\n"
        << "  " << COLOR_TITLE << "MANAGE FAVOURITES\n" << COLOR_RESET
        << "    ./real_estate favorite  <index>\n"
        << "\n"
        << "  " << COLOR_TITLE << "PURCHASE\n" << COLOR_RESET
        << "    ./real_estate buy       <index>\n"
        << "\n"
        << "  " << COLOR_TITLE << "ADMIN – LISTINGS\n" << COLOR_RESET
        << "    ./real_estate add  <type> \"<title>\" \"<desc>\" <price> \"<location>\"\n"
        << "                       <size> <rooms> <bathrooms> <floors> <parking> <year>\n"
        << "    ./real_estate delete  <index>\n"
        << "    ./real_estate modify  <index> <field> <new_value>\n"
        << "\n"
        << "      Valid fields for modify: title description price location\n"
        << "                               size rooms bathrooms floors parking year\n"
        << "      Valid types for add:     House  Apartment\n";
    printSeparator(60);
    std::cout << "\n";
}
