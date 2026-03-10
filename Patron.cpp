#include "Patron.h"

void LibraryPatron::borrowItem() {
  if (borrows_ < maxBorrowItems_) {
    borrows_++;
  } else {
    throw LibraryException("Patron Cannot borrow item. Exceeding max borrows.");
  }
}
void LibraryPatron::returnItem() {
  if (borrows_ > 0) {
    borrows_--;
  } else {
    throw LibraryException(
        "Cannot return item. Since you already returned all books!");
  }
}

bool LibraryPatron::canBorrow() {
  if (borrows_ < maxBorrowItems_)
    return true;
  return false;
}
