#include "../include/FavoriteList.h"
#include "../include/colors.h"
#include <iostream>

// add

void FavoriteList::add(std::shared_ptr<Property> p) {
    if (!p || p->getIsFavorite()) return;   // already favourited – ignore
    p->setIsFavorite(true);
    favoriteProperties.push_back(p);
}

// remove (by index)

void FavoriteList::remove(int index) {
    if (index < 0 || index >= static_cast<int>(favoriteProperties.size())) return;
    favoriteProperties[index]->setIsFavorite(false);
    favoriteProperties.erase(favoriteProperties.begin() + index);
}

// removeByPtr

void FavoriteList::removeByPtr(const std::shared_ptr<Property>& p) {
    for (auto it = favoriteProperties.begin(); it != favoriteProperties.end(); ++it) {
        if (*it == p) {
            (*it)->setIsFavorite(false);
            favoriteProperties.erase(it);
            return;
        }
    }
}

// display

void FavoriteList::display() const {
    std::cout << COLOR_FAV << "=== Favourite Properties ===\n" << COLOR_RESET;
    if (favoriteProperties.empty()) {
        std::cout << "  You have no favourites yet.\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(favoriteProperties.size()); ++i) {
        std::cout << "  " << i << ". "
                  << COLOR_TITLE << favoriteProperties[i]->getTitle() << COLOR_RESET
                  << "  [" << favoriteProperties[i]->getType() << "]"
                  << "  " << COLOR_PRICE << favoriteProperties[i]->getPrice()
                  << " EUR" << COLOR_RESET << "\n";
    }
}

// getAt

std::shared_ptr<Property> FavoriteList::getAt(int index) const {
    if (index < 0 || index >= static_cast<int>(favoriteProperties.size()))
        return nullptr;
    return favoriteProperties[index];
}
