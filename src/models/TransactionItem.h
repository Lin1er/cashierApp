#ifndef TRANSACTION_ITEM_H
#define TRANSACTION_ITEM_H

#include "Product.h"

class TransactionItem
{
private:
  Product product;
  int quantity;
  double subtotal;

public:
  // Constructors
  TransactionItem();
  TransactionItem(const Product &product, int quantity);

  // Getters
  Product getProduct() const;
  int getQuantity() const;
  double getSubtotal() const;

  // Display & File operations
  void display() const;
  std::string toFileFormat() const;
  static TransactionItem fromFileFormat(const std::string &line);
};

#endif
