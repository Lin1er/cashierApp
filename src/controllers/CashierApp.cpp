#include "CashierApp.h"
#include <iostream>
#include <cstdlib>

using namespace std;

CashierApp::CashierApp()
    : transactionController(&inventoryController), running(true)
{
  // constructor
}

void CashierApp::run()
{
  clearScreen();
  // welcome message
  cout << "╔════════════════════════════════════════════════════════════════╗\n";
  cout << "║                 WELCOME TO CASHIER APP v2.0                    ║\n";
  cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

  loadData(); // load data dari file
  pauseScreen();

  // main loop
  while (running)
  {
    clearScreen();
    displayMainMenu();
    int choice = InputValidator::getIntInput("Enter your choice: ", 0, 6);
    processChoice(choice);
  }
}

void CashierApp::displayMainMenu() const
{
  cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
  cout << "║                      MAIN MENU                                 ║\n";
  cout << "╠════════════════════════════════════════════════════════════════╣\n";
  cout << "║  1. Product Management                                         ║\n";
  cout << "║  2. New Transaction                                            ║\n";
  cout << "║  3. View Transaction History                                   ║\n";
  cout << "║  4. View All Products                                          ║\n";
  cout << "║  5. Save Data                                                  ║\n";
  cout << "║  0. Exit                                                       ║\n";
  cout << "╚════════════════════════════════════════════════════════════════╝\n";
}

void CashierApp::processChoice(int choice)
{
  switch (choice)
  {
  case 1:
    productManagementMenu();
    break;
  case 2:
    newTransactionMenu();
    break;
  case 3:
    viewTransactionHistoryMenu();
    break;
  case 4:
    viewProductsMenu();
    break;
  case 5:
    saveData();
    pauseScreen();
    break;
  case 0:
    exitApp();
    break;
  default:
    std::cout << "Invalid choice!\n";
    pauseScreen();
  }
}

void CashierApp::productManagementMenu()
{
  clearScreen();
  std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                   PRODUCT MANAGEMENT                           ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║  1. Add New Product                                            ║\n";
  std::cout << "║  2. Edit Product                                               ║\n";
  std::cout << "║  3. Delete Product                                             ║\n";
  std::cout << "║  4. View All Products                                          ║\n";
  std::cout << "║  0. Back to Main Menu                                          ║\n";
  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";

  int choice = InputValidator::getIntInput("Enter your choice: ", 0, 4);

  switch (choice)
  {
  case 1:
    addProductMenu();
    break;
  case 2:
    editProductMenu();
    break;
  case 3:
    deleteProductMenu();
    break;
  case 4:
    viewProductsMenu();
    break;
  case 0:
    return;
  }
}

void CashierApp::addProductMenu()
{
  clearScreen();
  cout << "=== ADD NEW PRODUCT ===\n\n";

  string name = InputValidator::getStringInput("Product name: ");
  double price = InputValidator::getDoubleInput("Price (Rp): ", 0.0);
  int stock = InputValidator::getIntInput("Initial stock: ", 0);

  // tambah product ke inventory
  inventoryController.addProduct(name, price, stock);
  pauseScreen();
}

void CashierApp::editProductMenu()
{
  clearScreen();
  inventoryController.displayAllProducts();

  if (inventoryController.isEmpty())
  {
    pauseScreen();
    return;
  }

  cout << "\n=== EDIT PRODUCT ===\n";
  int id = InputValidator::getIntInput("Enter product ID to edit (0 to cancel): ", 0);

  if (id == 0)
    return;

  // cari product
  Product *product = inventoryController.findProductById(id);
  if (product == nullptr)
  {
    cout << "Product not found!\n";
    pauseScreen();
    return;
  }

  // tampilkan data lama
  cout << "\nCurrent details:\n";
  cout << "Name: " << product->getName() << "\n";
  cout << "Price: Rp " << product->getPrice() << "\n";
  cout << "Stock: " << product->getStock() << "\n\n";

  // input data baru
  string name = InputValidator::getStringInput("New product name: ");
  double price = InputValidator::getDoubleInput("New price (Rp): ", 0.0);
  int stock = InputValidator::getIntInput("New stock: ", 0);

  inventoryController.editProduct(id, name, price, stock);
  pauseScreen();
}

