#include <iostream>
#include <cstring>
#include <climits> // for -ininfity in insertion of heap M2
#include <fstream>
#include <string>  // !!! IMP for stoi conversions etc

using namespace std;

// Project: Flight Management system

// BST

// Module 1: FMS
// data members: flightID, sourceAirport, destAirport, airplaneName, departureTime, arrivalTime,
// flightDuration (hours), ticketPrice, flightStatus

// Functions: search, insert, delete, display, flightDuration (ETA = destination time + flightDuration)

// search, insert, delete -> using flightID

struct BSTNode
{
    BSTNode* left;
    BSTNode* right;
    BSTNode* parent;

    int flightID;           // 101
    string sourceAirport;   // Lahore
    string destAirport;     // Karachi
    string airline;         // PIA
    string departureTime;   // "09:30" -> use of substr for parsing and stoi for conversion

    string expectedArrivalTime; // not by user. rather prog calc and stoes is (UPD)

    double flightDuration;     // 1.75 hours / 1:45
    double ticketPrice; 
    
    string status;          // scheduled / delayed / cancelled  -> INITIALLY ALL SCHEDULED
    // ETA gives ontime, early, delayed

    // constructor - parameterized
    BSTNode(int id, string source, string dest, string airlineN, string departureT, string eta, double duration, double price,string status)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;

        flightID = id;
        sourceAirport = source;
        destAirport = dest;
        airline = airlineN;
        departureTime = departureT;

        expectedArrivalTime = eta;  // eta taken. new flights starts as 0 because of addflight option
        // initialised as 0. now prog will calc for each flight itself and stores here

        flightDuration = duration;
        ticketPrice = price;

        this->status = status;   // status taken. new flights as scheduled due to addflight option
        // all flrights initially as scheduled
    }
};

// !!! UPDATE: No arrivaltime, titcket price needed right now -> remove them + do not take them as input

class BST
{
public:
    BSTNode* root;

    BST()  // constructor
    {
        root = nullptr;
    }

    void insert(int fID, string sAirport, string dAirport, string airlineName, string depTime, string eta, double Fduration, double price, string Fstatus)// in main - Fstatus is fixed as scheduled (UPD)
    {
        BSTNode* newNode = new BSTNode(fID, sAirport, dAirport, airlineName, depTime, eta, Fduration, price, Fstatus);  // node to add
        
        BSTNode* temp = root;  // temp starts the search from root and moves till correct pos found
        BSTNode* trailTemp = nullptr;   // it trails temp pointer -> to remember the prev node visited by temp (parent)

        

        // STEP 1: Searching
        while (temp != nullptr)  // our point to insert is -> when we find null empty node in correct subtree
        {
            trailTemp = temp;  // searching. search from root
            
            if ((newNode->flightID) < (temp->flightID))  // value to insert smaller
                temp = temp->left;  // temp movees to left subtree
            
            else
                temp = temp->right; // temp moves to right subtree
        }

        // after this while loop, we'll have our correct position.
        // now we can insert

        newNode->parent = trailTemp; // temp points to loc where we add. trailtemp remembers prev pos of temp (its parent)

        if (trailTemp == nullptr)  // root
            root = newNode;
        
        else if (newNode->flightID < trailTemp->flightID)  // less. add at left
            trailTemp->left = newNode;
        
        else
            trailTemp->right = newNode;

        newNode->expectedArrivalTime = flightDuration(fID);
    }

    BSTNode* search(int key)
    {
        BSTNode* searchTemp = root; // temp variable to begin search from root

        while ((searchTemp != nullptr) && (searchTemp->flightID != key))  // that is, if same id's found -> it returns that id (searchtemp)
        {
            if (key < searchTemp->flightID)
                searchTemp = searchTemp->left;
            
            else
                searchTemp = searchTemp->right;
        }

        return searchTemp;
    }

    BSTNode* minimum(BSTNode* temp)  // min value -> in right subtree, left most node
    {
        while (temp->left != nullptr)
        {
            temp = temp->left;
        }

        return temp;
    }

    void transplant(BSTNode* replaceN, BSTNode* ReplacerN)  //replace nodes -> when key deleted, need to cover up space -> successor
    {
        if (replaceN->parent == NULL)  // root's parent - null always
            root = ReplacerN;

        else if (replaceN == replaceN->parent->left)  // if node to delete is left -> make replcer left
            replaceN->parent->left = ReplacerN;
        
        else
            replaceN->parent->right = ReplacerN;   // if right-> make replacer right

        if (ReplacerN != nullptr)
                ReplacerN->parent = replaceN->parent;
    }

    void deletion(int key)
    {
        BSTNode* temp = search(key); // search for correct pos

        if (temp == nullptr)
        {   cout << "Key not found! " << endl;
            return;
        }

        if (temp->left == NULL)
            transplant(temp, temp->right);  // if no left child, replace root (to delete) with right child

        else if (temp->right == NULL)
            transplant(temp, temp->left);   // if nor right child of rooot, replace with its left child
        
        else // if two children
        {
            BSTNode* successorN = minimum(temp->right);  // finding successor to replace delete node with-> right subtrees' leftmost node
            // node greater than target but smallest otherwise

            if (successorN->parent != temp)
            {
                transplant(successorN, successorN->right);
                successorN->right = temp->right;  // attaching node of del's (temp's) right subtree to searchPtr;
                temp->right->parent = successorN;
            }

            transplant(temp, successorN);
            successorN->left = temp->left;
            successorN->left->parent = successorN;
        }
    }


    void inorder (BSTNode* x)  // left root right
    {
        if (x != nullptr)
        {
            inorder (x->left);   // recursive  call made
            cout << x->flightID << " ";
            cout << x->sourceAirport << " ";
            cout << x->destAirport << " ";
            cout << x->airline << " ";
            cout << x->departureTime << " ";
            
            cout << x->flightDuration << " ";
            //cout << flightDuration(x->flightID) << "(ETA) ";  // gives calculated ETA for that flight (UPD)
            cout << x->expectedArrivalTime << "(ETA)";
            
            cout << x->status << " ";
            cout << endl;
            inorder(x->right);

        }
    }

    void display()
    {
        if (root == nullptr)
        {
            cout << "Empty tree! " << endl;
        }

        else
        {
            cout << "Inorder: " << endl;
            inorder(root);
            cout << endl;
        }
    }

