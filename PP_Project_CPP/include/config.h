#pragma once
#include <string>

// File paths
const std::string ADS_FILE  = "ads.txt";       // Pipe-delimited property listings
const std::string DATA_FILE = "favorites.dat"; // Binary flags (isFavorite / isBought)

// Maximum number of ad slots tracked in favorites.dat.
const int MAX_PROPERTIES = 50;
