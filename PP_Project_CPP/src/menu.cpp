#include "../include/menu.h"
#include "../include/utils.h"
#include "../include/colors.h"
#include <iostream>

/**
 * @brief Displays the full current state of the catalog and prints
 *        every available CLI command the user can run next.
 *
 * Because std::cin is forbidden by the project specification, the
 * "interactive" session is read-only: it shows all listings and
 * instructions, then exits cleanly.  The user re-runs the binary
 * with the printed arguments to perform any action.
 */
void runInteractiveMenu(PropertyCatalog& catalog) {
    printMainMenu();

    // Available listings
    catalog.viewAvailableProperties();
    std::cout << "\n";

    // Favourites summary
    catalog.displayFavorites();
    std::cout << "\n";

    // Hint
    std::cout << COLOR_INFO
              << "Tip: run  ./real_estate view  to see full property details.\n"
              << COLOR_RESET;
}