    string flightDuration(int key)  // !!! UPDATE: No arrivalTime is there anymore in data members. So use ETA for prog to cacl arrival tim eitslef
    // using departure time + flightduration
    {
        BSTNode* temp = search(key);

        if (temp == nullptr)
        {
            cout << "Flight not found! " << endl;
            return "";
        }

        else
        {
            string depT = temp->departureTime;
            double duration = temp->flightDuration;

            double minDuration = duration * 60;  // converting 1.75 into minutes -> 1.75*60 = 105 mins

            // conversion of hours to min (for depT)
            int depHours = stoi(depT.substr(0, 2));  // first two chars -> hours (09)
            int depMins = stoi(depT.substr(3, 2)); // last wo chars -> min ones (30)
        
            // now converting:
            int minsConv = depHours*60;  // 09*60  
            int totalMin = minsConv + depMins + minDuration;   // conversionnn done

            int ETA = totalMin / 60;  // converting back to hours

            // conversion for string hh:mm formst

            int ETAhours = (totalMin / 60) % 24;  // converting back to hours
            int ETAmins = totalMin % 60;  // to get remainig min
            // eg 675 is as 11:15 now
            // !!!updated.to give proper time format
            
            // formatiing time in string form
            string SETA = "";

            if (ETAhours < 10) // inital 0 
                SETA = SETA + "0";

            SETA = SETA + to_string(ETAhours);  // conversion to string
            SETA = SETA + ":";

            if (ETAmins < 10)
                SETA = SETA + "0";

            SETA = SETA + to_string(ETAmins);


            return SETA; // gives the calculate ETA

            /*
            // now for delayed/early/ on time -> need arrival time - it is in string -> conversion

            string arr = temp->arrivalTime;  // "11:15"

            double arrHours = stoi(arr.substr(0, 2)); // 11
            double arrMins = stoi(arr.substr(3, 2));  // 15

            double totalArrivMins = arrHours*60 + arrMins;   // 11*60 = 660 + 15 = 675

            if (totalArrivMins > totalMin)
                cout << "Flight is delayed! " << endl;
            
            else if (totalArrivMins < totalMin)
                cout << "Flight is early. " << endl;
            
            else
                cout << "Flight is on time. " << endl;
            */

        }
    }

    // !!! UPDATE: CREATE UPDATE - CHANGE STATUS DELAYED, CANCELLED, EARLY
    void update(int key)  // take parameter which id user whnt to update
    {
        BSTNode* node= search(key);

        if (node == nullptr)
        {
            cout << "Flight not found! "<< endl;
            return;
        }

        string changeStatus;

        do
        {
            cout << "Enter the updated status (Early / Delayed / Cancelled): ";
            cin >> changeStatus;
            
            if (changeStatus != "Early" && changeStatus != "Delayed" && changeStatus != "Cancelled")
                cout << "Invalid status update! Try again." << endl;

        } while (changeStatus != "Early" && changeStatus != "Delayed" && changeStatus != "Cancelled");
        

        if (changeStatus == "Cancelled")
           // deletion(key);
           // not deleting now since main need to work on status as of yet
           // we delete it later in bstmain -> so for  now just status update
           node->status = "Cancelled";  

        else if (changeStatus == "Delayed")
        {
            double delayTime;
            cout << "Enter the delayed minutes (at least 1 minute): ";
            cin >> delayTime; 

            if (delayTime < 1)
            {
                cout << "Invalid! Delay time must be at least 1 minute" << endl;
                return;
            }

            node = search(key);
            node->status = "Delayed";  // updating status

            // converting string eta to min for calc

            int hours = stoi(node->expectedArrivalTime.substr(0, 2)); // 11
            int mins = stoi(node->expectedArrivalTime.substr(3, 2));  // 15

            int totalMins = hours*60 + mins + delayTime;   // total min

            int ETAhours = (totalMins / 60) % 24;  // converting back to hours
            int ETAmins = totalMins % 60;  // to get remainig min

            string NETA = "";

            if (ETAhours < 10)  // initial 0
                NETA = NETA + "0";

            NETA = NETA + to_string(ETAhours);
            NETA = NETA + ":";

            if (ETAmins < 10)
                NETA = NETA + "0";

            NETA = NETA + to_string(ETAmins);

            cout << "Previous expected time of arrival: " << node->expectedArrivalTime << endl;
            cout << "Updated expected time of arriaval: " << NETA << endl;
            node->expectedArrivalTime = NETA;  // updated  
        }

        else if (changeStatus == "Early") // flight is early when it departed early 
        {
            
            string newDepTime;
            cout << "Enter the new departure time (hh:mm): ";
            cin >> newDepTime;

            node->departureTime = newDepTime;
            node->status = "Early";

        
            string NETA = flightDuration(key);

            cout << "Updated expected time of arriaval: " << NETA  << endl;  
    
            node->expectedArrivalTime = NETA; // updated stored
            

            // changes due to string of eta
            
        }
        cout << "Record updated successfully!" << endl;
    }

    // special featured function - searching flights of same route - displays list
    void searchByRoute(BSTNode* temp, string DAirport, string SAirport, bool& found)
    {
        if (temp == nullptr)
            return;
    
        searchByRoute(temp->left, DAirport, SAirport, found);  // recursive call to left subtree

        if ((temp->sourceAirport == SAirport) && (temp->destAirport == DAirport))
        {
            cout << "Flight ID: " << temp->flightID << endl;
            cout << "Source Airport: " << temp->sourceAirport << endl;
            cout << "Destination Airport: " << temp->destAirport << endl;
            cout << "Airline: " << temp->airline << endl;
            cout << "Departure time: " << temp->departureTime << endl;
            
            cout << "Flight Duration: " << temp->flightDuration << endl;
            cout << "Expected Time of Arrival(ETA): " << temp->expectedArrivalTime << " o' clock" << endl; // to get calculated ETA (UPD)
            
            cout << "Ticket Price: " << temp->ticketPrice << endl;
            cout << "Flight status: " << temp->status << endl;
            cout << endl;

            found = true;
        }

        searchByRoute(temp->right, DAirport, SAirport, found);
    }

    void searchByRoute()
    {
        string SAirport, DAirport;

        cout << "Enter the source Airport: ";
        cin >> SAirport;

        cout << "Enter the destination Airport: ";
        cin >> DAirport;

        if (root == nullptr)
        {
            cout << "No records of flights. Empty tree!" << endl;
            return;
        }

        bool found = false;
        cout << endl;
        cout << "Flights for the route " << SAirport << " to " << DAirport << ": " << endl;
        
        searchByRoute(root, DAirport, SAirport, found);

        if (found == false)
        {
            cout << "No flights found for the route!" << endl;
        }

    }

    void saveRecords(BSTNode* temp, ofstream& outputFile)  // writing to file
    {
        if (temp == nullptr) // if empty tree - nothing to print
            return;

        else
        {
            saveRecords(temp->left, outputFile);  // since inorder: left, node, right

            outputFile << temp->flightID << "," << temp->sourceAirport << "," << temp->destAirport << "," << temp->airline << "," << temp->departureTime << "," << temp->expectedArrivalTime << "," << temp->flightDuration << "," << temp->ticketPrice << "," << temp->status << endl;

            saveRecords(temp->right, outputFile); // now right side
        }
        // display();
    } 

