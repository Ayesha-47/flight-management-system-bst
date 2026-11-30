#include <iostream>
#include <climits> // for -ininfity in insertion of heap
using namespace std;

// HEAPS => Priority based queues

// MODULE 2: Runaway Command
// each flight takes off one at a time
// can become delayed or emergency flight (priority) 
// priority score: Base score + DM
// functions: (*emergency* new feature in M2)
        // registerFlight() - add new flight + reject duplicates
        // ViewNextFlight() - show highest priority flight (like peek)
        // clearFlightForTakeoff() - remove highest priority flight + display it
        // declareEmergency() - enter ID -> it becomes emergency + moves up. reject if already emergency
        // reportFlightDelay() - enter ID -> atleast +1 minute for delay -> add to DM + update score | scheduled becomes delayed; emergency remains same
        // displayDepratureBoard() - gives whole list of waiting flights 


struct Node
{
    Node* left;
    Node* right;
    Node* parent;

    int flightID;           // 101
    string sourceAirport;   // Lahore
    string destAirport;     // Karachi
    string airline;         // PIA
    string departureTime;   // "09:30" -> use of substr for parsing and stoi for conversion
    string arrivalTime;        // 11:15
    double flightDuration;     // 1.75 hours / 1:45
    int ticketPrice;        // 18000
    string status;          // scheduled / delayed / cancelled/EMERGENCY
    
    int delayMinutes;    // 0 -> total delay reported
    int priorityScore;      // 100 -> cacl by prog (priorityScore = baseScore + DM)


    // constructor - parameterized
    Node(int id, string source, string dest, string airlineN, string departureT, string arrivalT, double duration, int tPrice, string Fstatus, int delayM, int prioritySc)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;

        flightID = id;
        sourceAirport = source;
        destAirport = dest;
        airline = airlineN;
        departureTime = departureT;
        arrivalTime = arrivalT;
        flightDuration = duration;
        ticketPrice = tPrice;
        status = Fstatus;

        delayMinutes = delayM;
        priorityScore = prioritySc;

    }

    Node()  // non parameterized constructor
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;

        flightID = 0;
        sourceAirport = "";
        destAirport = "";
        airline = "";
        departureTime = "";
        arrivalTime = "";
        flightDuration = 0.0;
        ticketPrice = 0;
        status = "Scheduled";
        delayMinutes = 0;
        priorityScore = 100;
    }
};

