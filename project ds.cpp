#include <iostream>
#include <string>
#include <fstream>
#include <iomanip> 
using namespace std;
class Node
{
private:
    int roomNumber;
    string roomType;
    bool occupied;
    string guestName;
    int extraMattress;
    double foodBill;
    string checkInTime;
    string checkOutTime;
    Node* next;

public:
    Node(int r, string t)
    {
        roomNumber = r;
        roomType = t;
        occupied = false;
        guestName = "-";
        extraMattress = 0;
        foodBill = 0;
        checkInTime = "-";
        checkOutTime = "-";
        next = NULL;
    }

    int getRoomNumber()
    { 
	   return roomNumber;
    }
    string getRoomType() 
	{
	    return roomType; 
	}
    bool isOccupied()
    {
	    return occupied; 
    }
    string getGuestName() 
	{
	    return guestName;
    }
    int getExtraMattress()
    { 
	    return extraMattress; 
	}
    double getFoodBill() 
	{
	    return foodBill; 
	}
    string getCheckInTime() 
	{
	    return checkInTime; 
	}
    string getCheckOutTime() 
	{ 
	    return checkOutTime;
    }
    Node* getNext()
    {
	   return next;
    }
    void setOccupied(bool s) 
	{
	    occupied = s;
    }
    void setGuestName(string n)
    {
	    guestName = n;
    }
    void setExtraMattress(int e) 
	{
	   extraMattress = e; 
	}
    void setFoodBill(double f) 
	{
	    foodBill = f;
    }
    void setCheckInTime(string t) 
	{
	     checkInTime = t; 
	}
    void setCheckOutTime(string t) 
	{
	     checkOutTime = t; 
	}
    void setNext(Node* n)
    {
	    next = n;
    }
    void saveRoom(ofstream &file) 
    {
        file << roomNumber << " " << roomType << " "
             << occupied << " " << extraMattress << " "
             << foodBill << " " << checkInTime << " "
             << checkOutTime << " " << guestName << endl;
    }

    void loadRoom(ifstream &file)
    {
        file >> roomNumber >> roomType >> occupied >> extraMattress >> foodBill >> checkInTime >> checkOutTime;
        file.ignore();
        getline(file, guestName);
    }
};
class QueueNode
{
public:
    string name;
    QueueNode* next;
    string time;
    QueueNode(string n, string t)
    {
        name = n;
        next = NULL;
        time = t;
    }
};

class Queue
{
public:
    QueueNode* front;
    QueueNode* rear;
    Queue() 
    {
        front = rear = NULL;
    }

