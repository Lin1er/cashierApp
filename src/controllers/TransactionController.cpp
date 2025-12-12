#include "TransactionController.h"
#include <iostream>

TransactionController::TransactionController(InventoryController *invController)
    : nextTransactionId(1), inventoryController(invController) {}

Transaction TransactionController::createNewTransaction()
{
  return Transaction(nextTransactionId);
}

bool TransactionController::addItemToTransaction(Transaction &transaction, int productId, int quantity)
{
  Product *product = inventoryController->findProductById(productId);

  if (product == nullptr)
  {
    std::cout << "✗ Product not found!\n";
    return false;
  }

  if (quantity <= 0)
  {
    std::cout << "✗ Quantity must be greater than 0!\n";
    return false;
  }

  if (quantity > product->getStock())
  {
    std::cout << "✗ Insufficient stock! Available: " << product->getStock() << "\n";
    return false;
  }

  TransactionItem item(*product, quantity);
  transaction.addItem(item);
  product->reduceStock(quantity);

  std::cout << "✓ Added " << quantity << "x " << product->getName()
            << " to cart (Subtotal: Rp " << std::fixed << std::setprecision(2)
            << item.getSubtotal() << ")\n";

  return true;
}

bool TransactionController::finalizeTransaction(Transaction &transaction, double payment)
{
  if (payment < transaction.getTotal())
  {
    std::cout << "✗ Insufficient payment! Total: Rp " << std::fixed << std::setprecision(2)
              << transaction.getTotal() << "\n";
    return false;
  }

  transaction.setPayment(payment);
  transactions.push_back(transaction);
  nextTransactionId++;

  return true;
}

void TransactionController::displayTransactionHistory() const
{
  if (transactions.empty())
  {
    std::cout << "\n⚠ No transaction history available.\n";
    return;
  }

  std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                    TRANSACTION HISTORY                         ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║ " << std::left << std::setw(5) << "ID"
            << std::setw(22) << "Date/Time"
            << std::setw(15) << "Total"
            << std::setw(10) << "Items" << "     ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";

  for (const auto &t : transactions)
  {
    std::cout << "║ " << std::left << std::setw(5) << t.getId()
              << std::setw(22) << t.getDateTime()
              << "Rp " << std::setw(12) << std::fixed << std::setprecision(2) << t.getTotal()
              << std::setw(10) << t.getItems().size() << "     ║\n";
  }

  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
  std::cout << "Total Transactions: " << transactions.size() << "\n";
}

void TransactionController::displayTransactionById(int id) const
{
  for (const auto &t : transactions)
  {
    if (t.getId() == id)
    {
      t.displayReceipt();
      return;
    }
  }
  std::cout << "Transaction not found!\n";
}

void TransactionController::loadTransactions(const std::vector<Transaction> &loadedTransactions)
{
  transactions = loadedTransactions;
  updateNextTransactionId();
}

std::vector<Transaction> TransactionController::getTransactions() const
{
  return transactions;
}

int TransactionController::getNextTransactionId() const
{
  return nextTransactionId;
}

void TransactionController::updateNextTransactionId()
{
  int maxId = 0;
  for (const auto &t : transactions)
  {
    if (t.getId() > maxId)
    {
      maxId = t.getId();
    }
  }
  nextTransactionId = maxId + 1;
}
