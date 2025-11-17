#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

//--------- STRUCT (expire date in structure to satisfy requirement) ----------
struct ExpDate {
    char date[15];
};

//---------------- Base Class --------------------------
class Item {
protected:
    int id;
    char name[30];
    float price;

public:
    static int count;

    Item() { id = 0; strcpy(name, "NA"); price = 0; }

    Item(int i, const char* n, float p) {
        id = i;
        strcpy(this->name, n);
        price = p;
        count++;
    }

    virtual void show() {
        cout << id << "  " << name << "  Rs." << price;
    }

    int getID() const { return id; }

    friend void showPrice(Item &it);
};

int Item::count = 0;

void showPrice(Item &it) {
    cout << "Price: " << it.price << endl;
}

//---------------- Derived Class -------------------
class StockItem : public Item {
protected:
    int qty;
    ExpDate exp;

public:
    StockItem() : Item() { qty = 0; strcpy(exp.date, "NA"); }

    StockItem(int i, const char* n, float p, int q, const char* e)
    : Item(i, n, p) {
        qty = q;
        strcpy(exp.date, e);
    }

    void update(int q) { qty = q; }
    void update(float p) { price = p; }

    StockItem operator+(int x) {
        StockItem t = *this;
        t.qty += x;
        return t;
    }

    void show() override {
        Item::show();
        cout << "  Qty: " << qty << "  Exp: " << exp.date << endl;
    }

    void saveFile() {
        ofstream f("stock.txt", ios::app);
        f << id << " " << name << " " << price << " "
          << qty << " " << exp.date << endl;
        f.close();
    }
};

//---------------- Multilevel -------------------
class Category {
public:
    char type[20];
    Category() { strcpy(type, "General"); }
};

class FinalItem : public StockItem, public Category {
public:
    FinalItem() {}
    FinalItem(int id, const char* n, float p, int q, const char* e)
    : StockItem(id, n, p, q, e) {}
};

//---------------- Template ------------------------
template <class T>
class Box {
public:
    T val;
    Box(T v) { val = v; }
    void show() { cout << "Box Value: " << val << endl; }
};

//---------------- MAIN PROGRAM -------------------------
int main() {
    FinalItem *arr = new FinalItem[50];
    int total = 0;
    int choice;

    while (true) {

        cout << "\n--- STOCK MANAGEMENT ---\n";
        cout << "1. Add Item\n";
        cout << "2. Delete Item\n";
        cout << "3. View Items\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";

        // SAFE INPUT HANDLING
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter numbers only.\n";
            continue;
        }

        if (choice == 1) {
            int id, qty;
            float price;
            char name[30], exp[15];

            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Quantity: ";
            cin >> qty;
            cout << "Enter Expiry: ";
            cin >> exp;

            arr[total] = FinalItem(id, name, price, qty, exp);
            arr[total].saveFile();

            cout << "Item Added Successfully!\n";
            total++;
        }

        else if (choice == 2) {
            int did;
            cout << "Enter ID to delete: ";
            cin >> did;

            bool found = false;
            for (int i = 0; i < total; i++) {
                if (arr[i].getID() == did) {
                    cout << "Deleting Item:\n";
                    arr[i].show();

                    for (int j = i; j < total - 1; j++)
                        arr[j] = arr[j + 1];

                    total--;
                    cout << "Deleted Successfully!\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Item Not Found!\n";
        }

        else if (choice == 3) {
            cout << "\n--- ITEM LIST ---\n";
            for (int i = 0; i < total; i++) {
                arr[i].show();
            }

            // template example
            Box<int> b(10);
            b.show();
        }

        else if (choice == 4) {
            cout << "Exiting Program...\n";
            break;
        }

        else {
            cout << "Invalid Choice! Please select 1–4.\n";
        }
    }

    delete[] arr;
    return 0;
}