void CashierApp::deleteProductMenu()
{
  clearScreen();
  inventoryController.displayAllProducts();

  if (inventoryController.isEmpty())
  {
    pauseScreen();
    return;
  }

  std::cout << "\n=== DELETE PRODUCT ===\n";
  int id = InputValidator::getIntInput("Enter product ID to delete (0 to cancel): ", 0);

  if (id == 0)
    return;

  if (InputValidator::getConfirmation("Are you sure you want to delete this product?"))
  {
    inventoryController.deleteProduct(id);
  }
  else
  {
    std::cout << "Deletion cancelled.\n";
  }

  pauseScreen();
}

void CashierApp::viewProductsMenu()
{
  clearScreen();
  inventoryController.displayAllProducts();
  pauseScreen();
}

void CashierApp::newTransactionMenu()
{
  clearScreen();

  if (inventoryController.isEmpty())
  {
    std::cout << "⚠ No products available! Please add products first.\n";
    pauseScreen();
    return;
  }

  Transaction transaction = transactionController.createNewTransaction();
  bool continueShopping = true;

  std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                     NEW TRANSACTION                            ║\n";
  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";

  while (continueShopping)
  {
    inventoryController.displayAllProducts();

    std::cout << "\nCurrent Total: Rp " << std::fixed << std::setprecision(2)
              << transaction.getTotal() << "\n\n";

    int productId = InputValidator::getIntInput("Enter product ID (0 to finish): ", 0);

    if (productId == 0)
    {
      break;
    }

    int quantity = InputValidator::getIntInput("Enter quantity: ", 1);

    if (transactionController.addItemToTransaction(transaction, productId, quantity))
    {
      continueShopping = InputValidator::getConfirmation("\nAdd more items?");
    }
    else
    {
      pauseScreen();
      clearScreen();
    }
  }

  if (transaction.getItems().empty())
  {
    std::cout << "No items in cart. Transaction cancelled.\n";
    pauseScreen();
    return;
  }

  std::cout << "\n=== PAYMENT ===\n";
  std::cout << "Total: Rp " << std::fixed << std::setprecision(2) << transaction.getTotal() << "\n";
  double payment = InputValidator::getDoubleInput("Enter payment amount (Rp): ", transaction.getTotal());

  if (transactionController.finalizeTransaction(transaction, payment))
  {
    clearScreen();
    transaction.displayReceipt();
    FileManager::saveTransaction(transaction);
    std::cout << "\n✓ Transaction completed successfully!\n";
  }

  pauseScreen();
}

void CashierApp::viewTransactionHistoryMenu()
{
  clearScreen();
  transactionController.displayTransactionHistory();

  if (transactionController.getTransactions().empty())
  {
    pauseScreen();
    return;
  }

  if (InputValidator::getConfirmation("\nView specific transaction details?"))
  {
    int id = InputValidator::getIntInput("Enter transaction ID: ", 1);
    clearScreen();
    transactionController.displayTransactionById(id);
  }

  pauseScreen();
}

void CashierApp::loadData()
{
  std::cout << "\nLoading data from database...\n";

  std::vector<Product> products = FileManager::loadProducts();
  inventoryController.loadProducts(products);

  std::vector<Transaction> transactions = FileManager::loadTransactions();
  transactionController.loadTransactions(transactions);

  std::cout << "\n✓ Data loaded successfully!\n";
}

void CashierApp::saveData()
{
  std::cout << "\nSaving data to database...\n";

  FileManager::saveProducts(inventoryController.getProducts());

  std::cout << "✓ All data saved successfully!\n";
}

void CashierApp::exitApp()
{
  clearScreen();
  std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                    EXITING APPLICATION                         ║\n";
  std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

  if (InputValidator::getConfirmation("Save data before exit?"))
  {
    saveData();
  }

  std::cout << "\n";
  std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║          Thank you for using Cashier App v2.0!                ║\n";
  std::cout << "║                    See you again!                              ║\n";
  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";

  running = false;
}

void CashierApp::clearScreen() const
{
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void CashierApp::pauseScreen() const
{
  std::cout << "\nPress Enter to continue...";
  std::cin.get();
}
