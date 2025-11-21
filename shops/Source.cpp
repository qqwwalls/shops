#include <iostream>
#include <string>
using namespace std;

class IPayment {
public:
    virtual ~IPayment() = default;
    virtual void pay(double sum) = 0;
};

// 
class CashPayment : public IPayment {
public:
    void pay(double sum) override {
        cout << "Paid " << sum << " uah by Cash." << endl;
    }
};

// 
class CardPayment : public IPayment {
public:
    void pay(double sum) override {
        cout << "Paid " << sum << " uah by Card." << endl;
    }
};

//
class ProductBase {
protected:
    string title;
    double price;

public:
    ProductBase(string t = "Unknown", double p = 0.0)
        : title(t), price(p) {
    }

    virtual void showInfo() {
        cout << "Product: " << title << ", price: " << price << " uah" << endl;
    }

    void pay(IPayment* paymentElement, double sum) {
        if (paymentElement)
            paymentElement->pay(sum);
        else
            cout << "Payment element is empty" << endl;
    }

    double getPrice() const { return price; }
};

// 
class OnlineStore : virtual public ProductBase {
public:
    OnlineStore(string t = "Unknown", double p = 0.0)
        : ProductBase(t, p) {
    }

    void orderOnline() {
        cout << "Ordering product '" << title << "' online." << endl;
    }

    void showInfo() override {
        cout << "[Online Store] Product: " << title
            << " | Price: " << price << " UAH" << endl;
    }
};

class LocalStore : virtual public ProductBase {
public:
    LocalStore(string t = "Unknown", double p = 0.0)
        : ProductBase(t, p) {
    }

    void sellOffline() {
        cout << "Selling product '" << title << "' offline." << endl;
    }

    void showInfo() override {
        cout << "[Local Store] Product: " << title
            << " | Price: " << price << " uah" << endl;
    }
};

// 
class HybridStore : public OnlineStore, public LocalStore {
public:
    HybridStore(string t, double p)
        : ProductBase(t, p),
        OnlineStore(t, p),
        LocalStore(t, p) {
    }

    void showInfo() override {
        cout << "[Hybrid Store] Product: " << title
            << " | Price: " << price << " uah" << endl;
    }
};

// 
int main() {
    HybridStore hs("Laptop AsusVivoBook", 29875);

    hs.showInfo();
    hs.orderOnline();
    hs.sellOffline();

    CashPayment cash;
    CardPayment card;

    cout << "Payment test " << endl;
    hs.pay(&card, hs.getPrice());
    hs.pay(&cash, hs.getPrice());
    

    return 0;
}

