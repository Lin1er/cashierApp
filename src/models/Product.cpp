#include "Product.h"
#include <sstream>

// default constructor
Product::Product() : id(0), name(""), price(0.0), stock(0)
{
}

Product::Product(int id, std::string name, double price, int stock)
    : id(id), name(name), price(price), stock(stock)
{
  // constructor dengan parameter
}

// getter functions
int Product::getId() const
{
  return id;
}

std::string Product::getName() const
{
  return name;
}

double Product::getPrice() const
{
  return price;
}

int Product::getStock() const
{
  return stock;
}

// setter functions
void Product::setId(int id)
{
  this->id = id;
}

void Product::setName(const std::string &name)
{
  this->name = name;
}

void Product::setPrice(double price)
{
  this->price = price;
}

void Product::setStock(int stock)
{
  this->stock = stock;
}

void Product::reduceStock(int quantity)
{
  stock = stock - quantity; // kurangi stock
}

void Product::addStock(int quantity)
{
  stock = stock + quantity;
}

void Product::display() const
{
  // tampilkan info produk ke console
  std::cout << std::left << std::setw(5) << id
            << std::setw(25) << name
            << "Rp " << std::setw(12) << std::fixed << std::setprecision(2) << price
            << std::setw(10) << stock << std::endl;
}

std::string Product::toFileFormat() const
{
  // format: id|name|price|stock
  std::string result = "";
  result += std::to_string(id);
  result += "|";
  result += name;
  result += "|";
  result += std::to_string(price);
  result += "|";
  result += std::to_string(stock);
  return result;
}

Product Product::fromFileFormat(const std::string &line)
{
  // parse dari string file
  std::stringstream ss(line);
  std::string idStr, name, priceStr, stockStr;

  // split by delimiter '|'
  std::getline(ss, idStr, '|');
  std::getline(ss, name, '|');
  std::getline(ss, priceStr, '|');
  std::getline(ss, stockStr, '|');

  // convert string ke tipe data yang sesuai
  int id = std::stoi(idStr);
  double price = std::stod(priceStr);
  int stock = std::stoi(stockStr);

  return Product(id, name, price, stock);
}
