#pragma once
#include <list>
#include <memory>
#include <string>
#include "Property.h"
#include "FavoriteList.h"

/**
 * @class PropertyCatalog
 * @brief Central store for all property listings.
 *
 * Responsibilities (Student 1 – Rusu Mihai Cristian):
 *   - Add / delete / modify listings
 *   - Persist listings to ads.txt
 *   - Persist favourite/bought flags to favorites.dat
 *
 * Responsibilities (Student 2 – Suciu Mircea Luca):
 *   - Search and filter
 *   - Manage the FavoriteList
 *   - Purchase workflow
 *
 * Relationships:
 *   - COMPOSITION with FavoriteList (FavoriteList is part of catalog)
 *   - OWNERSHIP of Property objects via shared_ptr
 */
class PropertyCatalog {
private:
    std::list<std::shared_ptr<Property>> allProperties; ///< STL list
    FavoriteList favorites;                             ///< User's shortlist (composition)

    // Private helpers
    void initDefaultAds();  ///< Seeds catalog with built-in sample listings
    void resetAllFlags();   ///< Clears isFavorite and isBought on all properties

    std::shared_ptr<Property> getAvailableAt(int index) const;

public:
    PropertyCatalog()  = default;
    ~PropertyCatalog() = default;

    // Persistence
    void loadData();    ///< Loads ads.txt then favorites.dat; seeds defaults if missing
    void saveAds();     ///< Writes all properties to ads.txt
    void saveData();    ///< Writes isFavorite / isBought flags to favorites.dat

    // Catalog management
    /// Creates and appends a new property from its raw fields.
    /// @p type must be "House" or "Apartment" (case-insensitive).
    bool addProperty(const std::string& type,
                     const std::string& title, const std::string& desc,
                     int price, const std::string& loc,
                     int size, int rooms, int baths,
                     int floors, int parking, int year);

    /// Deletes the property at the given *overall* list index.
    /// Returns false if the index is invalid or property is already bought.
    bool deleteProperty(int index);

    /// Modifies one field of the property at *overall* list index @p index.
    /// Valid field names: title description price location size rooms
    ///                    bathrooms floors parking year
    /// Returns false on invalid index or unknown field name.
    bool modifyProperty(int index, const std::string& field, const std::string& value);

    // User interactions
    /// Marks property at available-index @p index as favourite.
    /// Returns false if index invalid or already favourite.
    bool addToFavorites(int index);

    /// Un-marks property at available-index @p index as favourite.
    bool removeFromFavorites(int index);

    /// Purchases the available property at @p index.
    /// Returns false if the index is invalid or already bought.
    bool buyProperty(int index);

    // Display helpers
    void viewAvailableProperties()  const;  ///< Lists non-bought properties
    void viewSoldProperties()       const;  ///< Lists bought properties
    void displayFavorites()         const;  ///< Delegates to FavoriteList::display()

    // Accessors
    int  getAvailableCount() const;
    int  getTotalCount()     const;

    FavoriteList&                                   getFavorites()    { return favorites; }
    const std::list<std::shared_ptr<Property>>&     getAllProperties() const { return allProperties; }
};