    void loadRecords(ifstream& inputFile)  // reading - ifstream
    {
        int ID;
        double flightDuration, price;
        string sourceAirport, destAirport, airlineName, departureTime, flightStatus, expectedArrivalTime;

        // now checking if file is giving next record's data - reading line from file

       /* while (inputFile >> ID >> sourceAirport >> destAirport >> airlineName >> departureTime >> arrivalTime >> flightDuration >> ticketPrice >> flightStatus)
        {
            insert(ID, sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightDuration, ticketPrice, flightStatus);
        }
        */

        // ascomma separated file
        
        string line;

        while (getline(inputFile, line, ','))  //read inputfile line and put it in line var - each sep by ,
        {
            ID = stoi(line);

            getline(inputFile, sourceAirport, ',');  // getline gives in string -> getline reads all till it reaches /n - so delimiter given to read till here only
            getline(inputFile, destAirport, ',');
            getline(inputFile, airlineName, ',');
            getline(inputFile, departureTime, ',');

            getline(inputFile, expectedArrivalTime, ',');
        
            getline(inputFile, line, ',');  // as in string
            flightDuration = stod(line);

            getline(inputFile, line, ',');
            price = stod(line);

            getline(inputFile, flightStatus);


            if (search(ID) == nullptr)  // skipping out if record already loaded in file
            {
                insert(ID, sourceAirport, destAirport, airlineName, departureTime, expectedArrivalTime, flightDuration, price, flightStatus);
                
                // insert recalculate eta. but file might contain eta that's updated already (eg if delayed)
                // thus need updates in bst too
                BSTNode* flight = search(ID);  // search newly inserted node then update eta

                if (flight != nullptr)
                    flight->expectedArrivalTime = expectedArrivalTime;  // updating the ETA for that flight
            }
        }
    }

    
};



//#############################################################################################################################

