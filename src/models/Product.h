#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iomanip>
#include <iostream>

class Product
{
private:
  int id;
  std::string name;
  double price;
  int stock;

public:
  // Constructors
  Product();
  Product(int id, std::string name, double price, int stock);

  // Getters
  int getId() const;
  std::string getName() const;
  double getPrice() const;
  int getStock() const;

  // Setters
  void setId(int id);
  void setName(const std::string &name);
  void setPrice(double price);
  void setStock(int stock);
  void reduceStock(int quantity);
  void addStock(int quantity);

  // Display & File operations
  void display() const;
  std::string toFileFormat() const;
  static Product fromFileFormat(const std::string &line);
};

#endif
