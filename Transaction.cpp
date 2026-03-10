#include "Transaction.h"

Transaction::Transaction() : timestamp_(std::chrono::system_clock::now()) {
  auto time_t_now = std::chrono::system_clock::to_time_t(timestamp_);
  std::stringstream ss;
  ss << "TXN" << time_t_now;
  transactionId_ = ss.str();
}

// Format timestamp as string
std::string Transaction::getFormattedTimeStamp() const {
  auto time_t_now = std::chrono::system_clock::to_time_t(timestamp_);
  std::stringstream ss;
  ss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S");
  return ss.str();
};

Checkout::Checkout(std::shared_ptr<LibraryItem> item,
                   std::shared_ptr<LibraryPatron> patron)
    : item_(item), patron_(patron) {
  // TODO: Implement checkout logic
  // - Check if item is available
  // - Check if patron is active and can borrow more items
  // - Update item status
  // - Calculate due date
  if (!patron_->isActive())
    throw LibraryException("Patron is not active");
  if (!patron_->canBorrow())
    throw LibraryException("Patron has reached max borrows");
  if (!item_->isAvailable())
    throw LibraryException("item is not available for checkout");

  patron_->borrowItem();
  item->checkOut();
  dueDate_ = std::chrono::system_clock::now() +
             std::chrono::hours(item->getMaxLoanDays() * 24);
}

// Format due date as string
std::string Checkout::getFormattedDueDate() const {
  auto time_t_due = std::chrono::system_clock::to_time_t(dueDate_);
  std::stringstream ss;
  ss << std::put_time(std::localtime(&time_t_due), "%Y-%m-%d");
  return ss.str();
}

// Check if item is over due
bool Checkout::isOverdue() const {
  auto time_t_now = std::chrono::system_clock::now();
  if (time_t_now > dueDate_)
    return true;
  return false;
}

// Calculate overdue fine
double Checkout::calculateFine() const {
  // TODO: Implement this method
  if (isOverdue()) {
    auto time_t_now = std::chrono::system_clock::now();
    auto diff = time_t_now - dueDate_;
    auto days =
        std::chrono::duration_cast<std::chrono::hours>(diff).count() % 24;
    return item_->calculateFine(days);
  }
  return 0.0;
}

std::string Checkout::getDetails() const override {
  //   // TODO: Implement this method
  return "TODO:";
};