// MODULE 2: RUNAWAY COMMAND - priority based queues
class heap  // stores the flights based on priority order AND NOT FLIGHT ID
// So basically we check check priorities of flights and then store them in heaps based on their priorityscore
{
private:
    Node arr[100];
    int size;

public:
    
    heap()
    {
        size = 0;
    }

    int flightPriority(string status, int delayMinutes)
    {
        int baseScore = 100; // standard one as scheduled (incase wrong status is given)

        if (status == "Emergency")
            baseScore = 300;
        else if (status == "Delayed")
            baseScore = 200;
        else if (status == "Scheduled")
            baseScore = 100;

        return baseScore + delayMinutes;

    }  

    bool search(int flightID)  // to check for duplicates (based on flightID). if occurs, reject them where call made
    {
        for (int i = 1; i <= size; i++)
        {
            if (arr[i].flightID == flightID)
                return true;  // duplicates
        }
        return false; // no duplicates
    }

// search? same priority basis? function overwrite

    bool higherPriority(Node a, Node b)  // since need to organize flights based on priorityScore -> cmp to check where new registred node comes (end or first[if max priority])
    // for register key - simply tells which flight should come first

    // rules:
        // - higher priority score has higher priority
            // - if same score, dep time. if early dep time -> higher priority
            // - if dep time too same, flight id,lower id -> higher priority
    {
        if (a.priorityScore != b.priorityScore) 
            return a.priorityScore > b.priorityScore;  // new greater than curretn -> insert at front index

        if (a.departureTime != b.departureTime)
            return a.departureTime < b.departureTime;  // if priority same, then consider depT and earlier DepT goes at first index

        return a.flightID < b.flightID;  // if depT also same, then less flightID goes in first index
    }

    // now for registering flights -> insertion in heaps
    // insert uses increasekey
    // inserting in heaps based on prioprity score and not id

    void increaseKey(int i, Node flight)  // for register key - upgrades the worth of a value at an index 
    {        
        arr[i] = flight;
        
        // now violation may occur. checks for that: - cant call heapify() - due to direction (up tp down)

        heapifyUp(i);
    }

    void registerFlight(Node flight)  // inserting key
    {
        bool duplicate = search(flight.flightID);

        if (duplicate == true)
        {
            cout << "Flight ID already exists! " << endl;
            return;
        }

        // no duplicates -> register in heap based on priority
        
        flight.priorityScore = flightPriority(flight.status, flight.delayMinutes);
        
        size++;
        increaseKey(size, flight);  // inserting at the end of the array (no priority used yet)

        cout << endl;
        cout << "Flight successfully registered!" << endl;
        cout << "Flight's priority score: " << flight.priorityScore << endl;
    }

    void viewNextFlight()  // displaying highest priority flight (first element)
    {
        if (size == 0)
        {
            cout << "Empty heap! No record to display" << endl;
            return;
        }

        cout << "Highest Priority Score flight: " << endl;
        cout << endl;
        cout << "Flight ID: " << arr[1].flightID << endl;
        cout << "Source Airport: " << arr[1].sourceAirport << endl;
        cout << "Destination Airport " << arr[1].destAirport << endl;
        cout << "Departure Time: " << arr[1].departureTime << endl;
        cout << "Arrival Time: " << arr[1].arrivalTime << endl;
        cout << "Flight Duration " << arr[1].flightDuration << endl;
        cout << "Ticket Price: " << arr[1].ticketPrice << endl;
        cout << "Flight Status: " << arr[1].status << endl;
        cout << "Delay Minutes: " << arr[1].delayMinutes << endl;
        cout << "Priority Score: " << arr[1].priorityScore << endl;
    }

    void heapify(int i)  // - for deletion | HEAPIFY : LOOKS DOWN (Up to down) to see if violation occurs
    {
        int largest = i;  // root
        int left = 2*i;   // left child
        int right = 2*i + 1;  // right child
        
        if (left <= size && higherPriority(arr[left], arr[largest]))  // if left > root
            largest = left;  // make largest point at the left index

        if (right <= size && higherPriority(arr[right], arr[largest]))  // if right greater than root
            largest = right;  // make largest point at the right index

        if (largest != i)     // if root not largest, swap -> now finally after above checks, swapping occurs here
        {
            Node temp = arr[i];   // else can use swap() built in function too
            arr[i] = arr[largest];
            arr[largest] = temp;

            heapify(largest);  //recursive call - to again check if violation occurs -> then fix it too
        }
    }


    void clearFlight()  // deleting top flight - clear flight for take off
    {
        if (size == 0)
        {
            cout << "Heap is empty. " << endl;
            return;
        }

        cout << "Highest priority flight ID " << arr[1].flightID << " and priority score " << arr[1].priorityScore << endl;
        arr[1] = arr[size];
        size = size - 1;

        if (size > 0)  // making sure not heapifying empty tree
            heapify(1);  // restoring heap property
            // restores on the basis of priorityscore
    }

    void heapifyUp(int i) // for sorting heap as heap after declaringemergency + in reportdelay
    {
        while(i > 1)
        {
            int parent = i/2;

            if(higherPriority(arr[i], arr[parent]))
            {
                Node temp = arr[i];
                arr[i] = arr[parent];
                arr[parent] = temp;

                i = parent;
            }

            else
                break;

        }
    }

    void declareEmergency()  // take flight id and make it emergency [move it up] | if already, reject request
    {
        if (size == 0)
        {
            cout << "Heap is empty. No ID to declare urgent. " << endl;
            return;
        }

        int id;
        cout << "Enter the flight ID: ";
        cin >> id;

        bool exists = false; // to check if entered id even exists or not
        string IDstatus;
        int IDindex;

        for (int i = 1; i <= size; i++)
        {
            if (arr[i].flightID == id)
            {
                exists = true;
                IDstatus = arr[i].status;
                IDindex = i;
                break;
            }

        }

        if (exists == false)
        {
            cout << "ID does not exists! " << endl;
            return;
        }

        else // id exists -> check if aready urgent
        {
            if (IDstatus == "Emergency")
            {
                cout << "Request rejected! Flight is already and urgent one. " << endl;
                return;
            }

            else  // need to make it urgent: 1) status = emergency   2) update score  3) move it at top (heapify)
            {
                arr[IDindex].status = "Emergency";  //making it urgent

                arr[IDindex].priorityScore = 300 + arr[IDindex].delayMinutes;  // updating score for emergency

               
                heapifyUp(IDindex); // moving it up and heapifying in case violation occurs after moving urgent flight up
                cout << "Flight successfully declared 'Emergency'." << endl;
            }
        } 
    }

    // updating record to emergency
    void reportFlightDelay() // take ID & DM >= 1, add to DM, update score, sche->becomes delay, emer as it is
    {
        if (size == 0)
        {
            cout << "Empty heap! No flight to report as delay. " <<endl;
            return;
        }

        int id;
        cout << "Enter a flight ID: ";
        cin >> id;

        bool exists = false; // to check if entered id even exists or not
        string IDstatus;
        int IDindex;

        for (int i = 1; i <= size; i++)  // checking if id exists or not
        {
            if (arr[i].flightID == id)
            {
                exists = true;
                IDstatus = arr[i].status;
                IDindex = i;
                break;
            }
        }

        if (exists == false)
        {
            cout << "ID does not exists! " << endl;
            return;
        }

        else  // id exits, report it as delay
        {
            int delay;
            cout << "Enter delay minutes (must be greater than equal to 1): ";
            cin >> delay;

            if (delay < 1)
            {
                cout << "Entered delay minute is less than 1. Try again! " << endl;
                return;
            }


            if (((arr[IDindex].delayMinutes)+ delay) > 99)
            {
                cout << "Request rejected! Total delay minutes exceed 99 minutes." << endl;
                return;
            }

            // correct delay minutes entered-> updating score now
            
            if (arr[IDindex].status == "Scheduled")  // update status + DM
            {
                arr[IDindex].status = "Delayed";
                arr[IDindex].delayMinutes += delay;  //  adding to delay minutes

                arr[IDindex].priorityScore = flightPriority(arr[IDindex].status, arr[IDindex].delayMinutes);

            }

            else if (arr[IDindex].status == "Delayed")  // only update DM
            {
                arr[IDindex].delayMinutes += delay;
                arr[IDindex].priorityScore = flightPriority(arr[IDindex].status, arr[IDindex].delayMinutes);
            }

            else // if emergency -> socre update only
            {
                arr[IDindex].delayMinutes += delay;
                arr[IDindex].priorityScore = flightPriority(arr[IDindex].status, arr[IDindex].delayMinutes);
            }

            heapifyUp(IDindex);  // sorting in case o fviolation

            // ofr all 3 scenarios:
            cout << "Updated status: " << arr[IDindex].status << endl;
            cout << "Updated delay minutes: " << arr[IDindex].delayMinutes << endl;
            cout << "Updated priority score: " << arr[IDindex].priorityScore << endl;
        }

    }

    void copyHeap(heap& temp)  // need priority based heap display in displaydeparturebaord
    // so firt create heap copy (so that orig not affected), then chop off head, put in array, print array backwards
    {
        temp.size = size;

        for (int i = 1; i <= size; i++)
        {
            temp.arr[i] = arr[i];
        }
    }

    void heapSort()  // for printing in correct priority order. we copied heap,then sorted it in array (chop head and put in array), now can print in reverseorder
    {
        int origsize = size;

        for (int i = size; i >= 2; i--)  // taking last index (size) to replace with head
        {
            Node temp = arr[i];
            arr[i] = arr[1];
            arr[1] = temp;

            size = size - 1;

            heapify(1);
        }

        size = origsize; // getting back the orginial size 
    }

    void displayDepartureBoard()  // prints list of all waiting flights to takeoff
    {
        if (size == 0)
        {
            cout << "Empty heap! Nothing to display. "<< endl;
            return;
        }
        cout << "List of all waiting flights: " << endl;

        for (int i = size; i >= 1; i--)
        {
            cout << endl;
            cout << "Record " << i << " :" << endl;
            
            cout << "Flight ID: " << arr[i].flightID << endl;
            cout << "Destination Airport: " << arr[i].destAirport << endl;
            cout << "Airline: " << arr[i].airline << endl;
            cout << "Flight Status: " << arr[i].status << endl;
            cout << "Priority Score: " << arr[i].priorityScore << endl;
        }
    }

};

