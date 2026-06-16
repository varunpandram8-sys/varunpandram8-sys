#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class Vehicle
{
private:
    int id;
    string name;
    string type;
    double rentPerDay;
    bool available;

public:
    Vehicle(int i, string n, string t, double r)
    {
        id = i;
        name = n;
        type = t;
        rentPerDay = r;
        available = true;
    }

    int getId() { return id; }
    string getName() { return name; }
    string getType() { return type; }
    double getRent() { return rentPerDay; }
    bool isAvailable() { return available; }

    void rentVehicle() { available = false; }
    void returnVehicle() { available = true; }

    void display()
    {
        cout << "\nID          : " << id;
        cout << "\nName        : " << name;
        cout << "\nType        : " << type;
        cout << "\nRent/Day    : Rs. " << rentPerDay;
        cout << "\nStatus      : "
             << (available ? "Available" : "Rented");
        cout << "\n----------------------------------";
    }
};

class Customer
{
private:
    int customerId;
    string customerName;
    string phone;

public:
    Customer(int id, string name, string ph)
    {
        customerId = id;
        customerName = name;
        phone = ph;
    }

    int getId() { return customerId; }
    string getName() { return customerName; }
    string getPhone() { return phone; }

    void display()
    {
        cout << "\nCustomer ID : " << customerId;
        cout << "\nName        : " << customerName;
        cout << "\nPhone       : " << phone;
        cout << "\n----------------------------------";
    }
};

class Rental
{
public:
    string customerName;
    string vehicleName;
    int days;
    double bill;

    Rental(string cname, string vname,
           int d, double b)
    {
        customerName = cname;
        vehicleName = vname;
        days = d;
        bill = b;
    }

    void display()
    {
        cout << "\nCustomer : " << customerName;
        cout << "\nVehicle  : " << vehicleName;
        cout << "\nDays     : " << days;
        cout << "\nBill     : Rs. " << bill;
        cout << "\n----------------------------------";
    }
};

