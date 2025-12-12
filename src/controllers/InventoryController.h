#ifndef INVENTORY_CONTROLLER_H
#define INVENTORY_CONTROLLER_H

#include "../models/Product.h"
#include <vector>

class InventoryController
{
private:
  std::vector<Product> products;
  int nextId;

public:
  InventoryController();

  // CRUD operations
  void addProduct(const std::string &name, double price, int stock);
  bool editProduct(int id, const std::string &name, double price, int stock);
  bool deleteProduct(int id);
  Product *findProductById(int id);

  // Display
  void displayAllProducts() const;
  void displayProductDetails(int id) const;

  // Data management
  void loadProducts(const std::vector<Product> &loadedProducts);
  std::vector<Product> getProducts() const;

  // Utility
  int getProductCount() const;
  bool isEmpty() const;

private:
  void updateNextId();
};

#endif
