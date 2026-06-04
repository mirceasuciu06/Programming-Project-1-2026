#pragma once
#include "Property.h"

/**
 * @class Apartment
 * 
 * Concrete property type for apartments.
 * Inherits all fields from Property and provides an apartment-specific
 * display() implementation that shows the "Apartment" type badge.
 */
class Apartment : public Property {
public:
    Apartment() = default;
    Apartment(const std::string& t, const std::string& d, int p, const std::string& l, int s, int r, int b, int f, int pk, int y);

    void display()  const override;
    std::string getType()  const override { return "Apartment"; }
};
