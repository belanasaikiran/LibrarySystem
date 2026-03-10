#include "Library.h"

// private
LibraryPatron *Library::findPatronById(const std::string &id) {
  for (auto &patron : patrons_) {
    if (patron) {
      if (patron->getId() == id) {
        return patron.get();
      }
    }
  }
  return nullptr;
}

LibraryItem *Library::findItemById(const std::string &id) {
  // TODO: Implement this method
  for (auto &item : items_) {
    if (item && item->getId() == id) {
      return item.get();
    }
  }
  return nullptr;
}

// Checkout and return methods
std::unique_ptr<Checkout> Library::checkoutItem(const std::string &itemId,
                                                const std::string &patronId) {
  // TODO: Implement this method
  // - Find the item and patron
  // - Create a checkout transaction
  // - Update item status
  // - Store the transaction
  LibraryItem *item = findItemById(itemId);
  if (!item)
    throw ItemNotFoundException(itemId);
  LibraryPatron *patron = findPatronById(patronId);
  if (!patron)
    throw LibraryException("Patron not found");

  std::unique_ptr<Checkout> chkout = std::make_unique<Checkout>(
      std::shared_ptr<LibraryItem>(item, [](LibraryItem *) {}),
      std::shared_ptr<LibraryPatron>(patron, [](LibraryPatron *) {}));
  transactions_.push_back(std::move(chkout));
  return chkout;
}

std::unique_ptr<Return> Library::returnItem(const std::string &itemId) {
  // TODO: Implement this method
  return nullptr;
}

// Search methods
std::vector<LibraryItem *> Library::searchItems(
    const std::function<bool(const LibraryItem &)> &predicate) {
  // TODO: Implement this method
  return {};
}

// Report methods
void Library::printOverdueItems() const {
  // TODO: Implement this method
}

void Library::printPatronHistory(const std::string &patronId) const {
  // TODO: Implement this method
}

void Library::printInventory() const {
  // TODO: Implement this method
}
