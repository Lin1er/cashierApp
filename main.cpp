#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// Class Product - Merepresentasikan produk yang dijual
class Product
{
private:
  int id;
  string name;
  double price;
  int stock;

public:
  Product(int id = 0, string name = "", double price = 0.0, int stock = 0)
      : id(id), name(name), price(price), stock(stock) {}

  // Getters
  int getId() const { return id; }
  string getName() const { return name; }
  double getPrice() const { return price; }
  int getStock() const { return stock; }

  // Setters
  void setName(string n) { name = n; }
  void setPrice(double p) { price = p; }
  void setStock(int s) { stock = s; }
  void reduceStock(int qty) { stock -= qty; }

  void display() const
  {
    cout << left << setw(5) << id
         << setw(20) << name
         << setw(10) << fixed << setprecision(2) << price
         << setw(10) << stock << endl;
  }

  string toFileFormat() const
  {
    return to_string(id) + "|" + name + "|" +
           to_string(price) + "|" + to_string(stock);
  }
};

// Class TransactionItem - Item dalam transaksi
class TransactionItem
{
private:
  Product product;
  int quantity;

public:
  TransactionItem(Product p, int qty) : product(p), quantity(qty) {}

  Product getProduct() const { return product; }
  int getQuantity() const { return quantity; }
  double getSubtotal() const { return product.getPrice() * quantity; }

  void display() const
  {
    cout << left << setw(20) << product.getName()
         << setw(10) << product.getPrice()
         << setw(10) << quantity
         << setw(10) << fixed << setprecision(2) << getSubtotal() << endl;
  }

  string toFileFormat() const
  {
    return to_string(product.getId()) + "|" +
           to_string(quantity) + "|" + to_string(getSubtotal());
  }
};

// Class Transaction - Merepresentasikan transaksi
class Transaction
{
private:
  int transactionId;
  vector<TransactionItem> items;
  double total;
  double payment;
  double change;

public:
  Transaction(int id) : transactionId(id), total(0), payment(0), change(0) {}

  void addItem(const TransactionItem &item)
  {
    items.push_back(item);
    total += item.getSubtotal();
  }

  void setPayment(double p)
  {
    payment = p;
    change = payment - total;
  }

  double getTotal() const { return total; }
  double getChange() const { return change; }
  int getId() const { return transactionId; }

  void displayReceipt() const
  {
    cout << "\n========== RECEIPT ==========\n";
    cout << "Transaction ID: " << transactionId << endl;
    cout << "-----------------------------\n";
    cout << left << setw(20) << "Product"
         << setw(10) << "Price"
         << setw(10) << "Qty"
         << setw(10) << "Subtotal" << endl;
    cout << "-----------------------------\n";

    for (const auto &item : items)
    {
      item.display();
    }

    cout << "-----------------------------\n";
    cout << "Total: Rp " << fixed << setprecision(2) << total << endl;
    cout << "Payment: Rp " << payment << endl;
    cout << "Change: Rp " << change << endl;
    cout << "=============================\n";
  }

  string toFileFormat() const
  {
    string result = "TRANSACTION|" + to_string(transactionId) + "|" +
                    to_string(total) + "\n";
    for (const auto &item : items)
    {
      result += "ITEM|" + item.toFileFormat() + "\n";
    }
    return result;
  }
};

// Class Inventory - Mengelola produk
class Inventory
{
private:
  vector<Product> products;
  int nextId;

public:
  Inventory() : nextId(1) {}

  void addProduct(string name, double price, int stock)
  {
    Product p(nextId++, name, price, stock);
    products.push_back(p);
    cout << "Product added successfully!\n";
  }

  void displayAllProducts() const
  {
    if (products.empty())
    {
      cout << "No products available.\n";
      return;
    }

    cout << "\n===== PRODUCT LIST =====\n";
    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Price"
         << setw(10) << "Stock" << endl;
    cout << "----------------------------------------------\n";

    for (const auto &p : products)
    {
      p.display();
    }
    cout << "========================\n";
  }

  Product *findProductById(int id)
  {
    for (auto &p : products)
    {
      if (p.getId() == id)
      {
        return &p;
      }
    }
    return nullptr;
  }

  bool editProduct(int id, string name, double price, int stock)
  {
    Product *p = findProductById(id);
    if (p != nullptr)
    {
      p->setName(name);
      p->setPrice(price);
      p->setStock(stock);
      cout << "Product updated successfully!\n";
      return true;
    }
    cout << "Product not found!\n";
    return false;
  }

  bool deleteProduct(int id)
  {
    for (auto it = products.begin(); it != products.end(); ++it)
    {
      if (it->getId() == id)
      {
        products.erase(it);
        cout << "Product deleted successfully!\n";
        return true;
      }
    }
    cout << "Product not found!\n";
    return false;
  }

