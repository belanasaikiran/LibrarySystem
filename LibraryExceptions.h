// LibraryExceptions.h
#pragma once
#include <stdexcept>
#include <string>

class LibraryException : public std::runtime_error {
public:
  LibraryException(const std::string &message) : std::runtime_error(message) {}
};
class ItemNotFoundException : public LibraryException {
public:
  ItemNotFoundException(const std::string &id)
      : LibraryException("Item not found: " + id) {}
};
class PatronNotFoundException : public LibraryException {
public:
  PatronNotFoundException(const std::string &id)
      : LibraryException("Patron not found: " + id) {}
};
class CheckoutException : public LibraryException {
public:
  CheckoutException(const std::string &message)
      : LibraryException("Checkout error: " + message) {}
};
