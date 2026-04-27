// terminal version of resturant management system
#include <iostream>
#include <stdlib.h>
#include <bits/stdc++.h>
const int infinity = INT_MAX;
using namespace std;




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
    customer cusotomer;
    takeAwayCustomer *next = NULL;

    takeAwayCustomer(int age, string name, int quantity, string dishname, double bill)
    {
        this->cusotomer = customer(age, name, quantity, dishname, bill);
    }
};

struct dineInCustomer
{
    customer cusotomer;
    dineInCustomer *next = NULL;

    dineInCustomer(int age, string name, int quantity, string dishname, double bill)
    {
        this->cusotomer = customer(age, name, quantity, dishname, bill);
    }
};

struct homeDeliveryCustomer
{

    customer cusotomer;
    string address;
    double deliveryCharges;
    int distanceDelivery;
    struct homeDeliveryCustomer *next = NULL;

    homeDeliveryCustomer(int age, string name, int quantity, string dishname, double bill, string address, double deliveryCharges, int distanceDelivery)
    {
        this->cusotomer = customer(age, name, quantity, dishname, bill);
        this->address = address;
        this->deliveryCharges = deliveryCharges;
        this->distanceDelivery = distanceDelivery;
    }
};

struct Resturant
{

    string shopName;
    string *menu;
    int *price;
    string address;
    takeAwayCustomer *nextTakeAwayCustomer = NULL;
    dineInCustomer *nextDineInCustomer = NULL;
    homeDeliveryCustomer *nextHomeDeliveryCustomer = NULL;
};

// Global
Resturant *myResturant = NULL;

// Global
takeAwayCustomer *currentTakeAwayCustomer = NULL;
dineInCustomer *currentDineInCustomer = NULL;
homeDeliveryCustomer *currentHomeDeliveryCustomer = NULL;

// Globa
double total, takeAway, dineIn, homeDelivery;
double servedTotal;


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

    // Constructor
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

servedCustomer *root = NULL; // Global


int isEmpty(servedCustomer *root)
{
    return root == NULL;
}



void display(servedCustomer *root)
{
    cout << "Name :" << root->name << endl;
    cout << "Age  :" << root->age << endl;
    cout << "Dish :" << root->dishname << endl;
    cout << "Quantity : " << root->quantity << endl;
    cout << "Bill : " << root->bill << endl;
    cout << "Customer Type: " << root->customerType << endl;
}



servedCustomer *displayAllServedOrders(servedCustomer *root)
{

    if (root)
    {
        displayAllServedOrders(root->left);
        display(root);
        displayAllServedOrders(root->right);
    }

    return root;
}

// Height of servedCustomer tree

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

// Maximum of two integers as a helper function for height
int max(int a, int b)
{
    return (a > b) ? a : b;
}

// Searching in servedCustomer tree

servedCustomer *search(servedCustomer *root, string keyName)
{
    if (root == NULL)
    {
        return NULL;
    }
    else if (root->name == keyName)
    {
        return root;
    }
    else if (root->name < keyName)
    {
        return search(root->right, keyName);
    }
    else if (root->name > keyName)
    {
        return search(root->left, keyName);
    }

    return root;
}

// Finding Minimum Node of servedCustomer tree

servedCustomer *maxservedCustomer(servedCustomer *root)
{
    // Minimum Node is Present in the most Right Node

    servedCustomer *p = root;
    servedCustomer *temp = NULL;

    while (p != NULL)
    {
        temp = p;
        p = p->left;
    }

    return temp;
}

// Balancing the ServedCustomer's Tree thorugh AVL Rotations

// LL Rotation
servedCustomer *LLRotation(servedCustomer *root)
// rotate wese right per krna hai!
{
    // saving the new root and the lost element in case of rotation
    servedCustomer *x = root->left;
    servedCustomer *temp = x->right;

    // Performing rotation
    x->right = root;
    root->left = temp;

    // updating the root
    root = x;
    // returning the root
    return x;
}

// RR Rotation
servedCustomer *RRRotation(servedCustomer *root)
{
    // rotate wese left per krna hai!
    servedCustomer *x = root->right;
    servedCustomer *temp = x->left;

    // ye hogi rotation
    x->left = root;
    root->right = temp;

    // updating the root
    root = x;

    
    return x;
}

// LR Rotation
servedCustomer *LRRotation(servedCustomer *root)
{
    root->left = RRRotation(root->left);
    return LLRotation(root);
}

