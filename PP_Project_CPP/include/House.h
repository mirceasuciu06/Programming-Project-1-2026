#pragma once
#include "Property.h"

/**
 * @class House
 * Concrete property type for houses, villas, and chalets.
 *
 * Inherits all fields from Property and provides a house-specific
 * display() implementation that shows the "House" type badge.
 */
class House : public Property {
public:
    House() = default;
    House(const std::string& t, const std::string& d, int p,
          const std::string& l, int s, int r, int b, int f, int pk, int y);

    void        display()  const override;
    std::string getType()  const override { return "House"; }
};
