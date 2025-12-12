#include "TransactionItem.h"
#include <sstream>

TransactionItem::TransactionItem() : quantity(0), subtotal(0.0) {}

TransactionItem::TransactionItem(const Product &product, int quantity)
    : product(product), quantity(quantity)
{
  subtotal = product.getPrice() * quantity;
}

Product TransactionItem::getProduct() const { return product; }
int TransactionItem::getQuantity() const { return quantity; }
double TransactionItem::getSubtotal() const { return subtotal; }

void TransactionItem::display() const
{
  std::cout << std::left << std::setw(25) << product.getName()
            << "Rp " << std::setw(12) << std::fixed << std::setprecision(2) << product.getPrice()
            << std::setw(8) << quantity
            << "Rp " << std::setw(12) << subtotal << std::endl;
}

std::string TransactionItem::toFileFormat() const
{
  return std::to_string(product.getId()) + "|" +
         product.getName() + "|" +
         std::to_string(product.getPrice()) + "|" +
         std::to_string(quantity) + "|" +
         std::to_string(subtotal);
}

TransactionItem TransactionItem::fromFileFormat(const std::string &line)
{
  std::stringstream ss(line);
  std::string idStr, name, priceStr, qtyStr, subtotalStr;

  std::getline(ss, idStr, '|');
  std::getline(ss, name, '|');
  std::getline(ss, priceStr, '|');
  std::getline(ss, qtyStr, '|');
  std::getline(ss, subtotalStr, '|');

  int id = std::stoi(idStr);
  double price = std::stod(priceStr);
  int qty = std::stoi(qtyStr);

  Product p(id, name, price, 0); // Stock tidak perlu untuk history
  return TransactionItem(p, qty);
}
