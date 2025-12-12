#include "InventoryController.h"
#include <iostream>
#include <algorithm>

InventoryController::InventoryController() : nextId(1)
{
  // inisialisasi nextId = 1
}

void InventoryController::addProduct(const std::string &name, double price, int stock)
{
  // buat product baru dengan ID otomatis
  Product p(nextId, name, price, stock);
  nextId++; // increment ID untuk product selanjutnya
  products.push_back(p);
  std::cout << "✓ Product added successfully! (ID: " << p.getId() << ")\n";
}

bool InventoryController::editProduct(int id, const std::string &name, double price, int stock)
{
  // cari product berdasarkan ID
  Product *p = findProductById(id);
  if (p != nullptr)
  {
    // update data product
    p->setName(name);
    p->setPrice(price);
    p->setStock(stock);
    std::cout << "✓ Product updated successfully!\n";
    return true;
  }
  std::cout << "✗ Product not found!\n";
  return false;
}

bool InventoryController::deleteProduct(int id)
{
  // loop untuk cari dan hapus product
  for (auto it = products.begin(); it != products.end(); ++it)
  {
    if (it->getId() == id)
    {
      std::cout << "✓ Product '" << it->getName() << "' deleted successfully!\n";
      products.erase(it);
      return true;
    }
  }
  std::cout << "✗ Product not found!\n";
  return false;
}

Product *InventoryController::findProductById(int id)
{
  // cari product dengan ID tertentu
  for (int i = 0; i < products.size(); i++)
  {
    if (products[i].getId() == id)
    {
      return &products[i];
    }
  }
  return nullptr; // tidak ketemu
}

void InventoryController::displayAllProducts() const
{
  if (products.empty())
  {
    std::cout << "\n⚠ No products available in inventory.\n";
    return;
  }

  // header
  std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                      PRODUCT INVENTORY                         ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║ " << std::left << std::setw(4) << "ID"
            << std::setw(24) << "Name"
            << std::setw(14) << "Price"
            << std::setw(10) << "Stock" << "    ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";

  // display semua product
  for (int i = 0; i < products.size(); i++)
  {
    std::cout << "║ ";
    products[i].display();
  }

  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
  std::cout << "Total Products: " << products.size() << "\n";
}

void InventoryController::displayProductDetails(int id) const
{
  const Product *p = const_cast<InventoryController *>(this)->findProductById(id);
  if (p != nullptr)
  {
    std::cout << "\n=== Product Details ===\n";
    std::cout << "ID: " << p->getId() << "\n";
    std::cout << "Name: " << p->getName() << "\n";
    std::cout << "Price: Rp " << std::fixed << std::setprecision(2) << p->getPrice() << "\n";
    std::cout << "Stock: " << p->getStock() << "\n";
  }
  else
  {
    std::cout << "Product not found!\n";
  }
}

void InventoryController::loadProducts(const std::vector<Product> &loadedProducts)
{
  products = loadedProducts;
  updateNextId();
}

std::vector<Product> InventoryController::getProducts() const
{
  return products;
}

int InventoryController::getProductCount() const
{
  return products.size();
}

bool InventoryController::isEmpty() const
{
  return products.empty();
}

void InventoryController::updateNextId()
{
  int maxId = 0;
  for (const auto &p : products)
  {
    if (p.getId() > maxId)
    {
      maxId = p.getId();
    }
  }
  nextId = maxId + 1;
}
