/**
 * Architecture (layered):
 *     Presentation layer   cli.cpp / menu.cpp             
 *     Business layer       PropertyCatalog.cpp            
 *                          FavoriteList.cpp               
 *     Domain layer         Property.cpp                   
 *                          House.cpp  / Apartment.cpp     
 *     Infrastructure       ads.txt / favorites.dat        
 *
 * Usage:
 *   ./real_estate                          – interactive overview
 *   ./real_estate view                     – list all available properties
 *   ./real_estate favorites                – list favourited properties
 *   ./real_estate sold                     – list purchased properties
 *   ./real_estate favorite  <idx>          – add to favourites
 *   ./real_estate buy       <idx>          – purchase
 *   ./real_estate add  <type> ... <year>   – add new listing
 *   ./real_estate delete    <idx>          – remove listing
 *   ./real_estate modify    <idx> <f> <v>  – update one field
 */

#include "include/PropertyCatalog.h"
#include "include/cli.h"
#include "include/menu.h"

int main(int argc, char* argv[]) {
    PropertyCatalog catalog;
    catalog.loadData();
    if (argc > 1) {
        handleCLI(argc, argv, catalog);
    } else {
        runInteractiveMenu(catalog);
    }
    return 0;
}
