#include <iostream>
#include <string>

using namespace std;

class generaltransport {
protected:
    int _numberofjournay;
    double _distanceinKM;

public:
    generaltransport(int number, double distance) {
        _numberofjournay = number;
        _distanceinKM = distance;
    }

    virtual double getpay() {
        return (_distanceinKM * 2);
    }

    virtual void dtailsoftravel() {
        cout << "Journey Number: " << _numberofjournay << endl;
        cout << "Distance: " << _distanceinKM << " KM" << endl;
        cout << "Cost: " << getpay() << " EGP" << endl;
    }

    virtual ~generaltransport() {}
};

class airpalne : public generaltransport {
private:
    string _degree;

public:
    using generaltransport::generaltransport;

    void set_degree(string degree) { _degree = degree; }
    string getdegree() { return _degree; }

    void ask() {
        _degree = "Business Class";
    }

    double getpay() override {
        return (_distanceinKM * 2) + 1000;
    }

    void dtailsoftravel() override {
        ask();
        cout << "--- [Airplane Trip Details] ---" << endl;
        generaltransport::dtailsoftravel();
        cout << "Flight Class: " << _degree << endl;
    }
};

class train : public generaltransport {
protected:
    int _platformNumber;

public:
    train(int number, double distance, int platform) : generaltransport(number, distance) {
        _platformNumber = platform;
    }

    double getpay() override {
        return (_distanceinKM * 2) + 50;
    }

    void dtailsoftravel() override {
        cout << "--- [Train Trip Details] ---" << endl;
        generaltransport::dtailsoftravel();
        cout << "Platform Number: " << _platformNumber << endl;
    }

    void applyStudentDiscount() {
        double discountedPrice = getpay() * 0.70;
        cout << "=> [Special Discount] Student ticket price after 30% off: " << discountedPrice << " EGP" << endl;
    }
};

int main() {
    generaltransport* trips[2];

    trips[0] = new airpalne(101, 500.0);
    trips[1] = new train(202, 150.0, 4);

    cout << "==================================================" << endl;
    cout << "  SHIELD 1: Dynamic Binding (dtailsoftravel)      " << endl;
    cout << "==================================================" << endl;
    for (int i = 0; i < 2; i++) {
        trips[i]->dtailsoftravel();
        cout << "----------------------------------" << endl;
    }

    cout << "\n==================================================" << endl;
    cout << "  SHIELD 2: Safe Downcasting (dynamic_cast)       " << endl;
    cout << "==================================================" << endl;
    for (int i = 0; i < 2; i++) {
        train* trainPtr = dynamic_cast<train*>(trips[i]);

        if (trainPtr != nullptr) {
            cout << "Found a Train! Accessing its exclusive features:" << endl;
            trainPtr->applyStudentDiscount();
        } else {
            cout << "Trip [" << i + 1 << "] is NOT a train. Skipping discount..." << endl;
        }
    }

    for (int i = 0; i < 2; i++) {
        delete trips[i];
    }

    return 0;
}
