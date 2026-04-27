#include <iostream>
#include <stdlib.h>
#include <bits/stdc++.h>
#include <fstream>
#include <sstream>
const int infinity = INT_MAX;
using namespace std;

// Pizza Shop Ordering Management System - API Version
// Defining Data Types

struct customer
{
    int age;
    string name;
    string dishname;
    int quantity;
    double bill;

    customer() {}

    customer(int age, string name, int quantity, string dishname, double bill)
    {
        this->age = age;
        this->name = name;
        this->dishname = dishname;
        this->quantity = quantity;
        this->bill = bill;
    }
};

struct takeAwayCustomer
{
    customer customer_data;
    takeAwayCustomer *next = NULL;

    takeAwayCustomer(int age, string name, int quantity, string dishname, double bill)
    {
        this->customer_data = customer(age, name, quantity, dishname, bill);
    }
};

struct dineInCustomer
{
    customer customer_data;
    dineInCustomer *next = NULL;

    dineInCustomer(int age, string name, int quantity, string dishname, double bill)
    {
        this->customer_data = customer(age, name, quantity, dishname, bill);
    }
};

struct homeDeliveryCustomer
{
    customer customer_data;
    string address;
    double deliveryCharges;
    int distanceDelivery;
    struct homeDeliveryCustomer *next = NULL;

    homeDeliveryCustomer(int age, string name, int quantity, string dishname, double bill, string address, double deliveryCharges, int distanceDelivery)
    {
        this->customer_data = customer(age, name, quantity, dishname, bill);
        this->address = address;
        this->deliveryCharges = deliveryCharges;
        this->distanceDelivery = distanceDelivery;
    }
};

struct Restaurant
{
    string shopName;
    string *menu;
    int *price;
    string address;
    takeAwayCustomer *nextTakeAwayCustomer = NULL;
    dineInCustomer *nextDineInCustomer = NULL;
    homeDeliveryCustomer *nextHomeDeliveryCustomer = NULL;
};

// Globally declaring the pizza Shop's pointer
Restaurant *myPizzaShop = NULL;

// Globally Declaring the Current Customer's Pointers for all three Types
takeAwayCustomer *currentTakeAwayCustomer = NULL;
dineInCustomer *currentDineInCustomer = NULL;
homeDeliveryCustomer *currentHomeDeliveryCustomer = NULL;

// Globally declaring the variables for the total of all the orders in queue!
double total, takeAway, dineIn, homeDelivery;
// Globally declaring the variables for the total of all the orders served!
double servedTotal;

// ServedCustomer AVL Tree Structure
struct servedCustomer
{
    int age;
    string name;
    int quantity;
    string dishname;
    double bill;
    string customerType;
    servedCustomer *left;
    servedCustomer *right;

    servedCustomer(int age, string name, int quantity, string dishname, double bill, string customerType)
    {
        this->age = age;
        this->name = name;
        this->quantity = quantity;
        this->dishname = dishname;
        this->bill = bill;
        this->customerType = customerType;
        this->left = NULL;
        this->right = NULL;
    }
};

servedCustomer *root = NULL;

// Utility Functions
int isEmpty(servedCustomer *root)
{
    return root == NULL;
}

int height(servedCustomer *root)
{
    if (!root)
        return 0;
    return max(height(root->left), height(root->right)) + 1;
}

