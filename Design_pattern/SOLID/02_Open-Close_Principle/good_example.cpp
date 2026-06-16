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
    virtual void save(const Cart& cart) = 0;
};

class MongoDB : public CartRepository
{
    public:
    void save(const Cart& cart)
    {
        std::cout << "saved to MongoDB\n";
    }
};

class File : public CartRepository
{
    public:
    void save(const Cart& cart)
    {
        std::cout << "saved to File\n";
    }
};

class SQL : public CartRepository
{
    public:
    void save(const Cart& cart)
    {
        std::cout << "saved to SQL\n";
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

    CartRepository *file = new File();
    CartRepository *sql = new SQL();
    CartRepository *mongoDB = new MongoDB();
    file->save(cart);
    sql->save(cart);
    mongoDB->save(cart);

    InvoiceRepository invoiceRepo;
    invoiceRepo.saveInvoice(total);

    NotificationService notify;
    notify.sendEmail("customer@gmail.com");
}

