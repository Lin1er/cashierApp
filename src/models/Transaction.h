#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "TransactionItem.h"
#include <vector>
#include <ctime>

class Transaction
{
private:
  int transactionId;
  std::vector<TransactionItem> items;
  double total;
  double payment;
  double change;
  std::string dateTime;

public:
  // Constructors
  Transaction();
  Transaction(int id);

  // Getters
  int getId() const;
  double getTotal() const;
  double getPayment() const;
  double getChange() const;
  std::string getDateTime() const;
  std::vector<TransactionItem> getItems() const;

  // Operations
  void addItem(const TransactionItem &item);
  void setPayment(double payment);
  void calculateTotal();

  // Display & File operations
  void displayReceipt() const;
  std::string toFileFormat() const;
  static Transaction fromFileFormat(const std::string &headerLine, const std::vector<std::string> &itemLines);

private:
  std::string getCurrentDateTime() const;
};

#endif
