#include<iostream>
#include<vector>
using namespace std;
class Product
{
    int Id;
    string product_name;
    double price;

    public:
    Product(int Id, string Product_name, double price)
    {
        this->Id = Id;
        this->product_name = product_name;
        this->price = price;
    }

    double getPrice()
    {
        return price;
    }

};

class Cart
{
    vector<Product> products;
    public:
    void addToCart(Product product)
    {
        products.push_back(product);
    }

    vector<Product> getProducts()
    {
        return products;
    }


};

class Invoice {
public:
    double calculateTotal(const Cart& cart) {
        double total = 0;

        for (const auto& product : cart.getProducts()) {
            total += product.getPrice();
        }

        return total;
    }
};

class CartRepository {
public:

    void saveToFile(const Cart& cart) {
        std::cout << "Cart saved to database\n";
    }

    void saveMongoDB(const Cart& cart) {
        std::cout << "Cart saved to database\n";
    }

    void saveQXL(const Cart& cart) {
        std::cout << "Cart saved to database\n";
    }
};

class InvoiceRepository {
public:
    void saveInvoice(double amount) {
        std::cout << "Invoice saved to database\n";
    }
};

class NotificationService {
public:
    void sendEmail(const std::string& email) {
        std::cout << "Email sent to "
                  << email << std::endl;
    }
};


int main() {

    Product mobile(1, "iPhone", 80000);
    Product charger(2, "Charger", 2000);

    Cart cart;

    cart.addToCart(mobile);
    cart.addToCart(charger);

    Invoice invoice;

    double total = invoice.calculateTotal(cart);

    std::cout << "Total = " << total << std::endl;

    CartRepository cartRepo;
    cartRepo.save(cart);

    InvoiceRepository invoiceRepo;
    invoiceRepo.saveInvoice(total);

    NotificationService notify;
    notify.sendEmail("customer@gmail.com");
}

