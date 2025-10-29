#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Product {
    int productID;
    string name;
    int stock;
    SlotState state;
};

int hashFunction(int key) {
    return key % SIZE;
}

void initTable(Product table[]) {
    for (int i = 0; i < SIZE; ++i) {
        table[i].state = EMPTY;
    }
}

bool insert(Product table[], int id, string name, int stock) {
    int idx = hashFunction(id);

    for (int i = 0; i < SIZE; ++i) {
        int pos = (idx + i) % SIZE;
        if (table[pos].state == EMPTY || table[pos].state == DELETED) {
            table[pos].productID = id;
            table[pos].name = name;
            table[pos].stock = stock;
            table[pos].state = OCCUPIED;
            return true;
        }
    }
    return false; // penuh
}

Product* search(Product table[], int id) {
    int idx = hashFunction(id);

    for (int i = 0; i < SIZE; ++i) {
        int pos = (idx + i) % SIZE;
        if (table[pos].state == EMPTY)
            return nullptr;
        if (table[pos].state == OCCUPIED && table[pos].productID == id)
            return &table[pos];
    }
    return nullptr;
}

bool removeProduct(Product table[], int id) {
    Product* p = search(table, id);
    if (p == nullptr) return false;
    p->state = DELETED;
    return true;
}

void display(Product table[]) {
    cout << "\nData Stok Produk (Hash Table dengan Linear Probing):\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ": ";
        if (table[i].state == EMPTY) cout << "EMPTY\n";
        else if (table[i].state == DELETED) cout << "DELETED\n";
        else cout << "(" << table[i].productID << ", " << table[i].name 
                  << ", stok: " << table[i].stock << ")\n";
    }
}

int main() {
    Product table[SIZE];
    initTable(table);

    // Simulasi penyimpanan stok toko
    insert(table, 101, "Roti Coklat", 25);
    insert(table, 111, "Roti Keju", 18);
    insert(table, 121, "Roti Pisang", 30);
    insert(table, 102, "Air Mineral", 40);

    display(table);

    // Pencarian produk
    Product* found = search(table, 111);
    if (found)
        cout << "\nProduk ditemukan: " << found->name 
             << ", stok = " << found->stock << endl;
    else
        cout << "\nProduk tidak ditemukan.\n";

    // Hapus produk
    removeProduct(table, 111);
    cout << "\nSetelah menghapus produk ID 111:\n";
    display(table);

    return 0;
}