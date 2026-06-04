#pragma once
#include <string>
#include <ostream>

/**
 * @class Property
 * @brief Abstract base class for all real-estate listing types.
 *
 * Holds the common data fields shared by every listing (House, Apartment, …).
 * Concrete sub-classes must implement display() and getType().
 *
 * Relationships
 *   - Inherited by  : House, Apartment
 *   - Aggregated by : FavoriteList   (stores shared_ptr<Property>)
 *   - Contained in  : PropertyCatalog (via std::list<shared_ptr<Property>>)
 */
class Property {
protected:
    std::string title;
    std::string description;
    int         price;
    std::string location;
    int         size;
    int         rooms;
    int         bathrooms;
    int         floors;
    int         parking;
    int         year;

    bool isFavorite;
    bool isBought;

public:
    // Constructors
    Property();
    Property(const std::string& t, const std::string& d, int p,
             const std::string& l, int s, int r, int b, int f, int pk, int y);

    virtual ~Property() = default;

    // Pure-virtual interface
    /// Prints a formatted, coloured listing card to stdout.
    virtual void display() const = 0;
    /// Returns a human-readable type label, e.g. "House" or "Apartment".
    virtual std::string getType() const = 0;

    // Operator overload
    /// Delegates to display(); enables `cout << *property`.
    friend std::ostream& operator<<(std::ostream& os, const Property& p);

    // Getters
    std::string getTitle()       const { return title; }
    std::string getDescription() const { return description; }
    int         getPrice()       const { return price; }
    std::string getLocation()    const { return location; }
    int         getSize()        const { return size; }
    int         getRooms()       const { return rooms; }
    int         getBathrooms()   const { return bathrooms; }
    int         getFloors()      const { return floors; }
    int         getParking()     const { return parking; }
    int         getYear()        const { return year; }
    bool        getIsFavorite()  const { return isFavorite; }
    bool        getIsBought()    const { return isBought; }

    // Setters
    void setTitle(const std::string& t)    { title = t; }
    void setDescription(const std::string& d){ description = d; }
    void setPrice(int p)                   { price = p; }
    void setLocation(const std::string& l) { location = l; }
    void setSize(int s)                    { size = s; }
    void setRooms(int r)                   { rooms = r; }
    void setBathrooms(int b)               { bathrooms = b; }
    void setFloors(int f)                  { floors = f; }
    void setParking(int pk)                { parking = pk; }
    void setYear(int y)                    { year = y; }
    void setIsFavorite(bool f)             { isFavorite = f; }
    void setIsBought(bool b)               { isBought = b; }
};
