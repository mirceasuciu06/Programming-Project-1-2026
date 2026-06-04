#pragma once
#include <vector>
#include <memory>
#include "Property.h"

/**
 * @class FavoriteList
 * Manages the user's shortlisted (favourited) properties.
 *
 * Relationship: AGGREGATION with Property.
 *   FavoriteList holds shared_ptr<Property> references that are also
 *   owned by PropertyCatalog, so destruction of FavoriteList does NOT
 *   delete the underlying Property objects.
 *
 * Invariant: every property in this list has isFavorite == true
 *            and isBought == false.
 */
class FavoriteList {
private:
    std::vector<std::shared_ptr<Property>> favoriteProperties;

public:
    FavoriteList()  = default;
    ~FavoriteList() = default;

    /// Adds @p p to favorites; sets isFavorite = true.
    /// No-op if @p is already marked as favourite.
    void add(std::shared_ptr<Property> p);

    /// Removes the property at position @p index from the list.
    /// Sets isFavorite = false on the property.
    void remove(int index);

    /// Removes the property whose title matches @p p from the list.
    void removeByPtr(const std::shared_ptr<Property>& p);

    /// Prints all favourited property titles to stdout.
    void display() const;

    // Accessors
    int getSize() const { return static_cast<int>(favoriteProperties.size()); }
    std::shared_ptr<Property> getAt(int index) const;
    std::vector<std::shared_ptr<Property>>& getAll() { return favoriteProperties; }
};
