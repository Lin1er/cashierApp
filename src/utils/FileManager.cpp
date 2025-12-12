#include "FileManager.h"
#include <fstream>
#include <iostream>

// cross-platform directory creation
#ifdef _WIN32
#include <direct.h>
#define mkdir(dir, mode) _mkdir(dir)
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

// define konstanta
const std::string FileManager::DATABASE_DIR = "database/";
const std::string FileManager::ITEMS_FILE = DATABASE_DIR + "items.txt";
const std::string FileManager::TRANSACTION_HISTORY_FILE = DATABASE_DIR + "transaction_histories.txt";

std::vector<Product> FileManager::loadProducts()
{
  std::vector<Product> products;
  std::ifstream file(ITEMS_FILE);

  if (!file.is_open())
  {
    std::cout << "Info: Items database not found. Starting with empty inventory.\n";
    return products;
  }

  std::string line;
  // baca setiap line dari file
  while (std::getline(file, line))
  {
    if (!line.empty())
    {
      try
      {
        Product p = Product::fromFileFormat(line);
        products.push_back(p);
      }
      catch (const std::exception &e)
      {
        std::cerr << "Error parsing product line: " << line << std::endl;
      }
    }
  }

  file.close();
  std::cout << "✓ Loaded " << products.size() << " products from database.\n";
  return products;
}

bool FileManager::saveProducts(const std::vector<Product> &products)
{
  createDatabaseDir(); // pastikan folder database ada

  std::ofstream file(ITEMS_FILE);
  if (!file.is_open())
  {
    std::cerr << "Error: Cannot open items database for writing!\n";
    return false;
  }

  // write semua product ke file
  for (int i = 0; i < products.size(); i++)
  {
    file << products[i].toFileFormat() << "\n";
  }

  file.close();
  std::cout << "✓ Saved " << products.size() << " products to database.\n";
  return true;
}

std::vector<Transaction> FileManager::loadTransactions()
{
  std::vector<Transaction> transactions;
  std::ifstream file(TRANSACTION_HISTORY_FILE);

  if (!file.is_open())
  {
    std::cout << "Info: Transaction history not found. Starting fresh.\n";
    return transactions;
  }

  std::string line;
  std::string headerLine;
  std::vector<std::string> itemLines;

  while (std::getline(file, line))
  {
    if (line.find("TRANSACTION|") == 0)
    {
      // Save previous transaction if exists
      if (!headerLine.empty())
      {
        try
        {
          Transaction t = Transaction::fromFileFormat(headerLine, itemLines);
          transactions.push_back(t);
        }
        catch (const std::exception &e)
        {
          std::cerr << "Error parsing transaction\n";
        }
        itemLines.clear();
      }
      headerLine = line;
    }
    else if (line.find("ITEM|") == 0)
    {
      itemLines.push_back(line);
    }
    else if (line == "END")
    {
      if (!headerLine.empty())
      {
        try
        {
          Transaction t = Transaction::fromFileFormat(headerLine, itemLines);
          transactions.push_back(t);
        }
        catch (const std::exception &e)
        {
          std::cerr << "Error parsing transaction\n";
        }
        headerLine.clear();
        itemLines.clear();
      }
    }
  }

  file.close();
  std::cout << "✓ Loaded " << transactions.size() << " transactions from history.\n";
  return transactions;
}

bool FileManager::saveTransaction(const Transaction &transaction)
{
  createDatabaseDir();

  std::ofstream file(TRANSACTION_HISTORY_FILE, std::ios::app);
  if (!file.is_open())
  {
    std::cerr << "Error: Cannot open transaction history for writing!\n";
    return false;
  }

  file << transaction.toFileFormat();
  file.close();

  return true;
}

bool FileManager::fileExists(const std::string &filename)
{
  std::ifstream file(filename);
  return file.good();
}

void FileManager::createDatabaseDir()
{
  struct stat st;
  if (stat(DATABASE_DIR.c_str(), &st) != 0)
  {
#ifdef _WIN32
    _mkdir(DATABASE_DIR.c_str());
#else
    mkdir(DATABASE_DIR.c_str(), 0755);
#endif
  }
}
