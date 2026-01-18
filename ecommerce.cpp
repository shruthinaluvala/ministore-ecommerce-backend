#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    float price;
    int stock;
};

struct CartItem {
    int productId;
    int quantity;
};

Product products[5];
CartItem cart[10];

int productCount = 5;
int cartCount = 0;

/* Initialize products */
void initializeProducts() {
    products[0] = {101, "Laptop", 55000, 5};
    products[1] = {102, "Mouse", 500, 20};
    products[2] = {103, "Keyboard", 1200, 15};
    products[3] = {104, "Headphones", 2500, 10};
    products[4] = {105, "USB Cable", 300, 30};
}

/* Display all products */
void displayProducts() {
    cout << "\n--- Product List ---\n";
    for (int i = 0; i < productCount; i++) {
        cout << products[i].id << " | "
             << products[i].name << " | ₹"
             << products[i].price << " | Stock: "
             << products[i].stock << endl;
    }
}

/* Linear Search for product by ID */
int searchProduct(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id)
            return i;
    }
    return -1;
}

/* Add item to cart */
void addToCart() {
    int id, qty;
    cout << "Enter Product ID: ";
    cin >> id;

    int index = searchProduct(id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> qty;

    if (qty > products[index].stock) {
        cout << "Insufficient stock!\n";
        return;
    }

    cart[cartCount++] = {id, qty};
    products[index].stock -= qty;

    cout << "Added to cart successfully.\n";
}

/* View cart */
void viewCart() {
    float total = 0;
    cout << "\n--- Cart Items ---\n";
    for (int i = 0; i < cartCount; i++) {
        int index = searchProduct(cart[i].productId);
        float cost = products[index].price * cart[i].quantity;
        total += cost;

        cout << products[index].name
             << " | Qty: " << cart[i].quantity
             << " | Cost: ₹" << cost << endl;
    }
    cout << "Total Amount: ₹" << total << endl;
}

/* Bubble Sort products by price */
void sortProductsByPrice() {
    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - i - 1; j++) {
            if (products[j].price > products[j + 1].price) {
                swap(products[j], products[j + 1]);
            }
        }
    }
    cout << "Products sorted by price.\n";
}

/* Checkout */
void checkout() {
    float total = 0;

    for (int i = 0; i < cartCount; i++) {
        int index = searchProduct(cart[i].productId);
        total += products[index].price * cart[i].quantity;
    }

    if (total > 5000) {
        cout << "Discount Applied: 10%\n";
        total = total * 0.9;
    }

    cout << "Final Payable Amount: ₹" << total << endl;
    cartCount = 0;
}

int main() {
    initializeProducts();

    int choice;
    do {
        cout << "\n--- E-Commerce Menu ---\n";
        cout << "1. View Products\n";
        cout << "2. Add to Cart\n";
        cout << "3. View Cart\n";
        cout << "4. Sort Products by Price\n";
        cout << "5. Checkout\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: displayProducts(); break;
            case 2: addToCart(); break;
            case 3: viewCart(); break;
            case 4: sortProductsByPrice(); break;
            case 5: checkout(); break;
            case 0: cout << "Thank you for shopping!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
