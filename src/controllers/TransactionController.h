#ifndef TRANSACTION_CONTROLLER_H
#define TRANSACTION_CONTROLLER_H

#include "../models/Transaction.h"
#include "InventoryController.h"
#include <vector>

class TransactionController
{
private:
  std::vector<Transaction> transactions;
  int nextTransactionId;
  InventoryController *inventoryController;

public:
  TransactionController(InventoryController *invController);

  // Transaction operations
  Transaction createNewTransaction();
  bool addItemToTransaction(Transaction &transaction, int productId, int quantity);
  bool finalizeTransaction(Transaction &transaction, double payment);

  // History operations
  void displayTransactionHistory() const;
  void displayTransactionById(int id) const;
  void loadTransactions(const std::vector<Transaction> &loadedTransactions);

  // Getters
  std::vector<Transaction> getTransactions() const;
  int getNextTransactionId() const;

private:
  void updateNextTransactionId();
};

#endif