// RL Rotation
servedCustomer *RLRotation(servedCustomer *root)
{
    root->right = LLRotation(root->right);
    return RRRotation(root);
}

//  INSERTION in servedCustomer Tree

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
        cout << "No duplicates Values are Allowed " << endl;
        return root;
    }

    int bf = balanceFactor(root);

    if (bf == 2)
    {
        // LL
        if (root->left->name > newNode->name)
        {
            return LLRotation(root);
        }

        // LR
        if (root->left->name < newNode->name)
        {
            return LRRotation(root);
        }
    }
    else if (bf == -2)
    {
        // RR
        if (root->right->name < newNode->name)
        {
            return RRRotation(root);
        }

        // RL
        if (root->right->name > newNode->name)
        {
            return RLRotation(root);
        }
    }

    return root; // in case there is no need of rotation
}

servedCustomer *deleteNode(servedCustomer *root, string key)
{
    if (root == NULL)
        return root;
    else if (key < root->name)
        root->left = deleteNode(root->left, key);
    else if (key > root->name)
        root->right = deleteNode(root->right, key);
    else
    {
        // if deleteroot has one child or zero child
        if ((root->left == NULL) || (root->right == NULL))
        {
            servedCustomer *temp = root->left ? root->left : root->right;

            if (temp == NULL)
            {
                temp = root;
                root = NULL;
            }
            else
                *root = *temp;
            delete (temp);
        }
        else
        {
            // if deleteroot has two or more childs
            servedCustomer *temp = maxservedCustomer(root->right);
            root->name = temp->name;
            root->right = deleteNode(root->right, temp->name);
        }
    }

    if (root == NULL)
        return root;

    // getting the balance factor
    int balance = balanceFactor(root);

    // LEFT LEFT CASE
    if (balance > 1 && key < root->left->name)
        return LLRotation(root);

    // LEFT RIGHT CASE
    if (balance > 1 && key > root->left->name)
    {
        root->left = LLRotation(root->left);
        return LRRotation(root);
    }

    // RIHGT RIGHT CASE
    if (balance < -1 && key > root->right->name)
        return RRRotation(root);

    // RIGHT LEFT CASE
    if (balance < -1 && key < root->right->name)
    {
        return RLRotation(root);
    }

    return root;
}

void deleteAllServedCustomers(servedCustomer *root)
{

    while (root)
    {
        root = deleteNode(root, root->name);
    }

    cout << "The Served Customer's List is Cleared " << endl;
}


void placeOrderTakeAwayCustomer(int age, string name, string dishname, int quantity, double bill)
{
   
    currentTakeAwayCustomer = new takeAwayCustomer(age, name, quantity, dishname, bill);

    if (myResturant->nextTakeAwayCustomer == NULL)
    {
       
        myResturant->nextTakeAwayCustomer = currentTakeAwayCustomer;
    }
    else
    {
       
        takeAwayCustomer *temp = myResturant->nextTakeAwayCustomer;
        takeAwayCustomer* prev = NULL;

       
        while (temp != NULL && temp->cusotomer.age >= currentTakeAwayCustomer->cusotomer.age)
        {
            prev = temp;
            temp = temp->next;
        }

        if (prev == NULL)
        {
          
            currentTakeAwayCustomer->next = myResturant->nextTakeAwayCustomer;
            myResturant->nextTakeAwayCustomer = currentTakeAwayCustomer;
        }
        else
        {
            
            prev->next = currentTakeAwayCustomer;
            currentTakeAwayCustomer->next = temp;
        }
    
}
    cout << "Your Order has been Placed MR/MRS " << name << " and your order is " << dishname << " with " << quantity << " quantity and total bill is " << bill << endl;
}

void serveOrderTakeAwayCustomer()
{
    if (myResturant->nextTakeAwayCustomer == NULL)
    {
        cout << "No Take Away Customer to Serve" << endl;
    }
    else
    {
       
        takeAwayCustomer *temp = myResturant->nextTakeAwayCustomer;
       
        if(temp->next != NULL){
            myResturant->nextTakeAwayCustomer = temp->next;
        }
        else{
            myResturant->nextTakeAwayCustomer = NULL;
        }
        
        cout << "Take Away Customer Served : " << temp->cusotomer.name << endl;

        string customerType = "Take-Away";
       
        root = insertion(temp->cusotomer.age, temp->cusotomer.name, temp->cusotomer.quantity, temp->cusotomer.dishname, temp->cusotomer.bill, customerType, root);

        delete temp; 
    }
}

//  (FIFO) (QUEUE)

