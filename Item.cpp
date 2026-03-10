#include "Item.h"

void LibraryItem::checkOut() {
  if (!available_)
    throw LibraryException("Item is not available for checkout");
  available_ = false;
}

double Book::calculateFine(int daysOverdue) const {
  // TODO: Implement this method
  return daysOverdue * dailyFine_;
}

std::string Book::getDetails() const{
  // TODO: Implement this method
  std::string details = "";
  details += "==== Book: " + getTitle() + " - Author: " + author_ + " ===\n";
  details += "- Genre: " + genre_ + ", isbn: " + isbn_ +
             "\n- Maximum Loan Available: " + std::to_string(maxLoanDays_) +
             " Late Fee: " + std::to_string(dailyFine_) + "/day";
  return details;
}
