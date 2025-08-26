#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int SLEEPER_SEATS = 6;
const int RAC_SEATS = 1;
const int WAITING_LIST_SEATS = 1;

struct Passenger
{
    string name;
    int age;
    char gender;
    string berthPreference;
    int seatNumber;
};

struct Ticket
{
    int ticketId;
    Passenger passenger;
    int maxDemand;
    int allocated;
};

class ResourceManager
{
public:
    queue<int> lowerBerthSeats;
    queue<int> upperBerthSeats;
    queue<int> middleBerthSeats;
    queue<int> racSeats;
    queue<int> waitingListSeats;

    ResourceManager()
    {
        int i = 1;
        while (i <= SLEEPER_SEATS)
        {
            lowerBerthSeats.push(i++);
            middleBerthSeats.push(i++);
            upperBerthSeats.push(i++);
        }
        for (int i = 1; i <= RAC_SEATS; i++)
        {
            racSeats.push(i);
        }
        for (int i = 1; i <= WAITING_LIST_SEATS; i++)
        {
            waitingListSeats.push(i);
        }
    }

    bool allocateResource(const string &berthPreference, int &seatNumber)
    {
        if (berthPreference == "LB" && !lowerBerthSeats.empty())
        {
            seatNumber = lowerBerthSeats.front();
            lowerBerthSeats.pop();
            return true;
        }
        if (berthPreference == "MB" && !middleBerthSeats.empty())
        {
            seatNumber = middleBerthSeats.front();
            middleBerthSeats.pop();
            return true;
        }
        if (berthPreference == "UB" && !upperBerthSeats.empty())
        {
            seatNumber = upperBerthSeats.front();
            upperBerthSeats.pop();
            return true;
        }
        return false;
    }

    void deallocateResource(const string &berthPreference, int seatNumber)
    {
        if (berthPreference == "LB")
            lowerBerthSeats.push(seatNumber);
        else if (berthPreference == "MB")
            middleBerthSeats.push(seatNumber);
        else if (berthPreference == "UB")
            upperBerthSeats.push(seatNumber);
    }

    bool allocateRAC(int &seatNumber)
    {
        if (!racSeats.empty())
        {
            seatNumber = racSeats.front();
            racSeats.pop();
            return true;
        }
        return false;
    }

    void deallocateRAC(int seatNumber)
    {
        racSeats.push(seatNumber);
    }

    bool allocateWaitingList(int &seatNumber)
    {
        if (!waitingListSeats.empty())
        {
            seatNumber = waitingListSeats.front();
            waitingListSeats.pop();
            return true;
        }
        return false;
    }

    void deallocateWaitingList(int seatNumber)
    {
        waitingListSeats.push(seatNumber);
    }

    bool isAvailable(const string &berthPreference)
    {
        if (berthPreference == "LB" && !lowerBerthSeats.empty())
            return true;
        if (berthPreference == "MB" && !middleBerthSeats.empty())
            return true;
        if (berthPreference == "UB" && !upperBerthSeats.empty())
            return true;
        return false;
    }

    void printAvailability()
    {
        cout << "Available Sleeper Tickets:- "
             << "Lower Berth:" << lowerBerthSeats.size() << ", Middle Berth:" << middleBerthSeats.size() << ", Upper Berth:" << upperBerthSeats.size() << endl;
        cout << "Available RAC Tickets:" << racSeats.size() << endl;
        cout << "Available Waiting List Tickets:" << waitingListSeats.size() << endl;
        cout << endl;
    }
};

class BankersAlgorithm
{
    ResourceManager &resourceManager;
    int availableLB;
    int availableMB;
    int availableUB;
    int availableRAC;
    int availableWL;

public:
    BankersAlgorithm(ResourceManager &rm) : resourceManager(rm)
    {
        availableLB = rm.lowerBerthSeats.size();
        availableMB = rm.middleBerthSeats.size();
        availableUB = rm.upperBerthSeats.size();
        availableRAC = rm.racSeats.size();
        availableWL = rm.waitingListSeats.size();
    }

