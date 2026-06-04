#include "../include/Apartment.h"
#include "../include/colors.h"
#include <iostream>
#include <iomanip>

// Constructor

Apartment::Apartment(const std::string& t, const std::string& d, int p,
                     const std::string& l, int s, int r, int b, int f,
                     int pk, int y)
    : Property(t, d, p, l, s, r, b, f, pk, y) {}

// display

void Apartment::display() const {
    const int W = 14;
    std::cout
        << COLOR_INFO << std::setw(W) << std::left << "Type:"
        << COLOR_RESET  << getType() << "\n"

        << COLOR_TITLE  << std::setw(W) << std::left << "Title:"
        << COLOR_RESET  << title << "\n"

        << std::setw(W) << std::left << "Description:"
        << description << "\n"

        << COLOR_PRICE  << std::setw(W) << std::left << "Price:"
        << COLOR_RESET  << price << " EUR\n"

        << COLOR_LOC    << std::setw(W) << std::left << "Location:"
        << COLOR_RESET  << location << "\n"

        << std::setw(W) << std::left << "Size:"
        << size << " m2\n"

        << std::setw(W) << std::left << "Rooms:"       << rooms     << "\n"
        << std::setw(W) << std::left << "Bathrooms:"   << bathrooms << "\n"
        << std::setw(W) << std::left << "Floors:"      << floors    << "\n"
        << std::setw(W) << std::left << "Parking:"     << parking   << "\n"
        << std::setw(W) << std::left << "Year built:"  << year      << "\n"
        << (isFavorite ? (COLOR_FAV   + std::string(" Favourite")  + COLOR_RESET + "\n") : "")
        << (isBought   ? (COLOR_PRICE + std::string(" Purchased")   + COLOR_RESET + "\n") : "");
}