int balanceFactor(servedCustomer *root)
{
    if (!root)
        return 0;
    return height(root->left) - height(root->right);
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

// AVL Tree Operations
servedCustomer *LLRotation(servedCustomer *root)
{
    servedCustomer *x = root->left;
    servedCustomer *temp = x->right;
    x->right = root;
    root->left = temp;
    return x;
}

servedCustomer *RRRotation(servedCustomer *root)
{
    servedCustomer *x = root->right;
    servedCustomer *temp = x->left;
    x->left = root;
    root->right = temp;
    return x;
}

servedCustomer *LRRotation(servedCustomer *root)
{
    root->left = RRRotation(root->left);
    return LLRotation(root);
}

servedCustomer *RLRotation(servedCustomer *root)
{
    root->right = LLRotation(root->right);
    return RRRotation(root);
}

servedCustomer *insertion(int age, string name, int quantity, string dishname, double bill, string customerType, servedCustomer *root)
{
    servedCustomer *newNode = new servedCustomer(age, name, quantity, dishname, bill, customerType);

    if (root == NULL)
    {
        root = newNode;
    }
    else if (root->name > newNode->name)
    {
        root->left = insertion(age, name, quantity, dishname, bill, customerType, root->left);
    }
    else if (root->name < newNode->name)
    {
        root->right = insertion(age, name, quantity, dishname, bill, customerType, root->right);
    }
    else
    {
        return root; // No duplicates
    }

    int bf = balanceFactor(root);

    if (bf == 2)
    {
        if (root->left->name > newNode->name)
            return LLRotation(root);
        if (root->left->name < newNode->name)
            return LRRotation(root);
    }
    else if (bf == -2)
    {
        if (root->right->name < newNode->name)
            return RRRotation(root);
        if (root->right->name > newNode->name)
            return RLRotation(root);
    }

    return root;
}

servedCustomer *search(servedCustomer *root, string keyName)
{
    if (root == NULL)
        return NULL;
    else if (root->name == keyName)
        return root;
    else if (root->name < keyName)
        return search(root->right, keyName);
    else
        return search(root->left, keyName);
}

// Order Management Functions
string placeOrderTakeAwayCustomer(int age, string name, string dishname, int quantity, double bill)
{
    currentTakeAwayCustomer = new takeAwayCustomer(age, name, quantity, dishname, bill);

    if (myPizzaShop->nextTakeAwayCustomer == NULL)
    {
        myPizzaShop->nextTakeAwayCustomer = currentTakeAwayCustomer;
    }
    else
    {
         // finding the last Node
        takeAwayCustomer *temp = myPizzaShop->nextTakeAwayCustomer;
        takeAwayCustomer* prev = NULL;

        // Traverse until we find a customer with lower priority (younger age)
        while (temp != NULL && temp->customer_data.age >= currentTakeAwayCustomer->customer_data.age)
        {
            prev = temp;
            temp = temp->next;
        }

        if (prev == NULL)
        {
            // Insert at front (new customer is older than head)
            currentTakeAwayCustomer->next = myPizzaShop->nextTakeAwayCustomer;
            myPizzaShop->nextTakeAwayCustomer = currentTakeAwayCustomer;
        }
        else
        {
            // Insert between prev and temp
            prev->next = currentTakeAwayCustomer;
            currentTakeAwayCustomer->next = temp;
        }
    }
    
    return "{\"success\":true,\"message\":\"Order placed for " + name + "\",\"dishname\":\"" + dishname + "\",\"quantity\":" + to_string(quantity) + ",\"bill\":" + to_string(bill) + "}";
}

string serveOrderTakeAwayCustomer()
{
    if (myPizzaShop->nextTakeAwayCustomer == NULL)
    {
        return "{\"success\":false,\"message\":\"No Take Away Customer to Serve\"}";
    }
    else
    {
        takeAwayCustomer *temp = myPizzaShop->nextTakeAwayCustomer;
        if(temp->next != NULL)
            myPizzaShop->nextTakeAwayCustomer = temp->next;
        else
            myPizzaShop->nextTakeAwayCustomer = NULL;

        string customerType = "Take-Away";
        root = insertion(temp->customer_data.age, temp->customer_data.name, temp->customer_data.quantity, 
                        temp->customer_data.dishname, temp->customer_data.bill, customerType, root);

        string result = "{\"success\":true,\"message\":\"Take Away Customer Served: " + temp->customer_data.name + "\"}";
        delete temp;
        return result;
    }
}

string placeOrderDineInCustomer(int age, string name, string dishname, int quantity, double bill)
{
    currentDineInCustomer = new dineInCustomer(age, name, quantity, dishname, bill);

    if (myPizzaShop->nextDineInCustomer == NULL)
    {
        myPizzaShop->nextDineInCustomer = currentDineInCustomer;
    }
    else
    {
        dineInCustomer *temp = myPizzaShop->nextDineInCustomer;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = currentDineInCustomer;
        currentDineInCustomer->next = NULL;
    }
    
    return "{\"success\":true,\"message\":\"Order placed for " + name + "\",\"dishname\":\"" + dishname + "\",\"quantity\":" + to_string(quantity) + ",\"bill\":" + to_string(bill) + "}";
}

string serveOrderDineInCustomer()
{
    if (myPizzaShop->nextDineInCustomer == NULL)
    {
        return "{\"success\":false,\"message\":\"No Dine-In Customer to Serve\"}";
    }
    else
    {
        dineInCustomer *temp = myPizzaShop->nextDineInCustomer;
        if(temp->next != NULL)
            myPizzaShop->nextDineInCustomer = temp->next;
        else
            myPizzaShop->nextDineInCustomer = NULL;

        string customerType = "Dine-In";
        root = insertion(temp->customer_data.age, temp->customer_data.name, temp->customer_data.quantity, 
                        temp->customer_data.dishname, temp->customer_data.bill, customerType, root);

        string result = "{\"success\":true,\"message\":\"Dine-In Customer Served: " + temp->customer_data.name + "\"}";
        delete temp;
        return result;
    }
}

string placeOrderHomeDeliveryCustomer(int age, string name, string dishname, int quantity, double bill, string address, int deliveryCharges, int distanceDelivery)
{
    currentHomeDeliveryCustomer = new homeDeliveryCustomer(age, name, quantity, dishname, bill, address, deliveryCharges, distanceDelivery);

    if (myPizzaShop->nextHomeDeliveryCustomer == NULL)
    {
        myPizzaShop->nextHomeDeliveryCustomer = currentHomeDeliveryCustomer;
    }
    else
    {
        homeDeliveryCustomer *temp = myPizzaShop->nextHomeDeliveryCustomer;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = currentHomeDeliveryCustomer;
        currentHomeDeliveryCustomer->next = NULL;
    }
    
    return "{\"success\":true,\"message\":\"Order placed for " + name + "\",\"dishname\":\"" + dishname + "\",\"quantity\":" + to_string(quantity) + ",\"bill\":" + to_string(bill) + ",\"address\":\"" + address + "\"}";
}

string serveOrderHomeDeliveryCustomer()
{
    if (myPizzaShop->nextHomeDeliveryCustomer == NULL)
    {
        return "{\"success\":false,\"message\":\"No Home Delivery Customer to Serve\"}";
    }
    else
    {
        homeDeliveryCustomer *first = myPizzaShop->nextHomeDeliveryCustomer;

        if (first->next == NULL)
        {
            myPizzaShop->nextHomeDeliveryCustomer = NULL;
            
            string customerType = "Home-Delivery";
            root = insertion(first->customer_data.age, first->customer_data.name, first->customer_data.quantity, 
                            first->customer_data.dishname, first->customer_data.bill, customerType, root);

            string result = "{\"success\":true,\"message\":\"Home Delivery Customer Served: " + first->customer_data.name + "\"}";
            delete first;
            return result;
        }
        else
        {
            homeDeliveryCustomer *s = first->next;
            while(s->next != NULL)
            {
                first = first->next;
                s = s->next;
            }

            first->next = NULL;

            string customerType = "Home-Delivery";
            root = insertion(s->customer_data.age, s->customer_data.name, s->customer_data.quantity, 
                            s->customer_data.dishname, s->customer_data.bill, customerType, root);

            string result = "{\"success\":true,\"message\":\"Home Delivery Customer Served: " + s->customer_data.name + "\"}";
            delete s;
            return result;
        }
    }
}

string serveAllOrders()
{
    int servedCount = 0;
    
    while (myPizzaShop->nextTakeAwayCustomer != NULL)
    {
        serveOrderTakeAwayCustomer();
        servedCount++;
    }
    while (myPizzaShop->nextDineInCustomer != NULL)
    {
        serveOrderDineInCustomer();
        servedCount++;
    }
    while (myPizzaShop->nextHomeDeliveryCustomer != NULL)
    {
        serveOrderHomeDeliveryCustomer();
        servedCount++;
    }
    
    return "{\"success\":true,\"message\":\"All orders served\",\"count\":" + to_string(servedCount) + "}";
}

string getOrdersJSON(string orderType)
{
    string json = "{\"success\":true,\"orders\":[";
    bool first = true;

    if (orderType == "takeaway")
    {
        takeAwayCustomer *temp = myPizzaShop->nextTakeAwayCustomer;
        while (temp != NULL)
        {
            if (!first) json += ",";
            json += "{\"name\":\"" + temp->customer_data.name + "\",\"age\":" + to_string(temp->customer_data.age) + 
                   ",\"dishname\":\"" + temp->customer_data.dishname + "\",\"quantity\":" + to_string(temp->customer_data.quantity) + 
                   ",\"bill\":" + to_string(temp->customer_data.bill) + "}";
            first = false;
            temp = temp->next;
        }
    }
    else if (orderType == "dinein")
    {
        dineInCustomer *temp = myPizzaShop->nextDineInCustomer;
        while (temp != NULL)
        {
            if (!first) json += ",";
            json += "{\"name\":\"" + temp->customer_data.name + "\",\"age\":" + to_string(temp->customer_data.age) + 
                   ",\"dishname\":\"" + temp->customer_data.dishname + "\",\"quantity\":" + to_string(temp->customer_data.quantity) + 
                   ",\"bill\":" + to_string(temp->customer_data.bill) + "}";
            first = false;
            temp = temp->next;
        }
    }
    else if (orderType == "delivery")
    {
        homeDeliveryCustomer *temp = myPizzaShop->nextHomeDeliveryCustomer;
        while (temp != NULL)
        {
            if (!first) json += ",";
            json += "{\"name\":\"" + temp->customer_data.name + "\",\"age\":" + to_string(temp->customer_data.age) + 
                   ",\"dishname\":\"" + temp->customer_data.dishname + "\",\"quantity\":" + to_string(temp->customer_data.quantity) + 
                   ",\"bill\":" + to_string(temp->customer_data.bill) + ",\"address\":\"" + temp->address + 
                   "\",\"deliveryCharges\":" + to_string(temp->deliveryCharges) + "}";
            first = false;
            temp = temp->next;
        }
    }

    json += "]}";
    return json;
}

string getPendingBillsJSON()
{
    takeAway = 0, dineIn = 0, homeDelivery = 0, total = 0;
    
    takeAwayCustomer *p = myPizzaShop->nextTakeAwayCustomer;
    while (p != NULL)
    {
        takeAway += p->customer_data.bill;
        p = p->next;
    }
    
    dineInCustomer *q = myPizzaShop->nextDineInCustomer;
    while (q != NULL)
    {
        dineIn += q->customer_data.bill;
        q = q->next;
    }
    
    homeDeliveryCustomer *r = myPizzaShop->nextHomeDeliveryCustomer;
    while (r != NULL)
    {
        homeDelivery += r->customer_data.bill;
        r = r->next;
    }
    
    total = takeAway + dineIn + homeDelivery;

    return "{\"success\":true,\"takeAway\":" + to_string(takeAway) + ",\"dineIn\":" + to_string(dineIn) + 
           ",\"homeDelivery\":" + to_string(homeDelivery) + ",\"total\":" + to_string(total) + "}";
}

double calculateTotalEarnings(servedCustomer *root)
{
    if(root)
    {
        calculateTotalEarnings(root->left);
        servedTotal += root->bill;
        calculateTotalEarnings(root->right);
    }
    return servedTotal;
}

string getTotalEarningsJSON()
{
    servedTotal = 0;
    double total = calculateTotalEarnings(root);
    return "{\"success\":true,\"totalEarnings\":" + to_string(total) + "}";
}

string searchServedCustomerJSON(string name)
{
    servedCustomer *found = search(root, name);
    if (found == NULL)
    {
        return "{\"success\":false,\"message\":\"No such customer was served\"}";
    }
    else
    {
        return "{\"success\":true,\"customer\":{\"name\":\"" + found->name + "\",\"age\":" + to_string(found->age) + 
               ",\"dishname\":\"" + found->dishname + "\",\"quantity\":" + to_string(found->quantity) + 
               ",\"bill\":" + to_string(found->bill) + ",\"customerType\":\"" + found->customerType + "\"}}";
    }
}

// API Command Handler
void handleAPICommand(string command, string params)
{
    if (command == "PLACE_TAKEAWAY")
    {
        istringstream iss(params);
        string name, dishname;
        int age, quantity, pizzaIndex;
        
        iss >> age >> name >> pizzaIndex >> quantity;
        dishname = myPizzaShop->menu[pizzaIndex];
        double bill = quantity * myPizzaShop->price[pizzaIndex];
        
        cout << placeOrderTakeAwayCustomer(age, name, dishname, quantity, bill) << endl;
    }
    else if (command == "PLACE_DINEIN")
    {
        istringstream iss(params);
        string name, dishname;
        int age, quantity, pizzaIndex;
        
        iss >> age >> name >> pizzaIndex >> quantity;
        dishname = myPizzaShop->menu[pizzaIndex];
        double bill = quantity * myPizzaShop->price[pizzaIndex];
        
        cout << placeOrderDineInCustomer(age, name, dishname, quantity, bill) << endl;
    }
    else if (command == "PLACE_DELIVERY")
    {
        istringstream iss(params);
        string name, dishname, address;
        int age, quantity, pizzaIndex, deliveryCharges, distance;
        
        iss >> age >> name >> pizzaIndex >> quantity >> address >> deliveryCharges >> distance;
        dishname = myPizzaShop->menu[pizzaIndex];
        double bill = quantity * myPizzaShop->price[pizzaIndex] + deliveryCharges;
        
        cout << placeOrderHomeDeliveryCustomer(age, name, dishname, quantity, bill, address, deliveryCharges, distance) << endl;
    }
    else if (command == "SERVE_TAKEAWAY")
    {
        cout << serveOrderTakeAwayCustomer() << endl;
    }
    else if (command == "SERVE_DINEIN")
    {
        cout << serveOrderDineInCustomer() << endl;
    }
    else if (command == "SERVE_DELIVERY")
    {
        cout << serveOrderHomeDeliveryCustomer() << endl;
    }
    else if (command == "SERVE_ALL")
    {
        cout << serveAllOrders() << endl;
    }
    else if (command == "GET_ORDERS")
    {
        cout << getOrdersJSON(params) << endl;
    }
    else if (command == "GET_PENDING_BILLS")
    {
        cout << getPendingBillsJSON() << endl;
    }
    else if (command == "GET_EARNINGS")
    {
        cout << getTotalEarningsJSON() << endl;
    }
    else if (command == "SEARCH_SERVED")
    {
        cout << searchServedCustomerJSON(params) << endl;
    }
    else
    {
        cout << "{\"success\":false,\"message\":\"Unknown command\"}" << endl;
    }
}

int main(int argc, char* argv[])
{
    // Initialize pizza shop
    myPizzaShop = new Restaurant;
    myPizzaShop->shopName = "Quetta";
    myPizzaShop->address = "Located near COMSATS";
    
    myPizzaShop->menu = new string[11]{ "","chickenBiryani", "beefKebab",
        "muttonKarahi", "butterChicken",
        "dalMakhani", "paneerTikka",
        "fishCurry", "vegPulao",
        "grilledSandwich", "chowMein"};
    myPizzaShop->price = new int[11]{0, 2000, 2500, 2400, 2200, 2700, 2000, 2100, 3000, 3000, 2800};

    if (argc < 2)
    {
        cout << "{\"success\":false,\"message\":\"No command provided\"}" << endl;
        return 1;
    }

    string command = argv[1];
    string params = "";
    
    // Combine remaining arguments as parameters
    for (int i = 2; i < argc; i++)
    {
        if (i > 2) params += " ";
        params += argv[i];
    }

    handleAPICommand(command, params);
    return 0;
}