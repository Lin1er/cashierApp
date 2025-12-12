# Aplikasi Kasir (Cashier App)

Tugas mata kuliah Pemrograman Dasar.

## Deskripsi

Aplikasi kasir sederhana yang dibuat menggunakan C++ dengan konsep OOP. Aplikasi ini bisa digunakan untuk mengelola produk dan melakukan transaksi penjualan.
Untuk saat ini tidak ada integrasi dengan pembayaran tingkat lanjut.

## Fitur

- Tambah, edit, dan hapus produk
- Melakukan transaksi penjualan
- Otomatis mengurangi stok
- Menyimpan data produk dan riwayat transaksi ke file
- Tampilkan riwayat transaksi

## Cara Compile & Run

### Linux/Mac

```bash
make
./bin/cashierApp
```

Atau langsung:

```bash
make run
```

### Windows (MinGW/MSYS2)

```bash
g++ -std=c++11 -I./src src/main.cpp src/models/*.cpp src/controllers/*.cpp src/utils/*.cpp -o cashierApp.exe
cashierApp.exe
```

Atau pakai Makefile (jika sudah install make):

```bash
make
bin\cashierApp.exe
```

## Struktur Project

```
cashierApp-0.1/
├── src/
│   ├── main.cpp
│   ├── models/          # Class untuk data (Product, Transaction, dll)
│   ├── controllers/     # Logic aplikasi (Inventory, Transaction)
│   └── utils/           # Helper functions (File, Input Validator)
├── database/
│   ├── items.txt                    # Data produk
│   └── transaction_histories.txt    # Riwayat transaksi
├── UMLDiagram/          # Diagram UML (Class, Use Case, dll)
└── Makefile             # Build script
```

## Class Diagram (Overview)

```
Product
  - id, name, price, stock
  - getter/setter methods

TransactionItem
  - product, quantity, subtotal

Transaction
  - items[], total, payment, change
  - addItem(), displayReceipt()

InventoryController
  - products[]
  - addProduct(), editProduct(), deleteProduct()

TransactionController
  - transactions[]
  - createTransaction(), finalizeTransaction()

CashierApp
  - Main controller
  - Menu dan UI
```

## Konsep OOP yang Dipakai

1. **Encapsulation** - Data private, akses pakai getter/setter
2. **Composition** - Transaction punya banyak TransactionItem
3. **Modularity** - Setiap class punya tanggung jawab sendiri
4. **Separation of Concerns** - Models, Controllers, Utils terpisah

## Format Database

### items.txt

```
1|Buku Tulis|5000.00|100
2|Pensil 2B|2000.00|50
```

Format: `id|name|price|stock`

### transaction_histories.txt

```
TRANSACTION|1|15000.00|20000.00|5000.00|12/12/2025 14:30:25
ITEM|1|Buku Tulis|5000.00|2|10000.00
ITEM|2|Pensil 2B|2000.00|1|2000.00
END
```

## Requirements

- C++ Compiler (g++, MinGW, atau MSVC)
- Support C++11 atau lebih baru
- Make (optional, untuk Linux/Mac)

## Troubleshooting

**Error saat compile di Windows:**

- Pastikan MinGW atau MSYS2 sudah terinstall
- Tambahkan g++ ke PATH
- Atau compile manual dengan command di atas

**Database tidak ter-load:**

- Folder `database/` akan dibuat otomatis
- File `items.txt` akan dibuat saat pertama kali save

**Clear screen tidak work:**

- Linux/Mac: Menggunakan `clear`
- Windows: Menggunakan `cls`
- Sudah di-handle otomatis dengan preprocessor

## Pengembangan Selanjutnya (kalo mau di kembangin >_<)

- [ ] Fitur search produk
- [ ] Export laporan ke CSV
- [ ] GUI (mungkin pakai Qt)
- [ ] Database integration (SQLite)
- [ ] Multi-user support

## Credits

Dibuat untuk memenuhi tugas mata kuliah Pemrograman Dasar.