void placeOrderDineInCustomer(int age, string name, string dishname, int quantity, double bill)
{
   
    currentDineInCustomer = new dineInCustomer(age, name, quantity, dishname, bill);

    if (myResturant->nextDineInCustomer == NULL)
    {
       
        myResturant->nextDineInCustomer = currentDineInCustomer;
    }
    else
    {
       
        dineInCustomer *temp = myResturant->nextDineInCustomer;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = currentDineInCustomer;
        currentDineInCustomer->next = NULL;
    }
    cout << "Your Order has been Placed MR/MRS " << name << " and your order is " << dishname << " with " << quantity << " quantity and total bill is " << bill << endl;
}

void serveOrderDineInCustomer()
{
    if (myResturant->nextDineInCustomer == NULL)
    {
        cout << "No Dine-In Customer to Serve" << endl;
    }
    else
    {
       
        dineInCustomer *temp = myResturant->nextDineInCustomer;
        if(temp->next != NULL){
            myResturant->nextDineInCustomer = temp->next;
        }
        else{
            myResturant->nextDineInCustomer = NULL;
        }

        cout << "Dine-In Customer Served : " << temp->cusotomer.name << endl;

        string customerType = "Dine-In";
        root = insertion(temp->cusotomer.age, temp->cusotomer.name, temp->cusotomer.quantity, temp->cusotomer.dishname, temp->cusotomer.bill, customerType, root);

        delete temp; 
    }
}

// (LIFO)(Stack)

void placeOrderHomeDeliveryCustomer(int age, string name, string dishname, int quantity, double bill, string address, int deliveryCharges, int distanceDelivery)
{
    
    currentHomeDeliveryCustomer = new homeDeliveryCustomer(age, name, quantity, dishname, bill, address, deliveryCharges, distanceDelivery);

    if (myResturant->nextHomeDeliveryCustomer == NULL)
    {
       
        myResturant->nextHomeDeliveryCustomer = currentHomeDeliveryCustomer;
    }
    else
    {
       
        homeDeliveryCustomer *temp = myResturant->nextHomeDeliveryCustomer;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = currentHomeDeliveryCustomer;
        currentHomeDeliveryCustomer->next = NULL;
    }
    cout << "Your Order has been Placed MR/MRS " << name << " and your order is " << dishname << " with " << quantity << " quantity and total bill is " << bill << endl;
}

void serveOrderHomeDeliveryCustomer()
{
    if (myResturant->nextHomeDeliveryCustomer == NULL)
    {
        cout << "No Home Delivery Customer to Serve" << endl;
    }
    else
    {

        
        homeDeliveryCustomer *first = myResturant->nextHomeDeliveryCustomer;

        if (first->next == NULL)
        {

            myResturant->nextHomeDeliveryCustomer = NULL;

            cout << "Home Delivery Customer Served : " << first->cusotomer.name << endl;
            string customerType = "Home-Delivery Customer";
            root = insertion(first->cusotomer.age, first->cusotomer.name, first->cusotomer.quantity, first->cusotomer.dishname, first->cusotomer.bill, customerType, root);

            delete (first);
        }
        else {
            homeDeliveryCustomer *s = first->next;
            while(s->next !=NULL){
                first = first->next;
                s = s->next;
            }

            first->next = NULL;

            cout << "Home Delivery Customer Served : " << s->cusotomer.name << endl;
            string customerType = "Home-Delivery Customer";
            root = insertion(s->cusotomer.age, s->cusotomer.name, s->cusotomer.quantity, s->cusotomer.dishname, s->cusotomer.bill, customerType, root);

            // deleting the node

            delete (s);
        }

    
    }
}

// It will serve all the waiting orders

void serveAllOrders()
{

    while (myResturant->nextTakeAwayCustomer != NULL)
    {
        serveOrderTakeAwayCustomer();
    }
    while (myResturant->nextDineInCustomer != NULL)
    {
        serveOrderDineInCustomer();
    }
    while (myResturant->nextHomeDeliveryCustomer != NULL)
    {
        serveOrderHomeDeliveryCustomer();
    }
}

