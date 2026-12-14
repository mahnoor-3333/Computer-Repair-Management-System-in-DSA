#include <iostream>
#include <string>
using namespace std;

// STRUCTURES

struct Customer {
    int id;
    string name, phone;
    Customer* next;
};

struct Device {
    int id, customerID;
    string name, problem;
};

struct SparePart {
    int id, quantity;
    string name;
    float price;
    SparePart* next;
};

struct Repair {
    int id, customerID, deviceID;
    string description, status;
    float charges;
    Repair* next;
};

// GLOBAL VARIABLES

const int MAX = 100;

Customer* customerHead = NULL;
SparePart* partHead = NULL;
Repair* repairHead = NULL;

Device devices[MAX];
int deviceCount = 0;

int repairStack[MAX];
int top = -1;

// INPUT FUNCTIONS

int getInt() {
    int x;
    cin >> x;
    return x;
}

string getText() {
    string x;
    getline(cin >> ws, x);
    return x;
}

// CHECK FUNCTIONS

bool customerExists(int id) {
    Customer* t = customerHead;

    while (t != NULL) {
        if (t->id == id) return true;
        t = t->next;
    }

    return false;
}

bool deviceExists(int id) {
    for (int i = 0; i < deviceCount; i++)
        if (devices[i].id == id) return true;

    return false;
}

bool repairExists(int id) {
    Repair* t = repairHead;

    while (t != NULL) {
        if (t->id == id) return true;
        t = t->next;
    }

    return false;
}

// SAMPLE DATA

void loadSampleData() {

    string names[5] = {"Ali", "Ahmed", "Sara", "Ayesha", "Usman"};
    string phones[5] = {
        "03001234567", "03111234567", "03221234567",
        "03331234567", "03441234567"
    };

    for (int i = 0; i < 5; i++) {
        Customer* n = new Customer;

        n->id = i + 1;
        n->name = names[i];
        n->phone = phones[i];
        n->next = NULL;

        if (customerHead == NULL)
            customerHead = n;
        else {
            Customer* t = customerHead;
            while (t->next != NULL) t = t->next;
            t->next = n;
        }
    }

    string dNames[5] = {
        "Dell Laptop", "HP Laptop", "Lenovo Laptop",
        "HP Desktop", "MacBook"
    };

    string problems[5] = {
        "Screen Problem", "Battery Problem", "Keyboard Problem",
        "Slow Performance", "Charging Problem"
    };

    for (int i = 0; i < 5; i++) {
        devices[i].id = i + 1;
        devices[i].customerID = i + 1;
        devices[i].name = dNames[i];
        devices[i].problem = problems[i];
    }

    deviceCount = 5;

    string pNames[5] = {
        "RAM", "SSD", "Keyboard", "Laptop Battery", "Cooling Fan"
    };

    int qty[5] = {10, 8, 12, 5, 7};
    float prices[5] = {5000, 8000, 2500, 6000, 1500};

    for (int i = 0; i < 5; i++) {
        SparePart* n = new SparePart;

        n->id = i + 1;
        n->name = pNames[i];
        n->quantity = qty[i];
        n->price = prices[i];
        n->next = NULL;

        if (partHead == NULL)
            partHead = n;
        else {
            SparePart* t = partHead;
            while (t->next != NULL) t = t->next;
            t->next = n;
        }
    }

    string descriptions[5] = {
        "Screen Replacement", "Battery Replacement",
        "Keyboard Repair", "Windows Installation",
        "Charging Port Repair"
    };

    string statuses[5] = {
        "Pending", "Working", "Completed", "Pending", "Working"
    };

    float charges[5] = {4000, 5000, 2500, 2000, 3000};

    for (int i = 0; i < 5; i++) {
        Repair* n = new Repair;

        n->id = i + 1;
        n->customerID = i + 1;
        n->deviceID = i + 1;
        n->description = descriptions[i];
        n->status = statuses[i];
        n->charges = charges[i];
        n->next = NULL;

        if (repairHead == NULL)
            repairHead = n;
        else {
            Repair* t = repairHead;
            while (t->next != NULL) t = t->next;
            t->next = n;
        }

        repairStack[++top] = n->id;
    }
}

// MODULE 1: CUSTOMER MANAGEMENT

void addCustomer() {
    Customer* n = new Customer;

    cout << "Enter ID: ";
    n->id = getInt();

    if (customerExists(n->id)) {
        cout << "ID Already Exists!\n";
        delete n;
        return;
    }

    cout << "Enter Name: ";
    n->name = getText();

    cout << "Enter Phone: ";
    n->phone = getText();

    n->next = NULL;

    if (customerHead == NULL)
        customerHead = n;
    else {
        Customer* t = customerHead;
        while (t->next != NULL) t = t->next;
        t->next = n;
    }

    cout << "Customer Added!\n";
}

