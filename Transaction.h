// Transaction.h
#pragma once
#include "Item.h"
#include "Patron.h"
#include <chrono>
#include <ctime>
#include <iomanip>

class Transaction {
private:
  std::string transactionId_;
  std::chrono::system_clock::time_point timestamp_;

public:
  Transaction();
  virtual ~Transaction() = default;
  std::string getTransactionId() const { return transactionId_; }
  std::chrono::system_clock::time_point getTimestamp() const {
    return timestamp_;
  }
  std::string getFormattedTimeStamp() const;
  virtual std::string getTransactionType() const = 0;
  virtual std::string getDetails() const = 0;
};

class Checkout : public Transaction {
private:
  std::shared_ptr<LibraryItem> item_;
  std::shared_ptr<LibraryPatron> patron_;
  std::chrono::system_clock::time_point dueDate_;

  public:
    Checkout(std::shared_ptr<LibraryItem> item,
             std::shared_ptr<LibraryPatron> patron);
    std::string getTransactionType() const override { return "Checkout"; }
    std::string getDetails() const override;
    std::shared_ptr<LibraryItem> getItem() const { return item_; }
    std::shared_ptr<LibraryPatron> getPatron() const { return patron_; }
    std::chrono::system_clock::time_point getDueDate() const { return dueDate_; }
    std::string getFormattedDueDate() const;
    bool isOverdue() const;
    double calculateFine() const;
  };

  class Return : public Transaction{};
