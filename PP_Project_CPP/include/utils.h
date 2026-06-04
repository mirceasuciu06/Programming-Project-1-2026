#pragma once
#include <vector>
#include <list>
#include <memory>
#include <iostream>
#include <string>
#include "colors.h"

/**
 * @file utils.h
 * @brief Template utilities and free helper functions.
 *
 * The template functions here are used across both command-line and
 * interactive modes to avoid code duplication.
 */

// Template: print any indexed collection of Property-derived objects

/**
 * @brief Prints the property at @p index inside @p container, if valid.
 *
 * Works with any container whose elements are shared_ptr<T> where T has
 * an operator<<.  Called with both std::list and std::vector iterables.
 *
 * @tparam Container  Any forward-iterable container of shared_ptr<T>.
 * @param  container  The collection to index into.
 * @param  index      Zero-based position to print.
 */
template<typename Container>
void printAtIndex(const Container& container, int index) {
    int i = 0;
    for (const auto& item : container) {
        if (i == index) {
            if (item) {
                std::cout << *item << "\n";
            } else {
                std::cout << COLOR_ERR << "Property not found.\n" << COLOR_RESET;
            }
            return;
        }
        ++i;
    }
    std::cout << COLOR_ERR << "Index " << index << " is out of range.\n" << COLOR_RESET;
}

/**
 * @brief Filters a container by a predicate and prints matching items.
 *
 * @tparam Container  Any forward-iterable container of shared_ptr<T>.
 * @tparam Pred       Callable returning bool for a const shared_ptr<T>&.
 * @param  container  Source collection.
 * @param  pred       Filter predicate.
 * @param  label      Section header printed above results.
 * @return            Number of items that matched.
 */
template<typename Container, typename Pred>
int printFiltered(const Container& container, Pred pred, const std::string& label) {
    std::cout << COLOR_INFO << label << COLOR_RESET << "\n";
    int count = 0;
    for (const auto& item : container) {
        if (item && pred(item)) {
            std::cout << count << ". " << COLOR_TITLE
                      << item->getTitle() << COLOR_RESET << "\n";
            ++count;
        }
    }
    if (count == 0) {
        std::cout << "  (no results)\n";
    }
    return count;
}

// Non-template helpers

/// Prints a separator line of @p width dashes.
void printSeparator(int width = 60);

/// Prints the application banner / logo.
void printBanner();

/// Prints the main interactive menu.
void printMainMenu();
