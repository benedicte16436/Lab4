
#pragma once
#include <iostream>
#include <string>

    class ServiceBill {
    private:
        double electricity;
        double water;

    public:
        ServiceBill(double e = 0.0, double w = 0.0);

       
        ServiceBill operator+(const ServiceBill& other) const;

        
        ServiceBill& operator++();

       
        friend std::ostream& operator<<(std::ostream& out, const ServiceBill& bill);

        void setWater(double w);
        double getWater() const;
};

class Person {
protected:
    std::string name;
public:
    Person(std::string n);
    virtual void printRole() const;
};

class Resident : virtual public Person {
public:
    Resident(std::string n);
    void printRole() const override;
};

class ZhesEmployee : virtual public Person {
public:
    ZhesEmployee(std::string n);
    void printRole() const override;
};

class EmployeeResident : public Resident, public ZhesEmployee {
public:
    EmployeeResident(std::string n);
    void printRole() const override;
};

ServiceBill::ServiceBill(double e, double w) : electricity(e), water(w) {}

ServiceBill ServiceBill::operator+(const ServiceBill& other) const {
    return ServiceBill(this->electricity + other.electricity, this->water + other.water);
}

ServiceBill& ServiceBill::operator++() {
    this->electricity += 10.0;
    this->water += 5.0;        
    return *this;
}

void ServiceBill::setWater(double w) { water = w; }
double ServiceBill::getWater() const { return water; }

std::ostream& operator<<(std::ostream& out, const ServiceBill& bill) {
    out << "[Électricité : " << bill.electricity << " roubles, Eau : " << bill.water << " roubles]";
    return out;
}

Person::Person(std::string n) : name(n) {}
void Person::printRole() const { std::cout << name << " - simple personne.\n"; }

Resident::Resident(std::string n) : Person(n) {}
void Resident::printRole() const { std::cout << name << " - habitant de l'immeuble.\n"; }

ZhesEmployee::ZhesEmployee(std::string n) : Person(n) {}
void ZhesEmployee::printRole() const { std::cout << name << " - employé du logement social.\n"; }

EmployeeResident::EmployeeResident(std::string n) : Person(n), Resident(n), ZhesEmployee(n) {}
void EmployeeResident::printRole() const {
    std::cout << name << " - employé du logement social habitant dans l'immeuble qu'il dessert.\n";
}




void changeByValue(ServiceBill bill) {
    bill.setWater(999.0);
}

void changeByReference(ServiceBill& bill) {
    bill.setWater(999.0);
}

void changeByPointer(ServiceBill* bill) {
    if (bill != nullptr) {
        bill->setWater(555.0);
    }
}

int main() {
    setlocale(LC_ALL, "Russian"); 

    std::cout << "--- Exercice 1 (Héritage multiple) ---\n";
    EmployeeResident worker("Ivanov I.I.");
    worker.printRole(); 

    std::cout << "\n--- Exercice 2 (Surcharge d'opérateurs) ---\n";
    ServiceBill b1(100.0, 50.0);
    ServiceBill b2(20.0, 10.0);
    ServiceBill b3 = b1 + b2; 
    std::cout << "Somme des factures : " << b3 << "\n"; 
    ++b3;
    std::cout << "Facture après augmentation des tarifs (++) : " << b3 << "\n";

    std::cout << "\n--- Exercice 3 (Passage d'arguments) ---\n";
    ServiceBill testBill(0.0, 0.0);

    changeByValue(testBill);
    std::cout << "Après ByValue : " << testBill << " (inchangé)\n";

    changeByReference(testBill);
    std::cout << "Après ByReference : " << testBill << " (modifié à 999)\n";

    changeByPointer(&testBill);
    std::cout << "Après ByPointer : " << testBill << " (modifié à 555)\n";

    return 0;
}