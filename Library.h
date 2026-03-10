#pragma once
#include "Item.h"
#include "Patron.h"
#include "Transaction.h"
#include <functional>
#include <memory>
#include <vector>

// ***** Library class to manage the entire system
class Library {
private:
  std::vector<std::unique_ptr<LibraryItem>> items_;
  std::vector<std::unique_ptr<LibraryPatron>> patrons_;
  std::vector<std::unique_ptr<Transaction>> transactions_;

  // Helper methods
  LibraryPatron *findPatronById(const std::string &id);

  LibraryItem *findItemById(const std::string &id);

public:
  Library() = default;

  // Add methods
  void addItem(std::unique_ptr<LibraryItem> item) {
    items_.push_back(std::move(item));
  }

  void addPatron(std::unique_ptr<LibraryPatron> patron) {
    patrons_.push_back(std::move(patron));
  }

  // Checkout and return methods
  std::unique_ptr<Checkout> checkoutItem(const std::string &itemId,
                                         const std::string &patronId);

  std::unique_ptr<Return> returnItem(const std::string &itemId);

  // Search methods
  std::vector<LibraryItem *>
  searchItems(const std::function<bool(const LibraryItem &)> &predicate);

  // Report methods
  void printOverdueItems() const;

  void printPatronHistory(const std::string &patronId) const;

  void printInventory() const;
};