// MODULE 2: HEAPS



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
    string expectedArrivalTime;        // program calculates it. not from user as input
    double flightDuration;     // 1.75 hours / 1:45
    double ticketPrice;        // 18000
    string status;          // scheduled / delayed / cancelled/EMERGENCY
    
    int delayMinutes;    // 0 -> total delay reported
    int priorityScore;      // 100 -> cacl by prog (priorityScore = baseScore + DM)


    // constructor - parameterized
    Node(int id, string source, string dest, string airlineN, string departureT, double duration, double tPrice, string Fstatus, int delayM, int prioritySc)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;

        flightID = id;
        sourceAirport = source;
        destAirport = dest;
        airline = airlineN;
        departureTime = departureT;
        expectedArrivalTime = "";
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
        expectedArrivalTime = "";
        flightDuration = 0.0;
        ticketPrice = 0.0;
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

    bool isEmpty()  // for loading from file 
    {
        return size == 0;
    }

    int getSize() const  // ofr GRAPHS. graph is built from heap. need size. size in heap is rivate member. so we need funct
    {
        return size;
    }

    Node getFlight(int index) const  // for GRAPHS. this is will given index in graph and will give whole data of that flight. no need to input
    {
        return arr[index];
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

    void registerFlight(Node flight, BST& tree)  // inserting key
    {
        BSTNode* bstflight = tree.search(flight.flightID);  // first need to confirm if flight exists in bst or not
        if (bstflight == nullptr)
        {
            cout << "Flight ID not found in BST! Cannot register in heap. " << endl;
            return;
        }

        if (size >= 99)  // checking capacity - space available or not
        {
            cout << "Heap is full! Cannot register more flights." << endl;
            return;
        }

        if (search(flight.flightID))
        {
            cout << "Flight ID already exists!" << endl;
            return;
        }

        // no duplicates -> register in heap based on priority
        
        // updated integrated! => now taking details from bst
        flight.sourceAirport = bstflight->sourceAirport;
        flight.destAirport = bstflight->destAirport;
        flight.airline = bstflight->airline;
        flight.departureTime = bstflight->departureTime;
        flight.flightDuration = bstflight->flightDuration;
        flight.ticketPrice = bstflight->ticketPrice;

        flight.priorityScore = flightPriority(flight.status, flight.delayMinutes);
        
        size++;
        increaseKey(size, flight);  // inserting at the end of the array (no priority used yet)

        cout << endl;
        cout << "Flight successfully registered!" << endl;
        cout << "Flight's priority score: " << flight.priorityScore << endl;
    }

    // since intergrated now - need registerlfights -> on basis of bst
    // so before reg in heap, check if exists in bst or not
    // because rule is: WE CANT ADD IN HEAP UNLESS OR UNTIL IT IS IN BST TOO

    // So func overloading here - sam ename, diff paramteres (since abobe one func is being called by loadrecords - cant rmeove it)

    void registerFlight(int flightID, BST& tree)
    {
        BSTNode* bstFlight = tree.search(flightID);  // first need to confirm if flight exists in bst or not

        if (bstFlight == nullptr)
        {
            cout << "Flight ID not found in BST! Cannot register in heap. " << endl;
            return;
        }

        // now if exists in bst, need to check for duplicates in heap itself
        if (search(flightID))
        {
            cout << "Flight ID already exists in heap! Cannot register." << endl;
            return;
        }

        if (size >= 99)  // checking capacity - space available or not
        {
            cout << "Heap is full! No space for registration. " << endl;
            return;
        }

        // now fianlly registering on basis of id
        // only id is needed in heap. rest all is taken from bst itself

        // so now creating that flight to insert:
        Node flight(bstFlight->flightID, bstFlight->sourceAirport, bstFlight->destAirport, bstFlight->airline, bstFlight->departureTime, bstFlight->flightDuration, bstFlight->ticketPrice, bstFlight->status, 0, 0); 
        // initial delay min and priority score as 0
        // dleay min 0 because initial flight has no delay

        flight.priorityScore = flightPriority(flight.status, flight.delayMinutes); // calc priority score and nserting

        size++;
        increaseKey(size, flight);  //now fianlly inserting -> at the end of the array 

        cout << "Flight successfully registered in heap!" << endl;
        cout << "Flight's priority score: " << flight.priorityScore << endl;
        // need calc priority score here at end - because score is assigned on basis of status
        // so intially when assigned during inserting, we took score 0
        // now once status assigned, we update score on basis of that status

    }

    string calcArrivalTime(int id)
    {
        if (size == 0)
        {
            cout << "Empty heap! No record to display" << endl;
            return "";
        }

        int index = -1; // data is stored on the basis of priority score and not id -thus find it first
        
        for (int i = 1; i <= size; i++)
        {
            if (arr[i].flightID == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "Flight ID does not exist!" << endl;
            return "";
        }

        else
        {
            string depT = arr[index].departureTime;
            double duration = arr[index].flightDuration;

            int minDuration = duration * 60;  // converting 1.75 into minutes -> 1.75*60 = 105 mins

            // conversion of hours to min (for depT)
            int depHours = stoi(depT.substr(0, 2));  // first two chars -> hours (09)
            int depMins = stoi(depT.substr(3, 2)); // last wo chars -> min ones (30)
        
            // now converting:
            int minsConv = depHours*60;  // 09*60  
            int totalMin = minsConv + depMins + minDuration + arr[index].delayMinutes;   // conversionnn done

            int ETAhours = (totalMin / 60) % 24;  // converting back to hours
            int ETAmins = totalMin % 60;  // to get remainig min
            // eg 675 is as 11:15 now
            // !!!updated.to give proper time format
            
            // formatiing time in string form
            string SETA = "";

            if (ETAhours < 10) // inital 0 
                SETA = SETA + "0";

            SETA = SETA + to_string(ETAhours);  // conversion to string
            SETA = SETA + ":";

            if (ETAmins < 10)
                SETA = SETA + "0";

            SETA = SETA + to_string(ETAmins);

            arr[index].expectedArrivalTime = SETA;

            return SETA; // gives the calculate ETA
        }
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
        cout << "Expected Arrival Time: " << calcArrivalTime(arr[1].flightID) << endl;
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

    // UPDATE INTEGRATED!!! clearflight deletes on basis of priority. that is heap deletion nonly
    // but we need to cater bst too. 
        // - if delete from bst, deleted from heap too. -> so need sep func for that - that deletes on basis of id

    void deleteflightbyID(int id)  // on basis of bst.
    {
        int i = 1; // starting from st index of heap

        // finding in heap
        while (i <= size && arr[i].flightID != id)
            i++;

        if (i > size)  // not in heap
            return;

        // else, we delete
        arr[i] = arr[size];  // replacing with last element of heap
        size--;

        if (i <= size)  // now restoring heap property after deletion
        {
            int parent = i/2;
            if (i > 1 && higherPriority(arr[i], arr[parent]))  // if new node has higher priority than parent
                heapifyUp(i);  // move up
            else
                heapify(i);  // move down - in case of deletion being at the parent
        }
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

    // now bst might make changes such as delay - need to sync time eta with heap too
    void syncFlightFromBST(int id, BST& tree)
    {
        BSTNode* bstFlight = tree.search(id); // first search for flight

        if (bstFlight == nullptr)
        {
            return;
        }

        int index = 0;

        for (int i = 1; i <= size; i++)
        {
            if (arr[i].flightID == id)
            {
                index = i;
                break;
            }
        }

        // flight is not registered in the heap
        if (index == 0)
        {
            return;

        }

        // values needed for eta synchronisation with bst - getting them from bst
        arr[index].departureTime = bstFlight->departureTime;
        arr[index].expectedArrivalTime = bstFlight->expectedArrivalTime;
        arr[index].status = bstFlight->status;

        arr[index].priorityScore =
            flightPriority(arr[index].status, arr[index].delayMinutes);

        // heapp property maintained
        for (int i = size / 2; i >= 1; i--)
            heapify(i);

        bstFlight->expectedArrivalTime = calcArrivalTime(id); // eta recalcl using heap's dep time and delay

    }

    void declareEmergency(BST& tree)  // take flight id and make it emergency [move it up] | if already, reject request
    // send tree too to use bst to update same flight status there too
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
                cout << "Request rejected! Flight is already an urgent one. " << endl;
                return;
            }

            else  // need to make it urgent: 1) status = emergency   2) update score  3) move it at top (heapify)
            {
                arr[IDindex].status = "Emergency";  //making it urgent

                arr[IDindex].priorityScore = 300 + arr[IDindex].delayMinutes;  // updating score for emergency

                BSTNode* bstFlight = tree.search(id);  // updating bst too
                if (bstFlight != nullptr)
                    bstFlight->status = "Emergency";
               
                heapifyUp(IDindex); // moving it up and heapifying in case violation occurs after moving urgent flight up
                cout << "Flight successfully declared 'Emergency'." << endl;
            }
        } 
    }

    // updating record to emergency
    void reportFlightDelay(BST& tree) // take ID & DM >= 1, add to DM, update score, sche->becomes delay, emer as it is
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

            BSTNode* bstFlight = tree.search(id);  // updating bst too
            if (bstFlight != nullptr)
            {
                bstFlight->status = arr[IDindex].status;  // updating bst status
                bstFlight->expectedArrivalTime = calcArrivalTime(id); 
            }
            
                // ofr all 3 scenarios:
            cout << "Updated status: " << arr[IDindex].status << endl;
            cout << "Updated delay minutes: " << arr[IDindex].delayMinutes << endl;
            cout << "Updated priority score: " << arr[IDindex].priorityScore << endl;

            heapifyUp(IDindex);  // sorting in case o fviolation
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
            cout << arr[i].flightID << ", ";     // flight ID
            cout << arr[i].destAirport << ", ";  // Destination airport
            cout << arr[i].airline << ", ";     // airline name
            cout << arr[i].status << ", ";      // status
            cout << arr[i].priorityScore;       // priorityscore
            cout << endl;
        }
    }

    void saveRecords(ofstream& outputFile)
    {
        for (int i = 1; i <= size; i++)
        {
            outputFile << arr[i].flightID << "," << arr[i].sourceAirport << "," << arr[i].destAirport << "," << arr[i].airline << ","
                    << arr[i].departureTime << "," << calcArrivalTime(arr[i].flightID) << "," << arr[i].flightDuration << ","
                    << arr[i].ticketPrice << "," << arr[i].status << "," << arr[i].delayMinutes << "," << arr[i].priorityScore << endl;
        }
    }

    void loadRecords(ifstream& inputFile, BST& tree)
    {
        int ID, delay, priority;
        string sourceAirport, destAirport, airlineName, departureTime, expecarrivalTime, flightStatus;
        double flightDuration, ticketPrice;

        string line;

        while (getline(inputFile, line, ','))
        {
            ID = stoi(line);

            getline(inputFile, sourceAirport, ',');  // getline gives in string -> getline reads all till it reaches /n - so delimiter given to read till here only
            getline(inputFile, destAirport, ',');
            getline(inputFile, airlineName, ',');
            getline(inputFile, departureTime, ',');
            getline(inputFile, expecarrivalTime, ',');

            getline(inputFile, line, ',');  // as in string
            flightDuration = stod(line);

            getline(inputFile, line, ',');
            ticketPrice = stod(line);

            getline(inputFile, flightStatus, ',');

            getline(inputFile, line, ',');
            delay = stoi(line);

            getline(inputFile, line);
            priority = stoi(line);

            Node flight(ID, sourceAirport, destAirport, airlineName, departureTime, flightDuration, ticketPrice, flightStatus, delay, priority);

            flight.expectedArrivalTime = expecarrivalTime;
            registerFlight(flight, tree);

        }
        cout << "Records loaded succeessfully!"<< endl;
    }

};


//##########################

// previous mains

