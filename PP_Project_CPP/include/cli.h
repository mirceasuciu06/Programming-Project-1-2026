#pragma once
#include "PropertyCatalog.h"

/**
 * @file cli.h
 * Command-line argument parsing and dispatch layer.
 *
 * Parses argc/argv, validates every argument, executes the requested
 * operation on catalog, then terminates with an appropriate exit code.
 *
 * Supported commands:
 *   view
 *   favorites
 *   favorite  <index>
 *   buy       <index>
 *   add       <type> <title> <desc> <price> <loc> <size> <rooms> <baths> <floors> <parking> <year>
 *   delete    <index>
 *   modify    <index> <field> <new_value>
 *   sold
 */
bool handleCLI(int argc, char* argv[], PropertyCatalog& catalog);