void displayAllOrdersTakeAwayCustomers()
{
    if (myResturant->nextTakeAwayCustomer == NULL)
    {
        cout << "There is no Order for Walking Customer till yet" << endl;
    }
    else
    {
        takeAwayCustomer *traversal = myResturant->nextTakeAwayCustomer;
        while (traversal != NULL)
        {

            cout << "-----------------------------------------------------" << endl;
            cout << "Take-Away Customer : " << traversal->cusotomer.name << endl;
            cout << "Age : " << traversal->cusotomer.age << endl;
            cout << "Dish Name : " << traversal->cusotomer.dishname << endl;
            cout << "Quantity : " << traversal->cusotomer.quantity << endl;
            cout << "Bill : " << traversal->cusotomer.bill << " RS/_" << endl;
            cout << "-----------------------------------------------------" << endl;

            traversal = traversal->next;
        }
    }
}

void displayAllOrdersHomeDeliveryCustomers()
{
    if (myResturant->nextHomeDeliveryCustomer == NULL)
    {
        cout << "There is no Order for Home Delivery Customer till yet" << endl;
    }
    else
    {
        homeDeliveryCustomer *traversal = myResturant->nextHomeDeliveryCustomer;
        while (traversal != NULL)
        {
            cout << "-----------------------------------------------------" << endl;
            cout << "Home Delivery Customer : " << traversal->cusotomer.name << endl;
            cout << "Age : " << traversal->cusotomer.age << endl;
            cout << "Dish Name : " << traversal->cusotomer.dishname << endl;
            cout << "Quantity : " << traversal->cusotomer.quantity << endl;
            cout << "Delivery Distance : " << traversal->deliveryCharges << "KM"<<endl;
            cout << "Delivery Charges : " << traversal->distanceDelivery << endl;
            cout << "Bill : " << traversal->cusotomer.bill << " RS/_" << endl;
            cout << "Delivery Address : " << traversal->address << endl;
            cout << "-----------------------------------------------------" << endl;

            traversal = traversal->next;
        }
    }
}

void displayAllOrdersDineInCustomers()
{
    if (myResturant->nextDineInCustomer == NULL)
    {
        cout << "There is no Order for Dine-In Customer till yet" << endl;
    }
    else
    {
        dineInCustomer *traversal = myResturant->nextDineInCustomer;
        while (traversal != NULL)
        {
            cout << "-----------------------------------------------------" << endl;
            cout << "Walking Customer : " << traversal->cusotomer.name << endl;
            cout << "Age : " << traversal->cusotomer.age << endl;
            cout << "Dish Name : " << traversal->cusotomer.dishname << endl;
            cout << "Quantity : " << traversal->cusotomer.quantity << endl;
            cout << "Bill : " << traversal->cusotomer.bill << " RS/_" << endl;
            cout << "-----------------------------------------------------" << endl;

            traversal = traversal->next;
        }
    }
}

void displayAllOrders()
{

    cout << "The Take-Away Customers Are :" << endl;
    displayAllOrdersTakeAwayCustomers();

    cout << "The Dine-IN Customers Are :" << endl;
    displayAllOrdersDineInCustomers();

    cout << "The Home Delivery Customers Are :" << endl;
    displayAllOrdersHomeDeliveryCustomers();
}

void totalbillofPendingOrders()
{
    takeAwayCustomer *p = myResturant->nextTakeAwayCustomer;
    while (p != NULL)
    {
        takeAway += p->cusotomer.bill;
        p = p->next;
    }
    dineInCustomer *q = myResturant->nextDineInCustomer;
    while (q != NULL)
    {
        dineIn += q->cusotomer.bill;
        q = q->next;
    }
    homeDeliveryCustomer *r = myResturant->nextHomeDeliveryCustomer;
    while (r != NULL)
    {
        homeDelivery += r->cusotomer.bill;
        r = r->next;
    }
    total = takeAway + dineIn + homeDelivery;

    cout << "The total bill of pending orders for Take-Away customers are : " << takeAway << " RS/_" << endl;
    cout << "The total bill of pending orders for Dine-In customers are : " << dineIn << " RS/_" << endl;
    cout << "The total bill of pending orders for Delivery customers are : " << homeDelivery << " RS/_" << endl;
    cout << "The Total orders pending are : " << total << " RS/_" << endl;
}

double calculateTotalServedEarnings(servedCustomer *root){

    if(root){
        calculateTotalServedEarnings(root->left);
        servedTotal += root->bill;
        calculateTotalServedEarnings(root->right);
    }

    return servedTotal;
}

                       
string deliveryPoints[] = {"PizzaSHOP", "Chauburji", "Shadman", "Islampura", "JoharTown", "Anarkali"};

// first is vertex  second is the distance 