void BSTmain(BST& tree, heap& newHeap)  // main of bst transformed into a function
{
    int choice;

    do
    {
        cout << endl;
        cout << "==========   FLIGHT MANAGEMENT SYSTEM  ==========" << endl;
        cout << "1. Add a new flight." << endl;
        cout << "2. Search a flight by ID " <<  endl;
        cout << "3. Delete a flight by ID " << endl;
        cout << "4. Display all flights (ascending flight ID) " << endl;
        cout << "5. Calculate flight Duration - ETA " << endl;
        cout << "6. Update a flight status" << endl;
        cout << "7. Surprise feature (searching flights through route) " << endl;
        cout << "8. Save flights to file " << endl;
        cout << "9. Loads flights from file " << endl;
        cout << "0. Exit " << endl;

        cout << endl;
        cout << "Enter a choice: ";
        cin >> choice;

        if (choice == 1)  // insertion
        {
            int ID, expectedArrivalT;
            string sourceAirport, destAirport, airlineName, departureTime, arrivalTime;
            double flightDuration, ticketPrice;
            string eta = "";
            string flightStatus = "Scheduled";

            cout << "Enter the flight ID: ";
            cin >> ID;

            if (tree.search(ID) != nullptr)// as in keys equal foumd, searchreturns that id. so if that return is not null - as in it exits - then reject that id from user input
            {
                cout << "Flight ID laready exists! Cannot insert the flight details." << endl;    
            }

            else
            {
                cout << "Enter the source airport: ";
                cin >> sourceAirport;

                cout << "Enter the destination aiport: ";
                cin >> destAirport;

                cout << "Enter the airline name: ";
                cin >> airlineName;

                cout << "Enter the departure time (hh:mm): ";
                cin >> departureTime;

                cout << "Enter the flight duration (in hours): ";
                cin >> flightDuration;

                cout << "Enter the ticket price: ";
                cin >> ticketPrice;

                tree.insert(ID, sourceAirport, destAirport, airlineName, departureTime, eta, flightDuration, ticketPrice, flightStatus);
                cout << "Flight successfully added!" << endl;

            }
        }

        else if (choice == 2)  // search
        {
            if (tree.root == nullptr)
            {
                cout << "Tree is empty! No records to search. " << endl;
            }

            else
            {
                int key; 
                cout << "Enter the flight ID to search: ";
                cin >> key;

                BSTNode* result = tree.search(key);


                if (result != nullptr)
                {
                    cout << "Flight found!" << endl;
                    cout << endl;
                    cout << "Flight ID: " << result->flightID << endl;
                    cout << "Source: " << result->sourceAirport << endl;
                    cout << "Destination: " << result->destAirport << endl;
                    cout << "Airline: " << result->airline << endl;
                    cout << "Departure: " << result->departureTime << endl;
                    cout << "Duration: " << result->flightDuration << " hours" << endl;
                    cout << "Expected time of arrival: " << result->expectedArrivalTime << endl;
                    cout << "Status: " << result->status << endl;
                    
                }

                else
                {
                    cout << "Flight not found!" << endl;
                }
            }

        }

        else if (choice == 3) // delete
        {
            if (tree.root == nullptr)
                cout << "Tree is empty! No records to delete. " << endl;

            else
            {
                int key;
                cout << "Enter the flight ID to delete: ";
                cin >> key;

                if (tree.search(key) != nullptr)
                {
                    newHeap.deleteflightbyID(key);  // updated integrated!!! if delete from bst, delete from heap too
                    tree.deletion(key);
                    cout << "Flight successfully deleted!" << endl;
                }

                else
                {
                    cout << "Flight not found!" << endl;
                }
            }
        }
        

        else if (choice == 4) // display
        {
            tree.display();
        }

        else if (choice == 5) // flight duration
        {
            if (tree.root == nullptr)
            {
                cout << "Empty Tree. No flight record to calculate ETA for. " << endl;
            }

            else
            {
                int key;
                cout << "Enter the flight ID to calculate flight duration: ";
                cin >> key;

                cout << "Expexted time of arrival: "<< tree.flightDuration(key) << " o clock" << endl;

            }
        }

        else if (choice == 6)  // update flight status
        {
            if (tree.root == nullptr)
                cout << "Tree is empty! No record to update. " << endl;
            
            else
            {
                int id;
                cout << "Enter the flight ID to modify status of: " ;
                cin >> id;

                tree.update(id);

                // now need to update with heap too - if early status, heaps needs update in status and eta
                BSTNode* updatedFlight = tree.search(id);

                if (updatedFlight != nullptr && updatedFlight->status == "Early")
                {
                    newHeap.syncFlightFromBST(id, tree);  // this updates/stores the new eta of bst in heap
                    // so whole record of bst is maintained and synchronsied with heap
                    // changes in bst and also modified in heap
                }
                
                // updated integrated!!! - now if cancelled, we postponed deletion for here 

                BSTNode* node = tree.search(id);  // search for that id to check if it exists or not
                if (node != nullptr && node->status == "Cancelled")  // if exists and status is cancelled => delete it from bst + heap
                {
                    newHeap.deleteflightbyID(id);  // updated integrated!!! if delete from bst, delete from heap too
                    tree.deletion(id);
                    cout << "Flight successfully deleted due to cancellation" << endl;
                }
            }
        }

        else if (choice == 7) // search by route
        {
            if (tree.root == nullptr)
                cout << "Empty Tree!" << endl;
            
            else
                tree.searchByRoute();
        }

        else if (choice == 8) // save to file
        {
            ofstream outputFile("flights.txt");  // writing to the file

            if (!outputFile)
                cout << "Error opening the file! " << endl;

            // if empty tree
            if (tree.root == nullptr)
                cout << "Tree is empty! No records to save. " << endl;

            else
            {
                tree.saveRecords(tree.root, outputFile);
                cout << "Record successfully loaded in the file. " << endl;

            }   
        }

        else if (choice == 9) // load from file
        {
            ifstream inputFile("flights.txt");  // accessing the file

            cout << "Opening flights.txt for reading." << endl;

            if (!inputFile)
                cout << "Error opening the file! " << endl;
            

            else
            
            {
                // if empty file
                if (inputFile.peek() == EOF)  // peek func -> througn fstream
                    cout << "File is empty!" << endl;

                else  
                {
                    tree.loadRecords(inputFile);
                    cout << "Record successfully loaded from the file (from file to the tree). " << endl;
                }
            }
            inputFile.close();
            
        }

        else if (choice == 0) // exit
        {
            cout << "Exiting the program!" << endl;
        }

        else
        {
            cout << "Invalid choice! Please try again." << endl;
        }

    } while(choice != 0);
};