    void enqueue(string name, string time)
    {
        QueueNode* temp = new QueueNode(name, time);
        if (!rear) 
        {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    string dequeue()
    {
        if (!front)
            return "";

        QueueNode* temp = front;
        string guestName = temp->name;

        front = front->next;
        if (!front)
            rear = NULL;

        delete temp;
        return guestName;
    }

    void show() 
    {
        if (!front) 
        {
            cout << "Waiting list empty\n";
            return;
        }
        QueueNode* t = front;
        cout << "\n===== WAITING LIST =====\n";
        while (t)
        {
            cout << "- " << t->name << " (Added at: " << t->time << ")\n";
            t = t->next;
        }
    }
};
class FoodMenu
{
public:
    string itemName[20];
    int halfPrice[20];
    int fullPrice[20];
    int count;
    FoodMenu()
    {
	  count = 0;
    }
    void addItem(string name, int half, int full)
    {
        itemName[count] = name;
        halfPrice[count] = half;
        fullPrice[count] = full;
        count++;
    }

    double takeOrder(string guestName) 
    {
        int choice, plate, qty;
        char more;
        double total = 0;
        int fullPlates = 0;

        ofstream history("food_history.txt", ios::app);
        history << "\nGuest: " << guestName << endl;

        do
        {
            cout << "\n====== FOOD MENU ======\n";
            for (int i = 0; i < count; i++) 
            {
                cout << i + 1 << ". " << itemName[i]
                     << 	 		 		" | Half: Rs " << halfPrice[i]
                     <<						" | Full: Rs " << fullPrice[i] << endl;
            }

            cout << "Select item: ";
            cin >> choice;
            cout << "1. Half Plate" << endl;
            cout << "2. Full Plate" << endl;
            cout << "Choose: ";
            cin >> plate;
            cout << "Quantity: ";
            cin >> qty;  

            double price = (plate == 1) ? halfPrice[choice - 1] : fullPrice[choice - 1];

            if (plate == 2)
                fullPlates += qty;
                total += price * qty;
            history << itemName[choice - 1]
			        << " x" << qty << " Rs " 
			        << price * qty << endl;

        
            cout << "More items? (y/n): ";
            cin >> more;
        } while (more == 'y' || more == 'Y');

        char coupon;
        cout << "Apply Coupon? (y/n): ";
        cin >> coupon;
        if (coupon == 'y' || coupon == 'Y') 
        {
            total -= 100;
            cout << "Coupon Applied: Rs 100 OFF\n";
        }

        history << "Total Food Bill: Rs " << total << endl;
        history.close();
        return total;
    }
};
class Hotel 
{
private:
    Node* head;
    Queue waiting;

public:
    Hotel() 
    {
        head = NULL;
        createRooms();
        loadFromFile();
    }

    void createRooms() 
    {
        string types[3] = {"Luxury", "Standard", "Economy"};
        Node* temp = NULL;

        for (int i = 1; i <= 10; i++) 
        {
            Node* n = new Node(i, types[i % 3]);
            if (!head)
                head = temp = n;
            else 
            {
                temp->setNext(n);
                temp = n;
            }
        }
    }

    bool login()
    {
        string u, p;
        cout << "Username: ";
        cin >> u;
        cout << "Password: ";
        cin >> p;
        return (u == "bscs3" && p == "admin486");
    }
    void showAvailable()
    {
        Node* t = head;
        cout<< "\n===== ROOMS STATUS =====\n";
        cout<< left << setw(12) << "Room No"
            << setw(12) << "Type"
            << setw(12) << "Occupied"
            << setw(15) << "Guest Name"
            <<setw(12) << "Extra Mattress"
            <<setw(12) << "Food Bill" << endl;
        cout<< string(70, '-') << endl;
        while (t) 
        {
            cout << left << setw(12) << t->getRoomNumber()
                 << setw(12) << t->getRoomType()
                 << setw(12) << (t->isOccupied() ? "Yes" : "No")
                 << setw(15) << t->getGuestName()
                 << setw(12) << t->getExtraMattress()
                 << setw(12) << t->getFoodBill() << endl;
            t = t->getNext();
        }
    }
    string getTime()
    {
        string time;
        cout << "Enter current time (HH:MM): ";
        cin >> time;
        return time;
    }
    void checkIn() 
    {
        string name;
        cin.ignore();
        cout << "Guest Name: ";
        getline(cin, name);

        char moreRooms;
        do
        {
            showAvailable();
            int room;
            cout << "Enter Room Number: ";
            cin >> room;

            Node* t = head;
            bool booked = false;
            while (t)
            {
                if (t->getRoomNumber() == room && !t->isOccupied())
                {
                    t->setOccupied(true);
                    t->setGuestName(name);

                    int mattress;
                    cout << "Extra Mattress? (0 for No, 1 for Yes): ";
                    cin >> mattress;
                    t->setExtraMattress(mattress);

                    t->setCheckInTime(getTime());

                    char f;
                    cout << "Can you order food? (y/n): ";
                    cin >> f;

                    if (f == 'y' || f == 'Y') 
                    {
                        FoodMenu food;
                        food.addItem("mineral water", 100, 200);
                        food.addItem("Chicken Biryani", 300, 600);
                        food.addItem("Beef Biryani", 550, 1000);
                        food.addItem("Mutton Biryani", 700, 2500);                      
                        food.addItem("Burger", 300, 0);
                        food.addItem("Zinger Burger", 350, 0);
                        food.addItem("Grill Burger", 450, 0);                   
                        food.addItem("Chicken Fajita Pizza", 700, 1500);
                        food.addItem("Chicken Tikka Pizza", 700, 1500);
                        food.addItem("Chicken BBQ Pizza", 700, 1500);
                        food.addItem("Shawarma", 300, 0);
                        food.addItem("Zinger Shawarma", 400, 0);
                        food.addItem("Chicken Cheese Shawarma", 600, 0);
                        food.addItem("Chicken kari", 1000, 2000);
                        food.addItem("mutton kari", 1500, 3000);
                        food.addItem("beef kari", 3000, 4000);
                        food.addItem(" chicken nehri", 1500, 3000);
                        food.addItem("mutton nehari", 3000, 4000);
                        food.addItem("beef  nehari", 2000, 3000);
                        food.addItem("Cold Drinks", 80, 150);
                        t->setFoodBill(food.takeOrder(name));
                    }

                    cout << "Check-in Successful\n";
                    booked = true;
                    break;
                }
                t = t->getNext();
            }

            if (!booked)
            {
                cout << "Room not available, adding to waiting list\n";
                waiting.enqueue(name, getTime());
            }

            cout << "Book another room for this guest? (y/n): ";
            cin >> moreRooms;

        } while (moreRooms == 'y' || moreRooms == 'Y');
    }

    void checkOut()
    {
        int room;
        cout << "Room Number: ";
        cin >> room;

        Node* t = head;
        while (t)
        {
            if (t->getRoomNumber() == room && t->isOccupied())
            {
                t->setCheckOutTime(getTime());
                double roomCharge;

                if (t->getRoomType() == "Luxury")
                    roomCharge = 20000;
                else if (t->getRoomType() == "Standard")
                    roomCharge = 15000;
                else
                    roomCharge = 10000;

                double extraMattressCharge = t->getExtraMattress() * 1000;
                double total = roomCharge + t->getFoodBill() + extraMattressCharge;

                cout << "\n===== CHECK-OUT BILL =====\n";
                cout << "Guest Name       : " << t->getGuestName() << endl;
                cout << "Room Number      : " << t->getRoomNumber() << endl;
                cout << "Room Type        : " << t->getRoomType() << endl;
                cout << "Check-in Time    : " << t->getCheckInTime() << endl;
                cout << "Check-out Time   : " << t->getCheckOutTime() << endl;
                cout << "Extra Mattress   : " << t->getExtraMattress() << endl;
                cout << "Room Charge      : Rs " << roomCharge << endl;
                cout << "Extra Mattress   : Rs " << extraMattressCharge << endl;
                cout << "Food Bill        : Rs " << t->getFoodBill() << endl;
                cout << "-------------------------------\n";
                cout << "Total Bill       : Rs " << total << endl;
                cout << "===============================\n";

                t->setOccupied(false);
                t->setGuestName("-");
                t->setFoodBill(0);
                t->setExtraMattress(0);
                t->setCheckInTime("-");
                t->setCheckOutTime("-"); 
             if (waiting.front != NULL)
           {
               string nextGuest = waiting.dequeue();
               cout << "\ncustomer checkin from waiting list: " << nextGuest << endl;
               t->setOccupied(true);       
               t->setGuestName(nextGuest);  
               cout << "Extra Mattress? (0/1): ";
               int m;
               cin >> m;
               t->setExtraMattress(m);
               t->setCheckInTime(getTime());
               t->setFoodBill(0);
               cout << "Guest " << nextGuest 
                    << "customer checkin successfully from waiting list \n";
}  
                return;
            }
             t = t->getNext();
        }
        cout << "Room not found or not occupied\n";
    }

    void saveToFile() 
    {
        ofstream file("rooms.txt");
        Node* t = head;
        while (t)
        {
            t->saveRoom(file);
            t = t->getNext();
        }
        file.close();
    }

    void loadFromFile() 
    {
        ifstream file("rooms.txt");
        if (!file) return;

        Node* t = head;
        while (t && file)
        {
            t->loadRoom(file);
            t = t->getNext();
        }
        file.close();
    }

    void menu()
    {
        int ch;
        do
        {
            cout << "1.Check In" << endl;
            cout << "2.Check Out" << endl;
            cout << "3.Available Rooms" << endl;
            cout << "4.Waiting List" << endl;
            cout << "0.Exit" << endl;
            cin >> ch;

            switch (ch)
            {
                case 1: checkIn(); break;
                case 2: checkOut(); break;
                case 3: showAvailable(); break;
                case 4: waiting.show(); break;
                case 0: saveToFile(); break;
                default: cout << "Invalid choice!\n"; break;
            }
        } while (ch != 0);
    }
};

int main()
{
    cout << "			HOTEL MANAGEMENT SYSTEM\n";
    cout << "			ADMIN LOGIN\n\n";

    Hotel h;
    while (!h.login())
        cout << "		Incorrect username or password. Try again.\n";

    h.menu();
    return 0;
}
