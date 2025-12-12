#include "Transaction.h"
#include <sstream>
#include <iomanip>

Transaction::Transaction() : transactionId(0), total(0.0), payment(0.0), change(0.0)
{
  dateTime = getCurrentDateTime();
}

Transaction::Transaction(int id) : transactionId(id), total(0.0), payment(0.0), change(0.0)
{
  dateTime = getCurrentDateTime();
}

// getter functions
int Transaction::getId() const { return transactionId; }
double Transaction::getTotal() const { return total; }
double Transaction::getPayment() const { return payment; }
double Transaction::getChange() const { return change; }
std::string Transaction::getDateTime() const { return dateTime; }
std::vector<TransactionItem> Transaction::getItems() const { return items; }

void Transaction::addItem(const TransactionItem &item)
{
  items.push_back(item);
  calculateTotal(); // update total
}

void Transaction::setPayment(double payment)
{
  this->payment = payment;
  this->change = payment - total; // hitung kembalian
}

void Transaction::calculateTotal()
{
  total = 0;
  // loop semua item dan jumlahkan subtotal
  for (int i = 0; i < items.size(); i++)
  {
    total += items[i].getSubtotal();
  }
}

void Transaction::displayReceipt() const
{
  // tampilkan struk transaksi
  std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
  std::cout << "║                        RECEIPT / STRUK                         ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║ Transaction ID: " << std::left << std::setw(44) << transactionId << "║\n";
  std::cout << "║ Date/Time: " << std::setw(49) << dateTime << "║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║ " << std::left << std::setw(24) << "Product"
            << std::setw(14) << "Price"
            << std::setw(7) << "Qty"
            << std::setw(14) << "Subtotal" << " ║\n";
  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";

  // tampilkan semua item
  for (int i = 0; i < items.size(); i++)
  {
    std::cout << "║ ";
    items[i].display();
  }

  std::cout << "╠════════════════════════════════════════════════════════════════╣\n";
  std::cout << "║ " << std::right << std::setw(45) << "Total: Rp "
            << std::left << std::setw(13) << std::fixed << std::setprecision(2) << total << "║\n";
  std::cout << "║ " << std::right << std::setw(45) << "Payment: Rp "
            << std::left << std::setw(13) << payment << "║\n";
  std::cout << "║ " << std::right << std::setw(45) << "Change: Rp "
            << std::left << std::setw(13) << change << "║\n";
  std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
}

std::string Transaction::toFileFormat() const
{
  std::stringstream ss;
  ss << "TRANSACTION|" << transactionId << "|"
     << std::fixed << std::setprecision(2) << total << "|"
     << payment << "|" << change << "|" << dateTime << "\n";

  for (const auto &item : items)
  {
    ss << "ITEM|" << item.toFileFormat() << "\n";
  }
  ss << "END\n";

  return ss.str();
}

Transaction Transaction::fromFileFormat(const std::string &headerLine, const std::vector<std::string> &itemLines)
{
  std::stringstream ss(headerLine);
  std::string prefix, idStr, totalStr, paymentStr, changeStr, dateTime;

  std::getline(ss, prefix, '|');
  std::getline(ss, idStr, '|');
  std::getline(ss, totalStr, '|');
  std::getline(ss, paymentStr, '|');
  std::getline(ss, changeStr, '|');
  std::getline(ss, dateTime, '|');

  Transaction t(std::stoi(idStr));
  t.dateTime = dateTime;

  for (const auto &itemLine : itemLines)
  {
    if (itemLine.find("ITEM|") == 0)
    {
      std::string itemData = itemLine.substr(5); // Remove "ITEM|"
      TransactionItem item = TransactionItem::fromFileFormat(itemData);
      t.items.push_back(item);
    }
  }

  t.total = std::stod(totalStr);
  t.payment = std::stod(paymentStr);
  t.change = std::stod(changeStr);

  return t;
}

std::string Transaction::getCurrentDateTime() const
{
  time_t now = time(0);
  tm *ltm = localtime(&now);

  std::stringstream ss;
  ss << std::setfill('0')
     << std::setw(2) << ltm->tm_mday << "/"
     << std::setw(2) << (1 + ltm->tm_mon) << "/"
     << (1900 + ltm->tm_year) << " "
     << std::setw(2) << ltm->tm_hour << ":"
     << std::setw(2) << ltm->tm_min << ":"
     << std::setw(2) << ltm->tm_sec;

  return ss.str();
}