void heapmain(heap& newHeap, BST& tree)  // main of heap transformed to a function
{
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
        cout << "6. Calculate arrival time for a flight" << endl;
        cout << "7. Display Departure Board " << endl;
        cout << "8. Save records in the file" << endl;
        cout << "9. Loads records from the file" << endl;
        cout << "0. Exit " << endl;
        
        cout << endl;
        cout << "Enter a choice: ";
        cin >> choice;

        /* if (choice == 1) // register - insert
        {
            int ID, delay;
            string sourceAirport, destAirport, airlineName, departureTime, flightStatus;
            double flightDuration, ticketPrice;

            bool duplicate;

                do 
                {
                    cout << "Enter the flight ID: ";  
                    cin >> ID;

                    if (newHeap.search(ID) == true)
                        cout << "Flight ID already exists! Try again!" << endl;

                } while (newHeap.search(ID) == true);

            
            cout << "Enter the source airport: ";
            cin >> sourceAirport;

            cout << "Enter the destination aiport: ";
            cin >> destAirport;

            cout << "Enter the airline name: ";
            cin >> airlineName;

            cout << "Enter the departure time (hh:mm): ";
            cin >> departureTime;
        
            //cout << "Enter the arrival time (hh:mm): ";
            //cin >> arrivalTime;

            cout << "Enter the flight duration (in hours): ";
            cin >> flightDuration;

            cout << "Enter the ticket price: ";
            cin >> ticketPrice;

            cout << "Enter the flight status (Scheduled / Delayed / Emergency): ";
            cin >> flightStatus;

            if (flightStatus != "Scheduled")
            {
                do 
                {
                    cout << "Enter delay minutes (between 0 and 99): ";  
                    cin >> delay;

                    if (!(delay >= 0 && delay <= 99))
                        cout << "Delay minutes must be between 0 and 99. Try again!" << endl;

                } while (!(delay >= 0 && delay <= 99));

            }

            else
                delay = 0;

            Node flight(ID, sourceAirport, destAirport, airlineName, departureTime, flightDuration, ticketPrice, flightStatus, delay, 0); //innitial priority = 0
            
            newHeap.registerFlight(flight);
        }
        */
        
        if (choice == 1) // register - insert
        {
            int id;

            cout << "Enter the flight ID to register: " ;
            cin >> id;

            newHeap.registerFlight(id, tree);  // now this calss the newly added overloaded func of registerlight
            // CANNOT INSERT IN HEAP IS NOT IN BST!!!
            // check in bst first. if no exist. reject
            // if exists in bst, check duplicate in heap. if no, then register by taking data from heap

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
            newHeap.declareEmergency(tree);
        }

        else if (choice == 5)  // report flight delay
        {
            newHeap.reportFlightDelay(tree);
        }

        else if (choice == 6) // calc arrival time
        {
            if (newHeap.isEmpty())
                cout << "Empty heap!" << endl;

            else
            {
                int id;

                cout << "Enter the flight ID: ";
                cin >> id;

                string result = newHeap.calcArrivalTime(id);

                if (result != "")
                    cout << "Arrival time: " << result << endl;

            }
            

        }
        else if (choice == 7) // display departure board
        {
            newHeap.copyHeap(temp); // calling copying heap func - so that orig remains untouched
            temp.heapSort();  // it chops off root, put it in array -> so high priority in the last index
            temp.displayDepartureBoard();
        }

        else if (choice == 8)  // save records in file
        {
            if (newHeap.isEmpty())
                cout << "Empty heap. No flights to save!" << endl;

            else
            {
                ofstream outputFile("priority_flights.txt");

                if (!outputFile)
                    cout << "Error opening the file!" << endl;

                else
                {
                    newHeap.saveRecords(outputFile);
                    outputFile.close();

                    cout << "Records successfully saved to the file." << endl;
                }
            }
            
        }

        else if (choice == 9)  //load from file
        {
            ifstream inputFile("priority_flights.txt");

            if (!inputFile)
            {
                cout << "Error opening the file!" << endl;
            }

            else if (inputFile.peek() == EOF)  // incase file is empty
            {
                cout << "The file is empty. No records to load!" << endl;
                inputFile.close();
            }
            else
            {
                newHeap.loadRecords(inputFile, tree);
                inputFile.close();
            }
        }

        else if (choice == 0)  // exit
        {
            cout << "Program exited! "<< endl;
            return;
        }

        else
        {
            cout << "Invalid choice! Try again. " << endl;
        }


    } while(choice != 0);

    return ;
};


//#####################################################################################################3

// MODULE 3: GRAPHS
// built from heap
// deletion in heap = deletion of edge in graph = NO deletion in bst
// enter id in graph only. it takes rest of data from heap

struct Edge
{
    // graph strcture:
    // - vertices: airports
    // - edges: flight ids
    // - direction in flights: from source to destination

    // basically for each data being stored in graph - that is source aiport: two things are being identified: its dest and flight id
    int destinationIndex; // V. Vertices assigned to each aiport.
    int flightID;  // for entry and fare calc (from bst)
};

const int max_size = 30; // max airports
const int eachAirportFlightSize = 100;

struct Graph
{
    int V; // no of UNIQUE vertices - sort of count

    string airportName[max_size];  // structure to hold all aiports name
    Edge adj[max_size][eachAirportFlightSize]; // now this is adj list
    // though look likes 2d array, it is adj lsit maining links between vertixes
    int degree[max_size];  // total number of links of one airport (eg lAHORE = 8. lahore has 8 links in adj list)
    // - row here acts as adj list (vrtices label)

};

int findAirport(Graph& g, string name)  // searches efrom list of airportNames -> existing aiport names 
{
    for (int i = 0; i < g.V; i++)  // so basically the thing is, since graph have vertices, and we have each vertex as airport name
    // each vertex has index. so using that index, we access them and store data in there
    {
        if (g.airportName[i] == name)
            return i; // returning that index where that airport exists
    }

    return -1;  // not found - no exisiting record there
} // returns -1 if not found

int addAirport(Graph& g, string name)  // adds new aiport in graph
// it first needs to check whether aiport exists. if it does, return that index, else add one
{
    int index = findAirport(g, name);

    if (index != -1) // as in airport recird exits - not empty
        return index;

    if (g.V == max_size)  // if size fills
        return -1;

    g.airportName[g.V] = name;
    g.degree[g.V] = 0;

    g.V++;  // airport added, vertices incremented

    return g.V - 1;

} // returns -1 when size full of graph

// now since vertices/aiports adding func done -> need the create links between them -> edges
// eg: 101 Lahore to Islamabad
// 102 Lahore to Karachi
// so it form links of Lahore with 2 vertices: karachi and isl

void addEdge(Graph& g, int sourceI, int destI, int flightID)  // now connecting the vertices. addign linked flights to the adj list
{
    if (sourceI < 0 || sourceI >= g.V || destI < 0 || destI >= g.V) // check range (0 till size only)- both source and dest vertex index -> must be already exisiting in graph
    // since edge/link is to be formed, if airport/vertex does not exist, no edge to to be made
        return;

        // unlike heap - here's 0 index. so checking if not invalid (<0)

    if (g.degree[sourceI] >= eachAirportFlightSize) // checking ariport size (max was 100).so each airport can have 100 edges in its adj list
        return;

    int i = g.degree[sourceI] - 1;  // so here degree/count -> gives the index where that new edge is tobe srotred now

    while (i >= 0 && (g.adj[sourceI][i].flightID > flightID))  // since need to maintain the order -> asc flight id
    {
        g.adj[sourceI][i + 1] = g.adj[sourceI][i];  // shifting pos in case inserted id is greater thn  (shifts both. destination index and id)
        i--;
    }

    g.adj[sourceI][i + 1].destinationIndex = destI;  // at correct airport (row), and pos (i+ 1) -> this new edge is stored
    g.adj[sourceI][i + 1].flightID = flightID;

    g.degree[sourceI]++;   // edhe added. increment the count

}