void viewCustomers() {
    Customer* t = customerHead;

    if (t == NULL) {
        cout << "No Customers!\n";
        return;
    }

    while (t != NULL) {
        cout << "\nID: " << t->id;
        cout << "\nName: " << t->name;
        cout << "\nPhone: " << t->phone << "\n";
        t = t->next;
    }
}

void searchCustomer() {
    int id;

    cout << "Enter ID: ";
    id = getInt();

    Customer* t = customerHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "Name: " << t->name;
            cout << "\nPhone: " << t->phone << "\n";
            return;
        }
        t = t->next;
    }

    cout << "Customer Not Found!\n";
}

void updateCustomer() {
    int id;

    cout << "Enter ID: ";
    id = getInt();

    Customer* t = customerHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "New Name: ";
            t->name = getText();

            cout << "New Phone: ";
            t->phone = getText();

            cout << "Updated!\n";
            return;
        }
        t = t->next;
    }

    cout << "Customer Not Found!\n";
}

void deleteCustomer() {
    int id;

    cout << "Enter ID: ";
    id = getInt();

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].customerID == id) {
            cout << "Customer Has a Device Record!\n";
            return;
        }
    }

    Repair* r = repairHead;
    while (r != NULL) {
        if (r->customerID == id) {
            cout << "Customer Has a Repair Record!\n";
            return;
        }
        r = r->next;
    }

    Customer* t = customerHead;
    Customer* p = NULL;

    while (t != NULL && t->id != id) {
        p = t;
        t = t->next;
    }

    if (t == NULL) {
        cout << "Not Found!\n";
        return;
    }

    if (p == NULL) customerHead = t->next;
    else p->next = t->next;

    delete t;
    cout << "Deleted!\n";
}

void customerMenu() {
    int c;

    do {
        cout << "\n--- CUSTOMER MANAGEMENT ---\n";
        cout << "1. Add\n2. View\n3. Search\n";
        cout << "4. Update\n5. Delete\n6. Back\n";
        cout << "Choice: ";
        c = getInt();

        switch (c) {
            case 1: addCustomer(); break;
            case 2: viewCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomer(); break;
            case 5: deleteCustomer(); break;
        }
    } while (c != 6);
}

// MODULE 2A: DEVICE MANAGEMENT

void addDevice() {
    if (deviceCount == MAX) {
        cout << "Storage Full!\n";
        return;
    }

    Device d;

    cout << "Device ID: ";
    d.id = getInt();

    if (deviceExists(d.id)) {
        cout << "ID Already Exists!\n";
        return;
    }

    cout << "Customer ID: ";
    d.customerID = getInt();

    if (!customerExists(d.customerID)) {
        cout << "Customer Not Found!\n";
        return;
    }

    cout << "Device Name: ";
    d.name = getText();

    cout << "Problem: ";
    d.problem = getText();

    devices[deviceCount++] = d;

    cout << "Device Added!\n";
}

void viewDevices() {
    for (int i = 0; i < deviceCount; i++) {
        cout << "\nID: " << devices[i].id;
        cout << "\nCustomer ID: " << devices[i].customerID;
        cout << "\nDevice: " << devices[i].name;
        cout << "\nProblem: " << devices[i].problem << "\n";
    }

    if (deviceCount == 0) cout << "No Devices!\n";
}

void searchDevice() {
    int id;

    cout << "Device ID: ";
    id = getInt();

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].id == id) {
            cout << "Device: " << devices[i].name;
            cout << "\nProblem: " << devices[i].problem << "\n";
            return;
        }
    }

    cout << "Not Found!\n";
}

void updateDevice() {
    int id;

    cout << "Device ID: ";
    id = getInt();

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].id == id) {
            cout << "New Device Name: ";
            devices[i].name = getText();

            cout << "New Problem: ";
            devices[i].problem = getText();

            cout << "Updated!\n";
            return;
        }
    }

    cout << "Not Found!\n";
}

void deleteDevice() {
    int id;

    cout << "Device ID: ";
    id = getInt();

    Repair* r = repairHead;
    while (r != NULL) {
        if (r->deviceID == id) {
            cout << "Device Has a Repair Record!\n";
            return;
        }
        r = r->next;
    }

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].id == id) {
            for (int j = i; j < deviceCount - 1; j++)
                devices[j] = devices[j + 1];

            deviceCount--;
            cout << "Deleted!\n";
            return;
        }
    }

    cout << "Not Found!\n";
}

void deviceMenu() {
    int c;

    do {
        cout << "\n--- DEVICE MANAGEMENT ---\n";
        cout << "1. Add\n2. View\n3. Search\n";
        cout << "4. Update\n5. Delete\n6. Back\n";
        cout << "Choice: ";
        c = getInt();

        switch (c) {
            case 1: addDevice(); break;
            case 2: viewDevices(); break;
            case 3: searchDevice(); break;
            case 4: updateDevice(); break;
            case 5: deleteDevice(); break;
        }
    } while (c != 6);
}

