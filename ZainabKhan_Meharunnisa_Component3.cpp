#include <iostream>
#include <string>
using namespace std;

const int destinations = 4;
const int activities = 5;

// Function Prototypes
void ShowMenu();
void ViewDestinations(string dest[], int acc[], int trans[], int food[]);
int LinearSearch(string arr[], int size, string word);
int SelectDestination(string dest[]);
int SelectActivities(int d, int travellers, string act[], int cost[][activities], bool selected[]);
int TransportCost(int d, int travellers, int trans[]);
int AccommodationCost(int d, int travellers, int days, int acc[]);
int FoodCost(int d, int travellers, int days, int food[]);
void LookUpActivityCost(string dest[], string act[], int cost[][activities]);
void PlanTrip(string dest[], string act[], int acc[], int trans[], int food[],
    int cost[][activities], bool selected[]);

int main()
{
    string dest[destinations] = { "Murree", "Hunza", "Swat", "Naran" };
    int acc[destinations] = { 9000, 12000, 8000, 10000 };
    int trans[destinations] = { 4000, 15000, 6000, 8000 };
    int food[destinations] = { 3000, 3000, 2000, 2500 };

    string act[activities] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };

    int cost[destinations][activities] =
    {
        { 500, 1000, 800, 300, 1500 },{ 700, 1200, 1500, 400, 2000 },{ 400, 900, 1000, 350, 1800 },{ 600, 1500, 1200, 300, 2200 }
    };

    bool selected[activities];
    int choice;

    do
    {
        ShowMenu();
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
            PlanTrip(dest, act, acc, trans, food, cost, selected);
        else if (choice == 2)
            ViewDestinations(dest, acc, trans, food);
        else if (choice == 3)
            LookUpActivityCost(dest, act, cost);
        else if (choice == 4)
            cout << "Goodbye" << endl;
        else
            cout << "Invalid choice." << endl;

    } while (choice != 4);

    return 0;
}

// Main Menu
void ShowMenu()
{
    cout << "1. Plan a Trip" << endl;
    cout << "2. View Destinations" << endl;
    cout << "3. Look Up Activity Cost" << endl;
    cout << "4. Exit" << endl;
}

// View Destinations
void ViewDestinations(string dest[], int acc[], int trans[], int food[])
{
    for (int i = 0; i < destinations; i++)
    {
        cout << i++ << dest[i] << endl;
        cout << "Accommodation: Rs " << acc[i] << endl;
        cout << "Transport: Rs. " << trans[i] << endl;
        cout << "Food: Rs " << food[i] << endl;
    }
}

// Linear Search
int LinearSearch(string arr[], int size, string word)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == word)
            return i;
    }
    return -1;
}

// Select Destination
int SelectDestination(string dest[])
{
    int choice;

    for (int i = 0; i < destinations; i++)
        cout << i + 1 << dest[i] << endl;

    cout << "Select destination (1-4): ";
    cin >> choice;

    while (choice < 1 || choice > destinations)
    {
        cout << "Invalid choice, Enter 1-4: ";
        cin >> choice;
    }

    return choice - 1;
}

// Select Activities
int SelectActivities(int dest, int travellers, string act[],
    int cost[][activities], bool selected[])
{
    int choice, total = 0;

    for (int i = 0; i < activities; i++)
        selected[i] = false;

    do
    {
        for (int i = 0; i < activities; i++)
            cout << i + 1 << ". " << act[i] << " = PKR " << cost[dest][i] << endl;

        cout << "0. Finish" << endl;
        cout << "Enter activity: ";
        cin >> choice;

        if (choice >= 1 && choice <= activities)
        {
            int index = choice - 1;

            if (selected[index])
                cout << "Activity already selected" << endl;
            else
            {
                selected[index] = true;
                total += cost[dest][index];
            }
        }
        else if (choice != 0)
            cout << "Invalid choice" << endl;

    } while (choice != 0);

    return total * travellers;
}

// Transport Cost
int TransportCost(int des, int travellers, int trans[])
{
    return travellers * trans[des];
}

// Accommodation Cost
int AccommodationCost(int dest, int travellers, int days, int acc[])
{
    int rooms = travellers / 2;

    if (travellers % 2 != 0)
        rooms++;

    int nights = days - 1;
    return rooms * nights * acc[dest];
}

// Food Cost
int FoodCost(int destination, int travellers, int days, int food[])
{
    return travellers * days * food[destination];
}

// Look Up Activity Cost
void LookUpActivityCost(string dest[], string act[], int cost[][activities])
{

    // WE are using d,a for destination & activity respectively.
    string d, a;

    cout << "The Destination name ";
    cin >> d;
    cout << "Enter activity name ";
    cin >> a;

    int dIndex = LinearSearch(dest, destinations, d);
    int aIndex = LinearSearch(act, activities, a);

    if (dIndex == -1)
        cout << "Destination not found" << endl;

    if (aIndex == -1)
        cout << "Activity not found!" << endl;

    if (dIndex != -1 && aIndex != -1)
        cout << "Activity cost per person RS: " << cost[dIndex][aIndex] << endl;
}

// Plan Trip
void PlanTrip(string dest[], string act[], int acc[], int trans[], int food[],
    int cost[][activities], bool selected[])
{
    int d = SelectDestination(dest);
    int travellers, days, budget;

    cout << "Enter travellers (1-10): ";
    cin >> travellers;

    while (travellers < 1 || travellers > 10)
    {
        cout << "Enter 1-10";
        cin >> travellers;
    }

    cout << "Enter days (1-30)";
    cin >> days;

    while (days < 1 || days > 30)
    {
        cout << "Enter 1-30";
        cin >> days;
    }

    int activity = SelectActivities(d, travellers, act, cost, selected);
    int accommodation = AccommodationCost(d, travellers, days, acc);
    int transport = TransportCost(d, travellers, trans);
    int foodcost = FoodCost(d, travellers, days, food);

    int total = accommodation + transport + foodcost + activity;

    cout << "Enter budget ";
    cin >> budget;

    while (budget <= 0)
    {
        cout << "Enter a positive value ";
        cin >> budget;
    }


    cout << "Destination: " << dest[d] << endl;
    cout << "Travellers: " << travellers << endl;
    cout << "Days: " << days << endl;

    cout << "Activities: ";
    bool avtivityselected = false;

    for (int i = 0; i < activities; i++)
    {
        if (selected[i])
        {
            cout << act[i];
            avtivityselected = true;
        }
    }

    if (!avtivityselected)
        cout << "None";

    cout << "Budget: PKR " << budget << endl;

    cout << "Accommodation cost is: Rs. " << accommodation << endl;
    cout << "Transport cost is: Rs. " << transport << endl;
    cout << "Food cost is: Rs " << food << endl;
    cout << "Activities cost is: Rs. " << activity << endl;
    cout << "Total estimated cost: Rs " << total << endl;

    if (total <= budget)
        cout << "WITHIN BUDGET - remaining Rs " << budget - total << endl;
    else
        cout << "OVER BUDGET - exceeded by Rs " << total - budget << endl;
}