void buildGraph(Graph& g, heap& h) // graph is constructed from heap
{
    g.V = 0; // since initial graph, previous ones deleted. it takes everything from heap as it is created

    for (int i = 0; i < max_size; i++)
        g.degree[i] = 0; // initial count for all as 0

    // now getting record details from heap - to put in grpah
    for (int i = 1; i <= h.getSize(); i++) // starting i from 1 -> since heap is from 1
    {
        Node flight = h.getFlight(i); // getting each flight detail from heap in loop

        // if ariports already as vertices in graph, instea dof reg them again -> getting index 
        int sourceI = addAirport(g, flight.sourceAirport); // getting index for source airport 
        int destI = addAirport(g, flight.destAirport); // now vertex for dest and source created for graph

        // before reg them, need to check if they already exist
        if (sourceI == -1 || destI == -1)
        {
            cout << "Cannot rgister. Size full! No more space to add airports. " << endl;
            continue;
        }

        addEdge(g, sourceI, destI, flight.flightID);  // now finally successfuuly registered - . after all checks
    }

    cout << "Graph successfully built from heap" << endl;
}

void displayNetwork(Graph& g) // this displays whole of the graph
{
    if (g.V == 0) // if no airports registered - empty
    {
        cout << "Empty graph! No record to display" << endl;
        return;
    }

    cout << "Airport Route Network: " << endl;

    for (int i = 0; i < g.V; i++) // traversing through graph;s adj list
    {
        cout << endl;
        cout << g.airportName[i] << " " << i << " :" << endl;

        if (g.degree[i] == 0) // no links/outgoing routes for that airport
            cout << "No outgoing flights. " << endl;
        
        else  // now if routes exists - print them
        {
            for (int j = 0; j < g.degree[i]; j++)
            {
                // for particular airport, at its count index starting from 0, each dest index and id is taken in loop
                int dest = g.adj[i][j].destinationIndex;  
                int id = g.adj[i][j].flightID;

                cout << "Flight " << id << ": " << g.airportName[dest];

                if (j < g.degree[i] - 1)
                    cout << " | ";
            }
        }

        cout << endl;

    }
}

void BFS(Graph& g, int source, int parent[], int d[], int parentFlight[])
{
    // queue operation - queue :
    int queue[max_size];
    int front = 0;
    int rear = -1;

    // now initially, for all vertices, parents and distance nill -> as in not reached as of yet
    for (int i = 0; i < g.V; i++)
    {
        parent[i] = -1;
        d[i] = -1;
        parentFlight[i]  = -1;
    }

    // since starting from soruce -> dsitance starts + enqueue it
    d[source] = 0;
    rear++; // incresment for next enqueue
    queue[rear] = source;

    while (front <= rear)  // take queue vertex -> then visit its adj vertices
    {
        int u = queue[front];
        front++;  // taking (dequeuing) from queue to visit its adj nodes
        

        for (int i = 0; i < g.degree[u]; i++) // now visiting all vertices from one point
        {
            int v = g.adj[u][i].destinationIndex;  // getting dest
            int flightID = g.adj[u][i].flightID;

            // visiting adj of airports now - for first itme
            if (d[v] == -1)
            {
                parent[v] = u;
                parentFlight[v] = flightID; // the id ued to reach each airport
                d[v] = d[u] + 1;

                rear++; // for adding in queue
                queue[rear] = v;
            }
        }
    }

}

// reachable airports -> linking routes from one source -> BFS

void reachableAirports(Graph& g)
{
    if (g.V == 0)  // no airport vertices
    {
        cout << "Graph is empty. No airport exists" << endl;
        return;
    }

    string sourceAirport;
    cout << "Enter the source airport: ";
    cin >> sourceAirport;

    int sourceIndex = findAirport(g, sourceAirport); // this returns -1 if not found

    if (sourceIndex == -1)
    {
        cout << "Aiport not found in the network. "<< endl;
        return;
    }

    int parent[max_size]; // list to sotre parent of each vertex. each index is sach airport/vertex
    int distance[max_size]; // stores dist of each vertex - from one edgeto other
    int parentFlight[max_size];

    BFS(g, sourceIndex, parent, distance, parentFlight); // now this calls bfs which access vertices of each node and searches all connected adj edges from  a vertex/airport

    cout << endl;
    cout << "Reachable aiports from " << g.airportName[sourceIndex] << ":" << endl;

    for (int i = 0; i < g.V; i++)
    {
        if (distance[i] != -1) // as in edges do exists
            cout << g.airportName[i] << ": " << distance[i] << " legs " <<endl;

    }
}


// fewest-leg route - bfs
// takes source and dest -> ive route, id, no of legs and total price - fare
// fewest always arent the cheapest

// reconstruct route: backward: eg: ahore -> karachi -> isl
// give links: isl parent karachi, karachi parent lahore

void fewestLegRoute(Graph& g, BST& tree)
{
    if (g.V == 0)
    {
        cout << "Graph is empty! No route to examine" << endl;
        return;
    }

    string sourceAirport, destAirport;

    cout << "Enter source airport: ";
    cin >> sourceAirport;

    cout << "Enter the destination airport: ";
    cin >> destAirport;

    int sourceIndex = findAirport(g, sourceAirport); // this checks if exists in graph -> and gives index
    int destIndex = findAirport(g, destAirport);

    if (sourceIndex == -1 || destIndex == -1) // does not exist
    {
        cout << "Airport not found! " << endl;
        return;
    }

    // now arrays/lists to hold parent and distance for each aiport

    int parent[max_size];
    int dist[max_size];
    int parentFlight[max_size];

    BFS(g, sourceIndex, parent, dist, parentFlight);

    if (dist[destIndex] == -1)
    {
        cout << "No route exists from this source to destination" << endl;
        return;
    }

    // now for backward path - without reccursion
    int pathAirports[max_size]; 
    int pathFlights[max_size];
    int count = 0;

    int current = destIndex;
    pathAirports[count] = current;

    while (current != sourceIndex)  // building route 
    {
        pathFlights[count] = parentFlight[current];
        current = parent[current];

        count++;
        pathAirports[count] = current;
    }

    // now total price:
    double totalFare = 0;

    for (int i = 0; i < count; i++)  // accessing that flights route fare and adding
    {
        BSTNode* flight = tree.search(pathFlights[i]);

        if (flight != nullptr)
            totalFare = totalFare + flight->ticketPrice;
    }

    // now displaying in order:
    
    cout << "Fewest Leg Route: " << endl;

    for (int i = count; i >= 0; i--)
    {
        cout << g.airportName[pathAirports[i]];
        cout << endl;

        if (i > 0)
            cout << "Flight " << pathFlights[i - 1]<< " -> ";
    }
    cout << endl;
    cout << "Number of legs (edges): " << dist[destIndex] << endl;
    cout << "Total fare: " << totalFare << endl;
}