class RentalSystem
{
private:
    vector<Vehicle> vehicles;
    vector<Customer> customers;
    vector<Rental> rentals;
    double totalRevenue = 0;

public:
    void loadCustomers()
    {
        ifstream file("customers.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line))
        {
            stringstream ss(line);

            string idStr, name, phone;

            getline(ss, idStr, ',');
            getline(ss, name, ',');
            getline(ss, phone, ',');

            customers.push_back(
                Customer(stoi(idStr), name, phone));
        }

        file.close();
    }

    void saveCustomer(int id,
                      string name,
                      string phone)
    {
        ofstream file("customers.txt", ios::app);

        if(!file)
        {
            cout << "\nERRROR cannot create/ open customers.txt\n";
            return;
        }

        file << id << ","
             << name << ","
             << phone << endl;
             cout << "data saved succesfully";

        file.close();
    }
    void saveVehicle(int id, string name, string type, double rent)
{
    ofstream file("vehicles.txt", ios::app);

    file << id << ","
         << name << ","
         << type << ","
         << rent << endl;

    file.close();
}
void loadVehicles()
{
    ifstream file("vehicles.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string idStr, name, type, rentStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, type, ',');
        getline(ss, rentStr, ',');

        vehicles.push_back(
            Vehicle(
                stoi(idStr),
                name,
                type,
                stod(rentStr)
            )
        );
    }

    file.close();
}
void saveRental(string customerName,
                string vehicleName,
                int days,
                double bill)
{
    ofstream file("rentals.txt", ios::app);

    file << customerName << ","
         << vehicleName << ","
         << days << ","
         << bill << endl;

    file.close();
}
void loadRentals()
{
    ifstream file("rentals.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line))
    
    {
        stringstream ss(line);

        string cname, vname;
        string daysStr, billStr;

        getline(ss, cname, ',');
        getline(ss, vname, ',');
        getline(ss, daysStr, ',');
        getline(ss, billStr, ',');

        rentals.push_back(

            Rental(

                cname,
                vname,
                stoi(daysStr),
                stod(billStr)
            )
        );

        totalRevenue += stod(billStr);
    }

    file.close();
}
    

    void addVehicle(
                    
                    int id,
                    string name,
                    string type,
                    double rent)

    {
        vehicles.push_back(

            Vehicle(id, name, type, rent));
    }

    void registerCustomer()

    {
        int id;
        string name, phone;

        cout << "\nEnter Customer ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Phone Number: ";
        cin >> phone;

        customers.push_back(

            Customer(id, name, phone));

        saveCustomer(id, name, phone);

        cout << "\nCustomer Registered Successfully!\n";
    }

    void viewCustomers()

    {
        if (customers.empty())

        {
            cout << "\nNo Customers Found!\n";
            return;
        }

        for (auto &c : customers)
            c.display();
    }

    void viewVehiclesByType(string type)

    {
        bool found = false;

        for (auto &v : vehicles)

        {

            if (v.getType() == type)
            {
                v.display();
                found = true;
            }
        }

        if (!found)
            cout << "\nNo " << type << " Found!\n";
    }

    void viewAllVehicles()

    {
        for (auto &v : vehicles)
            v.display();
    }

    void rentVehicle()

    {
        int customerId, vehicleId, days;

        cout << "\nEnter Customer ID: ";
        cin >> customerId;

        Customer *customer = nullptr;

        for (auto &c : customers)

        {
            if (c.getId() == customerId)
            {
                customer = &c;
                break;
            }
        }

        if (customer == nullptr)

        {
            cout << "\nCustomer Not Found!\n";
            return;
        }

        cout << "Enter Vehicle ID: ";
        cin >> vehicleId;

        for (auto &v : vehicles)

        {
            if (v.getId() == vehicleId)

            {
                if (!v.isAvailable())

                {
                    cout << "\nVehicle Already Rented!\n";
                    return;
                }

                cout << "Enter Number of Days: ";
                cin >> days;

                double bill =
                    v.getRent() * days;

                v.rentVehicle();

                rentals.push_back(

                    Rental(
                        customer->getName(),
                        v.getName(),
                        days,
                        bill));

                    saveRental(

                         customer->getName(),
                             v.getName(),
                             days,
                             bill);

                totalRevenue += bill;

                cout << "\n========== BILL ==========\n";

                cout << "Customer : "
                     << customer->getName()
                     << endl;

                cout << "Vehicle  : "
                     << v.getName()
                     << endl;

                cout << "Days     : "
                     << days
                     << endl;

                cout << "Amount   : Rs."
                     << bill
                     << endl;

                cout << "==========================\n";

                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    void returnVehicle()
    {
        int id;

        cout << "\nEnter Vehicle ID: ";
        cin >> id;

        for (auto &v : vehicles)
        {
            if (v.getId() == id)

            {
                v.returnVehicle();

                cout << "\nVehicle Returned Successfully!\n";
                return;
            }
        }

        cout << "\nVehicle Not Found!\n";
    }

    void rentalHistory()
    {
        if (rentals.empty())

        {
            cout << "\nNo Rental History Found!\n";
            return;
        }

        for (auto &r : rentals)
            r.display();
    }

    void revenueReport()
    {
        cout << "\nTotal Revenue : Rs. "
             << totalRevenue << endl;
    }
};

int main()
{
    RentalSystem rs;

    rs.loadCustomers();
    rs.loadVehicles();
    rs.loadRentals();

    
    rs.addVehicle(101, "Swift", "Car", 1200);
    rs.addVehicle(102, "Creta", "Car", 1500);
    rs.addVehicle(103, "Thar", "Car", 2000);

    
    rs.addVehicle(201, "Royal Enfield classic 350", "Bike", 400);
    rs.addVehicle(202, "KTM Duke 390", "Bike", 600);
    rs.addVehicle(203, "Pulsar n250", "Bike", 300);

    
    rs.addVehicle(301, "Hero Cycle", "Cycle", 150);
    rs.addVehicle(302, "Atlas Cycle", "Cycle", 120);
    rs.addVehicle(303, "Firefox Cycle", "Cycle", 250);

    int choice;

    do
    {
        cout << "\n\n========== VEHICLE RENTAL SYSTEM ==========";
        cout << "\n1. Register Customer";
        cout << "\n2. View Customers";
        cout << "\n3. View Cars";
        cout << "\n4. View Bikes";
        cout << "\n5. View Cycles";
        cout << "\n6. View All Vehicles";
        cout << "\n7. Rent Vehicle";
        cout << "\n8. Return Vehicle";
        cout << "\n9. Rental History";
        cout << "\n10. Revenue Report";
        cout << "\n11. Exit";
        cout << "\nEnter Choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            rs.registerCustomer();
            break;

        case 2:
            rs.viewCustomers();
            break;

        case 3:
            rs.viewVehiclesByType("Car");
            break;

        case 4:
            rs.viewVehiclesByType("Bike");
            break;

        case 5:
            rs.viewVehiclesByType("Cycle");
            break;

        case 6:
            rs.viewAllVehicles();
            break;

        case 7:
            rs.rentVehicle();
            break;

        case 8:
            rs.returnVehicle();
            break;

        case 9:
            rs.rentalHistory();
            break;

        case 10:
            rs.revenueReport();
            break;

        case 11:
            cout << "\nThank You For Using Vehicle Rental System!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 11);

    return 0;
}