// MODULE 2B: SPARE PARTS MANAGEMENT

void addPart() {
    SparePart* n = new SparePart;

    cout << "Part ID: ";
    n->id = getInt();

    SparePart* t = partHead;

    while (t != NULL) {
        if (t->id == n->id) {
            cout << "ID Exists!\n";
            delete n;
            return;
        }
        t = t->next;
    }

    cout << "Part Name: ";
    n->name = getText();

    cout << "Quantity: ";
    n->quantity = getInt();

    cout << "Price: ";
    cin >> n->price;

    n->next = NULL;

    if (partHead == NULL) partHead = n;
    else {
        t = partHead;
        while (t->next != NULL) t = t->next;
        t->next = n;
    }

    cout << "Part Added!\n";
}

void viewParts() {
    SparePart* t = partHead;

    if (t == NULL) {
        cout << "No Parts!\n";
        return;
    }

    while (t != NULL) {
        cout << "\nID: " << t->id;
        cout << "\nName: " << t->name;
        cout << "\nQuantity: " << t->quantity;
        cout << "\nPrice: " << t->price << "\n";
        t = t->next;
    }
}

void searchPart() {
    int id;

    cout << "Part ID: ";
    id = getInt();

    SparePart* t = partHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "Name: " << t->name;
            cout << "\nQuantity: " << t->quantity;
            cout << "\nPrice: " << t->price << "\n";
            return;
        }
        t = t->next;
    }

    cout << "Not Found!\n";
}

void updatePart() {
    int id;

    cout << "Part ID: ";
    id = getInt();

    SparePart* t = partHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "New Name: ";
            t->name = getText();

            cout << "New Quantity: ";
            t->quantity = getInt();

            cout << "New Price: ";
            cin >> t->price;

            cout << "Updated!\n";
            return;
        }
        t = t->next;
    }

    cout << "Not Found!\n";
}

void deletePart() {
    int id;

    cout << "Part ID: ";
    id = getInt();

    SparePart* t = partHead;
    SparePart* p = NULL;

    while (t != NULL && t->id != id) {
        p = t;
        t = t->next;
    }

    if (t == NULL) {
        cout << "Not Found!\n";
        return;
    }

    if (p == NULL) partHead = t->next;
    else p->next = t->next;

    delete t;
    cout << "Deleted!\n";
}

void partMenu() {
    int c;

    do {
        cout << "\n--- SPARE PARTS MANAGEMENT ---\n";
        cout << "1. Add\n2. View\n3. Search\n";
        cout << "4. Update\n5. Delete\n6. Back\n";
        cout << "Choice: ";
        c = getInt();

        switch (c) {
            case 1: addPart(); break;
            case 2: viewParts(); break;
            case 3: searchPart(); break;
            case 4: updatePart(); break;
            case 5: deletePart(); break;
        }
    } while (c != 6);
}

// MODULE 3: REPAIR MANAGEMENT

void pushRepair(int id) {
    if (top < MAX - 1)
        repairStack[++top] = id;
}

int popRepair() {
    if (top == -1) return -1;
    return repairStack[top--];
}

int peekRepair() {
    if (top == -1) return -1;
    return repairStack[top];
}

void addRepair() {
    if (top == MAX - 1) {
        cout << "Stack Full!\n";
        return;
    }

    Repair* n = new Repair;

    cout << "Repair ID: ";
    n->id = getInt();

    if (repairExists(n->id)) {
        cout << "ID Exists!\n";
        delete n;
        return;
    }

    cout << "Customer ID: ";
    n->customerID = getInt();

    if (!customerExists(n->customerID)) {
        cout << "Customer Not Found!\n";
        delete n;
        return;
    }

    cout << "Device ID: ";
    n->deviceID = getInt();

    bool found = false;

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].id == n->deviceID &&
            devices[i].customerID == n->customerID) {
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Device Not Found for This Customer!\n";
        delete n;
        return;
    }

    cout << "Description: ";
    n->description = getText();

    cout << "Charges: ";
    cin >> n->charges;

    n->status = "Pending";
    n->next = NULL;

    if (repairHead == NULL) repairHead = n;
    else {
        Repair* t = repairHead;
        while (t->next != NULL) t = t->next;
        t->next = n;
    }

    pushRepair(n->id);

    cout << "Repair Added!\n";
}

void viewRepairs() {
    Repair* t = repairHead;

    if (t == NULL) {
        cout << "No Repairs!\n";
        return;
    }

    while (t != NULL) {
        cout << "\nRepair ID: " << t->id;
        cout << "\nCustomer ID: " << t->customerID;
        cout << "\nDevice ID: " << t->deviceID;
        cout << "\nDescription: " << t->description;
        cout << "\nStatus: " << t->status;
        cout << "\nCharges: " << t->charges << "\n";
        t = t->next;
    }
}

