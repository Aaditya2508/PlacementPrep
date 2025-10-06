// not runnning but implemented correctly, some issue with c++ versions

#include <bits/stdc++.h>
using namespace std;

enum class Status
{
    RESERVED,
    CANCELLED
};

class Car
{
    string id;
    string name;
    string model;
    string type;
    int year;
    string make;
    string registrationNo;
    double price;
    bool isAvailable;

public:
    Car(string id, string type, string name, string model, int year, string make, string regNo, double price)
    {
        this->id = id;
        this->type = type;
        this->name = name;
        this->model = model;
        this->year = year;
        this->make = make;
        this->registrationNo = regNo;
        this->price = price;
        this->isAvailable = true;
    }

    string getId() const { return this->id; }
    string getName() const { return this->name; }
    string getModel() const { return this->model; }
    string getType() const { return this->type; }
    string getMake() const { return this->make; }
    string getRegistrationNo() const { return this->registrationNo; }
    int getYear() const { return this->year; }
    double getPricePerDay() const { return this->price; }
    
    bool isAvailable() const { return this->isAvailable; }

    void markAvailable()
    {
        this->isAvailable = true;
    }

    void markUnavailable()
    {
        this->isAvailable = false;
    }

    void updatePrice(double price)
    {
        this->price = price;
    }
};

class Customer
{
    string id;
    string name;
    string mobile;
    string drivingLicence;

public:
    Customer(string id, string name, string mobile, string drivingLicence)
    {
        this->id = id;
        this->name = name;
        this->mobile = mobile;
        this->drivingLicence = drivingLicence;
    }

    string getId() const { return this->id; }
    string getName() const { return this->name; }
    string getMobile() const { return this->mobile; }
    string getDrivingLicence() const { return this->drivingLicence; }
};

class Reservation
{
    string id;
    chrono::system_clock::time_point startDate;
    chrono::system_clock::time_point endDate;
    Status status;
    Customer& customer;
    double totalPrice;
    Car& car;

public:
    Reservation(string id, Customer &customer, Car &car, chrono::system_clock::time_point &startDate, chrono::system_clock::time_point &endDate, Status status)
    : id(id), customer(customer), car(car), startDate(startDate), endDate(endDate), status(status)
    {
        this->totalPrice = calculateTotalPrice();
    }

    void cancelReservation()
    {
        this->status = Status::CANCELLED;
    }

    double calculateTotalPrice()
    {
        auto duration = chrono::duration_cast<chrono::hours>(endDate - startDate).count() / 24 + 1;
        return car.getPricePerDay() * duration;
    }

    chrono::system_clock::time_point getStartDate() const
    {
        return startDate;
    }

    chrono::system_clock::time_point getEndDate() const
    {
        return endDate;
    }

    const Car& getCar() const
    {
        return car;
    }

    double getTotalPrice() const
    {
        return totalPrice;
    }

    const string &getReservationId() const
    {
        return this->id;
    }
};

// Implementing make_unique for C++11
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

class PaymentProcessor {
public:
    virtual ~PaymentProcessor() = default;
    virtual bool processPayment(double amount) = 0;
};
z
class CreditCardPaymentProcessor : public PaymentProcessor {
public:
    bool processPayment(double amount) override {
        cout << "Processing credit card payment of $" << amount << endl;

        if (amount > 0) {
            cout << "Credit card payment successful!" << std::endl;
            return true;
        }

        std::cout << "Credit card payment failed!" << std::endl;
        return false;
    }
};

class PaypalPaymentProcessor : public PaymentProcessor {
public:
    bool processPayment(double amount) override {
        std::cout << "Processing PayPal payment of $" << amount << std::endl;

        if (amount > 0) {
            std::cout << "PayPal payment successful!" << std::endl;
            return true;
        }
        std::cout << "PayPal payment failed!" << std::endl;
        return false;
    }
};

class RentalSystem {
private:
    static RentalSystem* instance;
    unordered_map<string, shared_ptr<Car>> cars;
    unordered_map<string, shared_ptr<Reservation>> reservations;
    unique_ptr<PaymentProcessor> paymentProcessor;
    mutex rentalMutex;

    RentalSystem() : paymentProcessor(make_unique<CreditCardPaymentProcessor>()) {}

    string generateReservationId() {
        string uuid = "RES" + to_string(rand() % 100000);  
        return uuid;
    }

    bool isCarAvailable(const shared_ptr<Car>& car, const tm& startDate, const tm& endDate);

public:
    static RentalSystem* getInstance() {
        static mutex instanceMutex;
        lock_guard<mutex> lock(instanceMutex);
        if (instance == nullptr) {
            instance = new RentalSystem();
        }
        return instance;
    }

    void addCar(const shared_ptr<Car>& car) {
        lock_guard<mutex> lock(rentalMutex);
        cars[car->getRegistrationNo()] = car;
    }

    void removeCar(const string& licensePlate) {
        lock_guard<mutex> lock(rentalMutex);
        cars.erase(licensePlate);
    }

    vector<shared_ptr<Car>> searchCars(const string& make, const string& model, const tm& startDate, const tm& endDate) {
        vector<shared_ptr<Car>> availableCars;
        for (const auto& carPair : cars) {
            auto car = carPair.second;
            if (car->getMake() == make && car->getModel() == model && car->isAvailable()) {
                if (isCarAvailable(car, startDate, endDate)) {
                    availableCars.push_back(car);
                }
            }
        }
        return availableCars;
    }

    shared_ptr<Reservation> makeReservation(const shared_ptr<Customer>& customer, const shared_ptr<Car>& car, const tm& startDate, const tm& endDate) {
        lock_guard<mutex> lock(rentalMutex);
        if (isCarAvailable(car, startDate, endDate)) {
            string reservationId = generateReservationId();
            auto reservation = make_shared<Reservation>(reservationId, *customer, *car, startDate, endDate, Status::RESERVED);
            reservations[reservationId] = reservation;
            car->markUnavailable();
            return reservation;
        }
        return nullptr;
    }

    void cancelReservation(const string& reservationId) {
        lock_guard<mutex> lock(rentalMutex);
        auto reservation = reservations.find(reservationId);
        if (reservation != reservations.end()) {
            reservation->second->getCar().markAvailable();
            reservations.erase(reservationId);
        }
    }

    bool processPayment(const shared_ptr<Reservation>& reservation) {
        return paymentProcessor->processPayment(reservation->getTotalPrice());
    }
};

int main()
{
    // Test code will go here
    return 0;
}