vector<vector<pair<int, int>>> deliveryMap = {

   
    {{1, 2}, {2, 3}, {3, 5}, {5, 4}}, 
    {{0, 2}, {5, 1}},                 
    {{0, 3}, {3, 1}},                
    {{0, 5}, {4, 2}, {5, 2}, {2, 1}},
    {{3, 2}, {5, 2}},                 
    {{0, 4}, {1, 1},{3,2} ,{4, 2}}         

};

vector<int> dijkstra(int sourceNode)
{
    vector<int> distance(6, infinity);
    set<pair<int, int>> s;
    distance[sourceNode] = 0; // 
    s.insert(make_pair(0, sourceNode));

    while (!s.empty())
    {
        auto top = *(s.begin());
        int u = top.first;  //   current weight
        int v = top.second; //  current vertex

        s.erase(s.begin());

        // traversing the adjacency list of v
        for (auto child : deliveryMap[v])
        {
            int childVertex = child.first;
            int childWeight = child.second;

            if (u + childWeight < distance[childVertex])
            {
                distance[childVertex] = u + childWeight;
                s.insert(make_pair(distance[childVertex], childVertex));
            }
        }
    }

    return distance;
}
int main() {
    
    myResturant = new Resturant;

    myResturant->shopName = " Quetta Cafe ";

    myResturant->address = "Liberty Chowk, Lahore";

    
     myResturant->menu = new string[11]{"",
        "chickenBiryani", "beefKebab",
        "muttonKarahi", "butterChicken",
        "dalMakhani", "paneerTikka",
        "fishCurry", "vegPulao",
        "grilledSandwich", "chowMein"};


    
    myResturant->price = new int[11]{0, 2000, 2500, 2400, 2200, 2700, 2000, 2100, 3000, 3000, 2800};

    int option = -99;

    do {
        cout << "\n================== Welcome to " << myResturant->shopName << " ==================\n";
        cout << "Located at " << myResturant->address << "\n";
        cout << "---------------------------------------------------------------\n";
        cout << "Main Menu:\n";
        cout << "1. View Menu\n";
        cout << "2. Place Order\n";
        cout << "3. Serve Order\n";
        cout << "4. Display Pending Orders\n";
        cout << "5. Display Served Orders\n";
        cout << "6. Billing Information\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> option;

        if (option == 1) {
            cout << "\n================== MENU ==================\n";
            for (int i = 1; i <= 10; i++) {
                cout << i << ". " << myResturant->menu[i] << " - " << myResturant->price[i] << " RS/_" << endl;
            }
        }

        else if (option == 2) {
            int subOption;
            cout << "\n== Place Order Menu ==\n";
            cout << "1. Take-Away Customer\n";
            cout << "2. Home Delivery Customer\n";
            cout << "3. Dine-In Customer\n";
            cout << "Enter your choice: ";
            cin >> subOption;

            int age, quantity, dishIndex;
            string name, address;
            double bill;

            switch (subOption) {
                case 1:
                    cout << "Enter the name of the customer: ";
                    cin >> name;
                    cout << "Enter the age of the customer: ";
                    cin >> age;
                    cout << "Enter the quantity of the dish: ";
                    cin >> quantity;
                    cout << "Enter the option for the dish : ";
                    cin >> dishIndex;

                    if (dishIndex>= 1 && dishIndex<= 10) {
                        bill = quantity * myResturant->price[dishIndex];
                        placeOrderTakeAwayCustomer(age, name, myResturant->menu[dishIndex], quantity, bill);
                    } else {
                        cout << "Invalid pizza option." << endl;
                    }
                    break;

                case 2: {
                    vector<int> distanceFromShop = dijkstra(0);

                    int optionDelivery = -999;
                    do {
                        cout << "The delivery is available for following Areas : " << endl;
                        for (int i = 1; i <= 5; i++) {
                            cout << i << ". " << deliveryPoints[i] << " (Distance: " << distanceFromShop[i] << " KM)" << endl;
                        }
                        cout << "Enter your option (0 to 5): ";
                        cin >> optionDelivery;
                        if (!(optionDelivery >= 0 && optionDelivery <= 5)) {
                            cout << "Invalid delivery option. Please choose between 0 and 5." << endl;
                        }
                    } while (!(optionDelivery >= 0 && optionDelivery <= 5));

                    address = deliveryPoints[optionDelivery];

                    cout << "Enter the name of the customer: ";
                    cin >> name;
                    cout << "Enter the age of the customer: ";
                    cin >> age;
                    cout << "Enter the quantity of the pizza: ";
                    cin >> quantity;
                    cout << "Enter the option for the pizza: ";
                    cin >> dishIndex
    ;

                    if (dishIndex >= 1 && dishIndex<= 10) {
                        int deliveryChargesPerKM = 50;
                        int deliveryCharges = deliveryChargesPerKM * distanceFromShop[optionDelivery];
                        bill = (quantity * myResturant->price[dishIndex]) + deliveryCharges;

                        int distanceFromTheShop = distanceFromShop[optionDelivery];
                        placeOrderHomeDeliveryCustomer(age, name, myResturant->menu[dishIndex], quantity, bill, address, deliveryCharges, distanceFromTheShop);
                    } else {
                        cout << "Invalid pizza option." << endl;
                    }
                } break;

                case 3:
                    cout << "Enter the name of the customer: ";
                    cin >> name;
                    cout << "Enter the age of the customer: ";
                    cin >> age;
                    cout << "Enter the quantity of the pizza: ";
                    cin >> quantity;
                    cout << "Enter the option for the pizza: ";
                    cin >> dishIndex;

                    if (dishIndex>= 1 && dishIndex<= 10) {
                        bill = quantity * myResturant->price[dishIndex];
                        placeOrderDineInCustomer(age, name, myResturant->menu[dishIndex], quantity, bill);
                    } else {
                        cout << "Invalid pizza option." << endl;
                    }
                    break;

                default:
                    cout << "Invalid option.\n";
            }
        }

        else if (option == 3) {
            int subOption;
            cout << "\n== Serve Order Menu ==\n";
            cout << "1. Take-Away\n2. Home Delivery\n3. Dine-In\n4. Serve All Orders\nEnter your choice: ";
            cin >> subOption;

            switch (subOption) {
                case 1: serveOrderTakeAwayCustomer(); break;
                case 2: serveOrderHomeDeliveryCustomer(); break;
                case 3: serveOrderDineInCustomer(); break;
                case 4: serveAllOrders(); break;
                default: cout << "Invalid option.\n";
            }
        }

        else if (option == 4) {
            int subOption;
            cout << "\n== Display Pending Orders ==\n";
            cout << "1. Take-Away\n2. Home Delivery\n3. Dine-In\n4. All Pending Orders\nEnter your choice: ";
            cin >> subOption;

            switch (subOption) {
                case 1: displayAllOrdersTakeAwayCustomers(); break;
                case 2: displayAllOrdersHomeDeliveryCustomers(); break;
                case 3: displayAllOrdersDineInCustomers(); break;
                case 4: displayAllOrders(); break;
                default: cout << "Invalid option.\n";
            }
        }

        else if (option == 5) {
            int subOption;
            cout << "\n== Served Orders Menu ==\n";
            cout << "1. Display All Served Orders\n";
            cout << "2. Search Served Order by Name\n";
            cout << "3. Clear Served Orders List\n";
            cin >> subOption;

            if (subOption == 1) {
                if (isEmpty(root)) {
                    cout << "No Served Customer yet.\n";
                } else {
                    displayAllServedOrders(root);
                }
            } else if (subOption == 2) {
                string name;
                cout << "Enter the name of the customer to search: ";
                cin >> name;
                servedCustomer *searchedCustomer = search(root, name);
                if (searchedCustomer == NULL)
                    cout << "No such Customer was Served.\n";
                else
                    display(searchedCustomer);
            } else if (subOption == 3) {
                deleteAllServedCustomers(root);
                cout << "Served Orders List Cleared.\n";
            } else {
                cout << "Invalid option.\n";
            }
        }

        else if (option == 6) {
            int subOption;
            cout << "\n== Billing Information ==\n";
            cout << "1. Display total bill of Pending Orders\n";
            cout << "2. Display total Earnings from Served Orders\n";
            cin >> subOption;

            if (subOption == 1) {
                totalbillofPendingOrders();
            } else if (subOption == 2) {
                double total = calculateTotalServedEarnings(root);
                cout << "Total Earnings: " << total << " RS/_" << endl;
            } else {
                cout << "Invalid option.\n";
            }
        }

        else if (option == 0) {
            cout << "\n Restaurant Management System -- Terminated\n";
            cout << "Thank you for Using our Services\n";
        }

        else {
            cout << "Invalid main option. Please try again.\n";
        }

        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();

    } while (option != 0);

    // Cleanup
    delete[] myResturant->menu;
    delete[] myResturant->price;
    delete myResturant;
    myResturant = NULL;

    serveAllOrders();
    deleteAllServedCustomers(root);

    return 0;
}