void searchRepair() {
    int id;

    cout << "Repair ID: ";
    id = getInt();

    Repair* t = repairHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "Description: " << t->description;
            cout << "\nStatus: " << t->status;
            cout << "\nCharges: " << t->charges << "\n";
            return;
        }
        t = t->next;
    }

    cout << "Not Found!\n";
}

void updateRepair() {
    int id;

    cout << "Repair ID: ";
    id = getInt();

    Repair* t = repairHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "New Status: ";
            t->status = getText();

            cout << "New Charges: ";
            cin >> t->charges;

            cout << "Updated!\n";
            return;
        }
        t = t->next;
    }

    cout << "Not Found!\n";
}

void removeFromStack(int id) {
    int temp[MAX], newTop = -1;

    for (int i = 0; i <= top; i++) {
        if (repairStack[i] != id)
            temp[++newTop] = repairStack[i];
    }

    top = newTop;

    for (int i = 0; i <= top; i++)
        repairStack[i] = temp[i];
}

void deleteRepair() {
    int id;

    cout << "Repair ID: ";
    id = getInt();

    Repair* t = repairHead;
    Repair* p = NULL;

    while (t != NULL && t->id != id) {
        p = t;
        t = t->next;
    }

    if (t == NULL) {
        cout << "Not Found!\n";
        return;
    }

    if (p == NULL) repairHead = t->next;
    else p->next = t->next;

    removeFromStack(id);

    delete t;
    cout << "Deleted!\n";
}

void latestRepair() {
    int id = peekRepair();

    if (id == -1) {
        cout << "Stack Empty!\n";
        return;
    }

    cout << "Latest Repair ID: " << id << "\n";

    Repair* t = repairHead;

    while (t != NULL) {
        if (t->id == id) {
            cout << "Description: " << t->description;
            cout << "\nStatus: " << t->status << "\n";
            return;
        }
        t = t->next;
    }
}

void cancelLatestRepair() {
    int id = popRepair();

    if (id == -1) {
        cout << "Stack Empty!\n";
        return;
    }

    Repair* t = repairHead;
    Repair* p = NULL;

    while (t != NULL && t->id != id) {
        p = t;
        t = t->next;
    }

    if (t != NULL) {
        if (p == NULL) repairHead = t->next;
        else p->next = t->next;

        delete t;
    }

    cout << "Latest Repair Cancelled!\n";
}

void recentRepairs() {
    if (top == -1) {
        cout << "Stack Empty!\n";
        return;
    }

    cout << "\n--- RECENT REPAIRS ---\n";

    for (int i = top; i >= 0; i--)
        cout << "Repair ID: " << repairStack[i] << "\n";
}

void repairMenu() {
    int c;

    do {
        cout << "\n--- REPAIR MANAGEMENT ---\n";
        cout << "1. Add Repair\n2. View Repairs\n";
        cout << "3. Search Repair\n4. Update Repair\n";
        cout << "5. Delete Repair\n6. Latest Repair (Peek)\n";
        cout << "7. Cancel Latest (Pop)\n";
        cout << "8. Recent History (Display)\n";
        cout << "9. Back\n";

        cout << "Choice: ";
        c = getInt();

        switch (c) {
            case 1: addRepair(); break;
            case 2: viewRepairs(); break;
            case 3: searchRepair(); break;
            case 4: updateRepair(); break;
            case 5: deleteRepair(); break;
            case 6: latestRepair(); break;
            case 7: cancelLatestRepair(); break;
            case 8: recentRepairs(); break;
        }
    } while (c != 9);
}

// MODULE 2 MENU

void devicePartMenu() {
    int c;

    do {
        cout << "\n--- DEVICE & SPARE PARTS ---\n";
        cout << "1. Device Management\n";
        cout << "2. Spare Parts Management\n";
        cout << "3. Back\n";

        cout << "Choice: ";
        c = getInt();

        switch (c) {
            case 1: deviceMenu(); break;
            case 2: partMenu(); break;
        }
    } while (c != 3);
}

// MAIN

int main() {
    int choice;

    loadSampleData();

    do {
        cout << "\n====================================\n";
        cout << " COMPUTER REPAIR MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Customer Management\n";
        cout << "2. Device & Spare Parts Management\n";
        cout << "3. Repair & Service Management\n";
        cout << "4. Exit\n";

        cout << "Enter Choice: ";
        choice = getInt();

        switch (choice) {
            case 1: customerMenu(); break;
            case 2: devicePartMenu(); break;
            case 3: repairMenu(); break;
            case 4: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}

