#ifndef CASHIER_APP_H
#define CASHIER_APP_H

#include "InventoryController.h"
#include "TransactionController.h"
#include "../utils/FileManager.h"
#include "../utils/InputValidator.h"

class CashierApp
{
private:
  InventoryController inventoryController;
  TransactionController transactionController;
  bool running;

public:
  CashierApp();
  void run();

private:
  // Menu & UI
  void displayMainMenu() const;
  void processChoice(int choice);
  void clearScreen() const;
  void pauseScreen() const;

  // Product Management Menus
  void productManagementMenu();
  void addProductMenu();
  void editProductMenu();
  void deleteProductMenu();
  void viewProductsMenu();

  // Transaction Menus
  void newTransactionMenu();
  void viewTransactionHistoryMenu();

  // Data Management
  void loadData();
  void saveData();
  void exitApp();
};

#endif
