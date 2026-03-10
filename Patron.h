#pragma once
#include "LibraryExceptions.h"
#include <string>
// LibraryPatron
// - Student
// - Faculty
// - General Public

class LibraryPatron {
private:
  std::string name_;
  std::string id_;
  std::string contactInfo_;
  bool active_;

protected:
  int maxBorrowItems_; // max number of items a patron can barrow
  int borrows_;

public:
  LibraryPatron(std::string id, std::string name, std::string contactInfo)
      : name_(std::move(name)), id_(std::move(id)),
        contactInfo_(std::move(contactInfo)), active_(true), maxBorrowItems_(0),
        borrows_(0) {}
  virtual ~LibraryPatron() = default;

  // Getters
  std::string getId() const { return id_; }
  std::string getName() const { return name_; }
  std::string getContactInfo() const { return contactInfo_; }
  bool isActive() const { return active_; }
  int getMaxBorrowItems() const { return maxBorrowItems_; }
  int getBorrows() const { return borrows_; }

  // Setters
  void setActive(bool active) { active_ = active; }
  void setContactInfo(const std::string &contactInfo) {
    contactInfo_ = contactInfo;
  }
  void borrowItem();
  void returnItem();
  bool canBorrow();

  // pure virtual methods
  virtual std::string getPatronType() const = 0;
  virtual int getLoanExtensionDays() const = 0;

  // common functionality
  void deactivate() { active_ = false; }
  void activate() { active_ = true; }
};

class Student : public LibraryPatron {
private:
  std::string studentId_;
  std::string major_;

public:
  Student(std::string id, std::string name, std::string contactInfo,
          std::string studentId, std::string major)
      : LibraryPatron(std::move(id), std::move(name), std::move(contactInfo)),
        studentId_(std::move(studentId)), major_(std::move(major)) {
    maxBorrowItems_ = 4;
  }

  // Getters
  std::string getStudentId() const { return studentId_; }
  std::string getMajor() const { return major_; }

  // Implement pure virtual methods
  std::string getPatronType() const override {
    // TODO: Implement this method
    return "Student";
  }

  int getLoanExtensionDays() const override {
    // TODO: Implement this method
    return 0;
  }
};

class Faculty : public LibraryPatron {
private:
  std::string employeeId_;
  std::string department_;

public:
  Faculty(std::string id, std::string name, std::string contact,
          std::string employeeId, std::string department)
      : LibraryPatron(std::move(id), std::move(name), std::move(contact)),
        employeeId_(employeeId), department_(department) {
    maxBorrowItems_ = 12;
  }

  // Getters
  std::string getFacultyId() const { return employeeId_; }
  std::string getMajor() const { return department_; }

  // Implemente pure virtual methods
  std::string getPatronType() const override { return "Faculty"; }
  int getLoanExtensionDays() const override { return 0; }
};

class GeneralPublic : public LibraryPatron {
private:
  std::string email_;
  std::string drivingLicense_;

public:
  GeneralPublic(std::string id, std::string name, std::string contact,
                std::string email, std::string drivingLicense)
      : LibraryPatron(std::move(id), std::move(name), std::move(contact)),
        email_(email), drivingLicense_(drivingLicense) {
    maxBorrowItems_ = 2;
  }

  // Getters
  std::string getEmail() const { return email_; }
  std::string getDrivingLicense() const { return drivingLicense_; }

  // Implemente pure virtual methods
  std::string getPatronType() const override { return "General Public"; }
  int getLoanExtensionDays() const override { return 0; }
};