  void saveToFile(const string &filename) const
  {
    ofstream file(filename);
    if (!file.is_open())
    {
      cout << "Error opening file for writing!\n";
      return;
    }

    for (const auto &p : products)
    {
      file << p.toFileFormat() << endl;
    }

    file.close();
    cout << "Products saved to " << filename << endl;
  }

  void loadFromFile(const string &filename)
  {
    ifstream file(filename);
    if (!file.is_open())
    {
      cout << "Input file not found. Starting with empty inventory.\n";
      return;
    }

    products.clear();
    string line;
    int maxId = 0;

    while (getline(file, line))
    {
      size_t pos1 = line.find('|');
      size_t pos2 = line.find('|', pos1 + 1);
      size_t pos3 = line.find('|', pos2 + 1);

      if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos)
      {
        int id = stoi(line.substr(0, pos1));
        string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        double price = stod(line.substr(pos2 + 1, pos3 - pos2 - 1));
        int stock = stoi(line.substr(pos3 + 1));

        products.push_back(Product(id, name, price, stock));
        if (id > maxId)
          maxId = id;
      }
    }

    nextId = maxId + 1;
    file.close();
    cout << "Products loaded from " << filename << endl;
  }
};

// Class CashierApp - Aplikasi utama
class CashierApp
{
private:
  Inventory inventory;
  vector<Transaction> transactions;
  int nextTransactionId;

public:
  CashierApp() : nextTransactionId(1) {}

  void run()
  {
    inventory.loadFromFile("input.txt");

    int choice;
    do
    {
      displayMenu();
      cout << "Enter choice: ";
      cin >> choice;

      if (cin.fail())
      {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number.\n";
        continue;
      }

      processChoice(choice);
    } while (choice != 0);
  }

private:
  void displayMenu() const
  {
    cout << "\n===== CASHIER APP MENU =====\n";
    cout << "1. Add Product\n";
    cout << "2. Edit Product\n";
    cout << "3. Delete Product\n";
    cout << "4. Display All Products\n";
    cout << "5. New Transaction\n";
    cout << "6. Save Data\n";
    cout << "0. Exit\n";
    cout << "============================\n";
  }

  void processChoice(int choice)
  {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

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
      inventory.displayAllProducts();
      break;
    case 5:
      newTransactionMenu();
      break;
    case 6:
      saveData();
      break;
    case 0:
      saveData();
      cout << "Thank you for using Cashier App!\n";
      break;
    default:
      cout << "Invalid choice!\n";
    }
  }

  void addProductMenu()
  {
    string name;
    double price;
    int stock;

    cout << "Enter product name: ";
    getline(cin, name);
    cout << "Enter price: ";
    cin >> price;
    cout << "Enter stock: ";
    cin >> stock;

    inventory.addProduct(name, price, stock);
  }

  void editProductMenu()
  {
    int id;
    string name;
    double price;
    int stock;

    inventory.displayAllProducts();
    cout << "Enter product ID to edit: ";
    cin >> id;
    cin.ignore();

    cout << "Enter new product name: ";
    getline(cin, name);
    cout << "Enter new price: ";
    cin >> price;
    cout << "Enter new stock: ";
    cin >> stock;

    inventory.editProduct(id, name, price, stock);
  }

  void deleteProductMenu()
  {
    int id;
    inventory.displayAllProducts();
    cout << "Enter product ID to delete: ";
    cin >> id;
    inventory.deleteProduct(id);
  }

  void newTransactionMenu()
  {
    Transaction transaction(nextTransactionId++);
    char addMore;

    do
    {
      inventory.displayAllProducts();
      int productId, quantity;

      cout << "Enter product ID: ";
      cin >> productId;

      Product *product = inventory.findProductById(productId);
      if (product == nullptr)
      {
        cout << "Product not found!\n";
        continue;
      }

      cout << "Enter quantity: ";
      cin >> quantity;

      if (quantity > product->getStock())
      {
        cout << "Insufficient stock!\n";
        continue;
      }

      product->reduceStock(quantity);
      transaction.addItem(TransactionItem(*product, quantity));

      cout << "Add more items? (y/n): ";
      cin >> addMore;
    } while (addMore == 'y' || addMore == 'Y');

    double payment;
    cout << "Total: Rp " << fixed << setprecision(2) << transaction.getTotal() << endl;
    cout << "Enter payment: Rp ";
    cin >> payment;

    if (payment < transaction.getTotal())
    {
      cout << "Insufficient payment!\n";
      return;
    }

    transaction.setPayment(payment);
    transaction.displayReceipt();
    transactions.push_back(transaction);

    saveTransactions();
  }

  void saveData()
  {
    inventory.saveToFile("output.txt");
    saveTransactions();
  }

  void saveTransactions()
  {
    ofstream file("transactions.txt", ios::app);
    if (file.is_open())
    {
      if (!transactions.empty())
      {
        file << transactions.back().toFileFormat();
      }
      file.close();
    }
  }
};

// Main function
int main()
{
  CashierApp app;
  app.run();
  return 0;
}
