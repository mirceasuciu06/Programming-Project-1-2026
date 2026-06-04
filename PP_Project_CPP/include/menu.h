#pragma once
#include "PropertyCatalog.h"

/**
 * @file menu.h
 * @brief Interactive (menu-driven) UI layer.
 *
 * All functions here prompt only via command-line argument parsing;
 * the application never reads from std::cin.  Instead, the user
 * re-runs the executable with the appropriate CLI arguments shown
 * by each menu screen.
 *
 * The interactive mode runs a loop displaying the available commands
 * and instructions for how to invoke them, then exits — the user
 * re-launches the binary with the shown arguments to perform actions.
 *
 * NOTE: because std::cin is forbidden by the project requirements,
 * the "interactive" mode is a read-only listing that instructs the
 * user which CLI command to run next.
 */
void runInteractiveMenu(PropertyCatalog& catalog);