    bool isSafeState(vector<Ticket> &tickets, const string &berthPreference, int maxDemand)
    {
        int needLB = max(0, maxDemand - availableLB);
        int needMB = max(0, maxDemand - availableMB);
        int needUB = max(0, maxDemand - availableUB);
        int needRAC = max(0, maxDemand - availableRAC);
        int needWL = max(0, maxDemand - availableWL);

        for (auto &ticket : tickets)
        {
            needLB += ticket.maxDemand - ticket.allocated;
            needMB += ticket.maxDemand - ticket.allocated;
            needUB += ticket.maxDemand - ticket.allocated;
            needRAC += ticket.maxDemand - ticket.allocated;
            needWL += ticket.maxDemand - ticket.allocated;
        }

        if (berthPreference == "LB" && needLB <= availableLB)
            return true;
        if (berthPreference == "MB" && needMB <= availableMB)
            return true;
        if (berthPreference == "UB" && needUB <= availableUB)
            return true;
        if (needRAC <= availableRAC)
            return true;
        if (needWL <= availableWL)
            return true;

        return false;
    }

    void updateResourcesAfterAllocation(const string &berthPreference)
    {
        if (berthPreference == "LB")
            availableLB--;
        else if (berthPreference == "MB")
            availableMB--;
        else if (berthPreference == "UB")
            availableUB--;
        else if (berthPreference == "RAC")
            availableRAC--;
        else if (berthPreference == "WL")
            availableWL--;
    }

    void updateResourcesAfterDeallocation(const string &berthPreference)
    {
        if (berthPreference == "LB")
            availableLB++;
        else if (berthPreference == "MB")
            availableMB++;
        else if (berthPreference == "UB")
            availableUB++;
        else if (berthPreference == "RAC")
            availableRAC++;
        else if (berthPreference == "WL")
            availableWL++;
    }
};

class ReservationSystem
{
    vector<Ticket> tickets;
    int ticketID;
    ResourceManager resourceManager;
    BankersAlgorithm bankersAlgorithm;

public:
    ReservationSystem() : ticketID(1), bankersAlgorithm(resourceManager) {}

    void bookTicket();
    void cancelTicket(int ticketID);
    void printAvailability();
    void printBookedTickets();
};

void ReservationSystem::cancelTicket(int ticketID)
{
    if (tickets.size() == 0)
    {
        cout << "No tickets found!" << endl;
        return;
    }
    vector<Ticket>::iterator it = tickets.begin();
    for (; it != tickets.end(); it++)
    {
        if (it->ticketId == ticketID)
        {
            break;
        }
    }

    if (it != tickets.end())
    {
        string berth = it->passenger.berthPreference;
        int seatNumber = it->passenger.seatNumber;
        tickets.erase(it);
        cout << "Ticket cancelled successfully!" << endl;

        // Update resources after deallocation
        bankersAlgorithm.updateResourcesAfterDeallocation(berth);

        // Finding next RAC ticket and changing it to Confirm ticket
        vector<Ticket>::iterator nextAvailableRAC = tickets.begin();
        for (; nextAvailableRAC != tickets.end(); nextAvailableRAC++)
        {
            if (nextAvailableRAC->passenger.berthPreference == "RAC")
            {
                int racSeatNumber = nextAvailableRAC->passenger.seatNumber;
                resourceManager.deallocateRAC(racSeatNumber);
                nextAvailableRAC->passenger.berthPreference = berth;
                nextAvailableRAC->passenger.seatNumber = seatNumber;
                bankersAlgorithm.updateResourcesAfterAllocation(berth);

                // Finding next Waiting List ticket and changing it to RAC ticket
                vector<Ticket>::iterator nextAvailableWaitingList = tickets.begin();
                for (; nextAvailableWaitingList != tickets.end(); nextAvailableWaitingList++)
                {
                    if (nextAvailableWaitingList->passenger.berthPreference == "WL")
                    {
                        int waitingListNumber = nextAvailableWaitingList->passenger.seatNumber;
                        resourceManager.deallocateWaitingList(waitingListNumber);
                        nextAvailableWaitingList->passenger.seatNumber = racSeatNumber;
                        nextAvailableWaitingList->passenger.berthPreference = "RAC";
                        bankersAlgorithm.updateResourcesAfterAllocation("RAC");
                        break;
                    }
                }
                break;
            }
        }

        if (nextAvailableRAC == tickets.end())
        {
            resourceManager.deallocateResource(berth, seatNumber);
        }
    }
    else
    {
        cout << "Ticket ID not found" << endl;
    }
}

