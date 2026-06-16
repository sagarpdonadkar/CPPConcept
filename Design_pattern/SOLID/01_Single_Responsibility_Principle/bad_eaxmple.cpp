class Order {
public:
    void addProduct(Product p);
    void removeProduct(Product p);

    void calculateTotal();

    void generateInvoice();

    void saveToDatabase();

    void sendEmailToCustomer();
};