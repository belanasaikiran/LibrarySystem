// LibraryItem.h
#pragma once
#include <memory>
#include <string>
#include "LibraryExceptions.h"
// LibraryItem - abstract
// - Book
// - Magazine
// - DVD

class LibraryItem {
private:
  std::string title_;
  std::string id_;
  bool available_;

protected:
  // Protected members for derived classes
  double dailyFine_;
  int maxLoanDays_;

public:
  LibraryItem(std::string title, std::string Id)
      : title_(title), id_(Id), available_(true), dailyFine_(0.0),
        maxLoanDays_(0) {}
  // Virtual destructor
  virtual ~LibraryItem() = default;

  // Gettters and setters
  std::string getTitle() const { return title_; }
  std::string getId() const { return id_; }
  bool isAvailable() const { return available_; }
  void setAvailable(bool available) { available_ = available; }
  int getMaxLoanDays() const { return maxLoanDays_; }

  // Pure Virtual functions
  virtual std::string getItemType() const = 0;
  virtual double calculateFine(int daysOverdue) const = 0;
  virtual std::string getDetails() const = 0;

  // Common Functionality
  void checkOut() ;
  void returnItem() { available_ = true; }
};

class Book : public LibraryItem {
private:
  std::string author_;
  std::string isbn_;
  std::string genre_;

public:
  // Constructor
  Book(std::string &id, std::string &title, std::string &author,
       std::string &isbn, std::string &genre)
      : LibraryItem(std::move(title), std::move(id)),
        author_(std::move(author)), genre_(std::move(genre)),
        isbn_(std::move(isbn)) {
    dailyFine_ = 1.0;
    maxLoanDays_ = 14;
  }

  // Getters
  std::string getAuthor() const { return author_; }
  std::string getIsbn() const { return isbn_; }
  std::string getGenre() const { return genre_; }

  // pure virtual methods - implementation
  std::string getItemType() const override { return "Book"; }
  double calculateFine(int daysOverdue) const override ;
  std::string getDetails() const override;
};