void ReservationSystem::bookTicket()
{
    if (tickets.size() == SLEEPER_SEATS + RAC_SEATS + WAITING_LIST_SEATS)
    {
        cout << "No tickets available" << endl;
        return;
    }
    Passenger passenger;
    cout << "Enter passenger details:" << endl;
    cout << "Name:";
    cin.ignore();
    getline(cin, passenger.name);
    cout << "Age:";
    cin >> passenger.age;
    cout << "Gender (M/F): ";
    cin >> passenger.gender;
    cout << "Berth Preference (LB/MB/UB): ";
    cin >> passenger.berthPreference;

    int maxDemand = 1;
    if (passenger.age < 5)
    {
        cout << "No need for ticket reservation for age below 5" << endl;
        return;
    }

    if (passenger.age > 60)
    {
        passenger.berthPreference = "LB";
        cout << "Your berth preference changed to LB" << endl;
    }

    if (bankersAlgorithm.isSafeState(tickets, passenger.berthPreference, maxDemand))
    {
        if (resourceManager.allocateResource(passenger.berthPreference, passenger.seatNumber))
        {
            Ticket t = {ticketID++, passenger, maxDemand, 1};
            tickets.push_back(t);
            bankersAlgorithm.updateResourcesAfterAllocation(passenger.berthPreference);
            cout << "Ticket booked successfully, Your berth is confirmed. Ticket ID: " << ticketID - 1 << endl;
        }
        else if (resourceManager.allocateRAC(passenger.seatNumber))
        {
            passenger.berthPreference = "RAC";
            Ticket t = {ticketID++, passenger, maxDemand, 0};
            tickets.push_back(t);
            bankersAlgorithm.updateResourcesAfterAllocation("RAC");
            cout << "Ticket booked successfully, Your ticket is in RAC. Ticket ID:" << ticketID - 1 << endl;
        }
        else if (resourceManager.allocateWaitingList(passenger.seatNumber))
        {
            passenger.berthPreference = "WL";
            Ticket t = {ticketID++, passenger, maxDemand, 0};
            tickets.push_back(t);
            bankersAlgorithm.updateResourcesAfterAllocation("WL");
            cout << "Ticket booked successfully, Your ticket is in Waiting List. Ticket ID:" << ticketID - 1 << endl;
        }
    }
    else
    {
        cout << "Request cannot be granted. System would leave a safe state." << endl;
    }
}

void ReservationSystem::printBookedTickets()
{
    for (Ticket &t : tickets)
    {
        cout << "Ticket ID:" << t.ticketId << ", Name:" << t.passenger.name << ", Age:" << t.passenger.age << ", Gender:" << t.passenger.gender << ", Berth:" << t.passenger.seatNumber << t.passenger.berthPreference << ", Status:";
        cout << (t.passenger.berthPreference == "RAC" ? "RAC" : (t.passenger.berthPreference == "WL" ? "WL" : "Confirmed")) << endl;
    }
}

void ReservationSystem::printAvailability()
{
    resourceManager.printAvailability();
}

int main()
{
    ReservationSystem system;
    bool userWish(true);
    int choice;
    do
    {
        cout << "\nRailway Reservation System Menu:\n";
        cout << "1. Book Ticket\n";
        cout << "2. Cancel Ticket\n";
        cout << "3. Print Booked Tickets\n";
        cout << "4. Print Available Tickets\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            system.bookTicket();
            break;
        case 2:
            int ID;
            cout << "Enter Ticket ID:";
            cin >> ID;
            system.cancelTicket(ID);
            break;
        case 3:
            system.printBookedTickets();
            break;
        case 4:
            system.printAvailability();
            break;
        case 0:
            cout << "Exiting program. Thank you!";
            break;
        default:
            break;
        }
    } while (choice != 0);
}