int main()
{
    heap newHeap;
    heap temp;  // duplicate same heap. chop its root off, heapify and then make array. then print
    int choice;

    do
    {
        cout << endl;
        cout << "=============== RUNAWAY COMMAND ===============" << endl;
        cout << "1. Register Flight" << endl;
        cout << "2. View Next Flgiht " << endl;
        cout << "3. Clear Flight for takeoff " << endl;
        cout << "4. Declare Emergency " << endl;
        cout << "5. Report Flight delay " << endl;
        cout << "6. Display Departure Board " << endl;
        cout << "7. Exit " << endl;
        cout << endl;

        cout << endl;
        cout << "Enter a choice: ";
        cin >> choice;

        if (choice == 1) // register - insert
        {
            int ID, ticketPrice, delay;
            string sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightStatus;
            double flightDuration;

            cout << "Enter the flight ID: ";
            cin >> ID;

            cout << "Enter the source airport: ";
            cin >> sourceAirport;

            cout << "Enter the destination aiport: ";
            cin >> destAirport;

            cout << "Enter the airline name: ";
            cin >> airlineName;

            cout << "Enter the departure time (hh:mm): ";
            cin >> departureTime;
        
            cout << "Enter the arrival time (hh:mm): ";
            cin >> arrivalTime;

            cout << "Enter the flight duration (in hours): ";
            cin >> flightDuration;

            cout << "Enter the ticket price: ";
            cin >> ticketPrice;

            cout << "Enter the flight status (Scheduled / Delayed / Emergency): ";
            cin >> flightStatus;

            if (flightStatus != "Scheduled")
            {
                cout << "Enter delay minutes: ";  
                cin >> delay;
            }

            else
                delay = 0;

            Node flight(ID, sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightDuration, ticketPrice, flightStatus, delay, 0); //innitial priority = 0
            
            newHeap.registerFlight(flight);
        }

        else if (choice == 2) // view next flight
        {
            newHeap.viewNextFlight();
        }

        else if (choice == 3) // celarflight for takeoff
        {
            newHeap.clearFlight();
        }

        else if (choice == 4) // declare emergency
        {
            newHeap.declareEmergency();
        }

        else if (choice == 5)  // report flight delay
        {
            newHeap.reportFlightDelay();
        }

        else if (choice == 6) // display departure board
        {
            newHeap.copyHeap(temp); // calling copying heap func - so that orig remains untouched
            temp.heapSort();  // it chops off root, put it in array -> so high priority in the last index
            temp.displayDepartureBoard();
        }

        else if (choice == 7)  // exit
        {
            cout << "Program exited! "<< endl;
            return 0;
        }

        else
        {
            cout << "Invalid choice! Try again. " << endl;
        }


    } while(choice != 7);

    return 0;
};