// now all valid routes. DFS. searches deep 
// these all routes fare can be calc to define the cheapest one
// dfs needs backtracking eg lahore -> isl -> karachi
// once this path done, it comes back to lahore (reverse order) to reach other edges of same vertex

// imp
// - not to visit airport already in current route
// - finish exploration once dest reached
// - max = 4 legs
// - fare of completed route

// since dfs - need to return call -> but not recusively
// so using another array to hold the visited airports. we then access them -> to reverse back


void DFS(Graph& g, BST& tree, int current, int dest, bool visited[], int pathAirports[], int pathFlights[], int legs, double fare, double& lowestPrice, 
        bool& routeFound, int bestAirports[], int bestflights[], int& bestlegs)
{
    // printing route - dfs
    if (current == dest)
    {
        cout << "Route: ";

        for (int i = 0; i <= legs; i++) // no of legs is basically the route airports from one source to dest
        {
            // cout << g.airportName[pathAirports[i]];
            cout << g.airportName[pathAirports[i]] << " -> " << g.airportName[pathAirports[i + 1]] << " (Flight " << pathFlights[i] << ")" << endl;
            // cout << pathAirports[i];
            
            if (i < legs)
                cout << "Flight " << pathFlights[i] << " " << endl;
                cout << endl;
            
        }

        cout << "Legs: " << legs << endl;
        cout << "Total fare: " << fare << endl;
        cout << "----------------------------" << endl;

        // storing side by side - the min fare route
        if (!routeFound || fare < lowestPrice)
        {
            routeFound = true;
            lowestPrice = fare;
            bestlegs = legs;

            for (int i = 0; i <= legs; i++)
                bestAirports[i] = pathAirports[i];

            for (int i = 0; i < legs; i++)
                bestflights[i] = pathFlights[i];
        }

        return;
    }

    // max aloowed = 4
    if (legs == 4)
        return;

    // visiting every connected lfoght from that vertex now
    for (int i = 0; i < g.degree[current]; i++)
    {
        int next = g.adj[current][i].destinationIndex;
        int flightID = g.adj[current][i].flightID;

        // not visiting airport on this route
        if (visited[next])
            continue;

        BSTNode* flight = tree.search(flightID); // now calc for price

        if (flight == nullptr) // no flight 
            continue;
        
        visited[next] = true;

        pathFlights[legs] = flightID;
        pathAirports[legs + 1] = next;

        double fareP = fare + flight->ticketPrice;

        DFS(g, tree, next, dest, visited, pathAirports, pathFlights, legs+ 1, fareP, lowestPrice, routeFound, bestAirports, bestflights, bestlegs);

        visited[next] = false; // for backtrack
    }
}

void showAllRoutes(Graph& g, BST& tree)
{
    if (g.V == 0)
    {
        cout << "Graph is empty!" << endl;
        return;
    }

    string sourceAirport, destAirport;

    cout << "Enter source airport: ";
    cin >> sourceAirport;

    cout << "Enter destination airport: ";
    cin >> destAirport;

    int sourceIndex = findAirport(g, sourceAirport);
    int destIndex = findAirport(g, destAirport);


    if (sourceIndex == -1 || destIndex == -1)
    {
        cout << "Airport not found in graph network" << endl;
        return;
    }

    bool visited[max_size] = {}; // empty in  itialised array
    int pathAirport[max_size];
    int pathFlights[max_size];

    int bestAirports[max_size];
    int bestFlights[max_size];

    int bestLegs = 0;
    double lowestFare = 0;
    bool foundRoute = false;

    // starting from source
    pathAirport[0] = sourceIndex; // vsited. stored
    visited[sourceIndex] = true;

    DFS(g, tree, sourceIndex, destIndex, visited, pathAirport, pathFlights, 0, 0, lowestFare, foundRoute, bestAirports, bestFlights, bestLegs);

    if (!foundRoute)
    {
        cout << "No route exists less than equal to 4 legs. " <<endl;
        return;
    }

    cout << endl;
    cout << "####### LOWEST FARE ROUTE ########" << endl;
    cout << "Route:"<< endl;

    for (int i = 0; i <= bestLegs; i++) // now displaying cheap route
    {
        cout << g.airportName[bestAirports[i]] << " -> " << g.airportName[bestAirports[i + 1]] << " (Flight " << bestFlights[i] << ")" << endl;
    }

    cout << "Legs: " << bestLegs << endl;
    cout << "Total (lowest) fare: " << lowestFare << endl;
}



// #########

// integrated main
 
int main()  // main main function - manages both module's functions
{
    BST tree;
    heap newHeap;

    Graph graph;
    graph.V = 0; // veritices all 0 right now

    int choice;

    do
    {
        cout << endl;
        cout << "=================== FLIGHT MANAGEMENT SYSTEM ====================" << endl;
        cout << "1. Manage flight records (BST)" << endl;
        cout << "2. Runaway Command - Manage Flights Departure (Heap)" << endl;
        cout << "3. Airport Network - Find a route (graph) " << endl;
        cout << "0. Exit" << endl;
        cout << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) // bst management
            BSTmain(tree, newHeap);

        else if (choice == 2)  // heap management
            heapmain(newHeap, tree);

        else if (choice == 3) // graph
        {
            int graphChoice;

            do
            {
                cout << endl;
                cout << " ========== AIRPORT NETWORK - GRAPH OPERATIONS ========= "<< endl;
                cout << "1. Display Network" << endl;
                cout << "2. Reachable Airports (BFS)" << endl;
                cout << "3. Fewest-Leg Route (BFS)" << endl;
                cout << "4. Display all routes (DFS)" << endl;
                cout << "0. Exit" << endl;
                cout << endl;

                cout << "Enter your choice: ";
                cin >> graphChoice;

                if (graphChoice >= 1 && graphChoice <= 4)
                {
                    buildGraph(graph, newHeap);  // building heap when graphs command opens

                    if (graphChoice == 1) // display netwrok
                        displayNetwork(graph);
                    
                    else if (graphChoice == 2) // reacheable airports
                        reachableAirports(graph);

                    else if (graphChoice == 3)  // few leg
                        fewestLegRoute(graph, tree);

                    else if (graphChoice == 4) // display all routes
                        showAllRoutes(graph, tree);
                        
                }

                else if (graphChoice != 0)
                    cout << "Invalid choice! Try again" << endl;

            } while ((graphChoice != 0));
            
        }

        else if (choice == 0)  // exit
        {
            cout << "Exiting the program." << endl;
            return 0;
        }

        else
            cout << "Invalid choice! Please try again." << endl;

    } while (choice != 0);

    return 0;

};





