#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include "../models/Product.h"
#include "../models/Transaction.h"

class FileManager
{
private:
  static const std::string DATABASE_DIR;
  static const std::string ITEMS_FILE;
  static const std::string TRANSACTION_HISTORY_FILE;

public:
  // Product file operations
  static std::vector<Product> loadProducts();
  static bool saveProducts(const std::vector<Product> &products);

  // Transaction file operations
  static std::vector<Transaction> loadTransactions();
  static bool saveTransaction(const Transaction &transaction);

  // Utility
  static bool fileExists(const std::string &filename);
  static void createDatabaseDir();
};

#endif
