#include "../include/Property.h"
#include <ostream>

// Constructors

Property::Property(): price(0), size(0), rooms(0), bathrooms(0), floors(0), parking(0), year(0), isFavorite(false), isBought(false) {}

Property::Property(const std::string& t, const std::string& d, int p, const std::string& l, int s, int r, int b, int f, int pk, int y)
    : title(t), description(d), price(p), location(l), size(s), rooms(r), bathrooms(b), floors(f), parking(pk), year(y), isFavorite(false), isBought(false) {}

// Operator<<

std::ostream& operator<<(std::ostream& os, const Property& p) {
    p.display();
    return os;
}
