#include <iostream>
#include <cstring>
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

    double expectedArrivalTime; // not by user. rather prog calc and stoes is (UPD)

    double flightDuration;     // 1.75 hours / 1:45
    
    string status;          // scheduled / delayed / cancelled  -> INITIALLY ALL SCHEDULED
    // ETA gives ontime, early, delayed

    // constructor - parameterized
    Node(int id, string source, string dest, string airlineN, string departureT, double eta, double duration, string status)
    {
        left = nullptr;
        right = nullptr;
        parent = nullptr;

        flightID = id;
        sourceAirport = source;
        destAirport = dest;
        airline = airlineN;
        departureTime = departureT;

        expectedArrivalTime = 0;  // initialised as 0. now prog will calc for each flight itself and stores here

        flightDuration = duration;
        
        this->status = "Scheduled";  // all flrights initially as scheduled
    }
};

// !!! UPDATE: No arrivaltime, titcket price needed right now -> remove them + do not take them as input

class BST
{
public:
    Node* root;

    BST()  // constructor
    {
        root = nullptr;
    }

    void insert(int fID, string sAirport, string dAirport, string airlineName, string depTime, double eta, double Fduration, string Fstatus)// in main - Fstatus is fixed as scheduled (UPD)
    {
        Node* newNode = new Node(fID, sAirport, dAirport, airlineName, depTime, eta, Fduration, Fstatus);  // node to add
        
        Node* temp = root;  // temp starts the search from root and moves till correct pos found
        Node* trailTemp = nullptr;   // it trails temp pointer -> to remember the prev node visited by temp (parent)

        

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

    Node* search(int key)
    {
        Node* searchTemp = root; // temp variable to begin search from root

        while ((searchTemp != nullptr) && (searchTemp->flightID != key))  // that is, if same id's found -> it returns that id (searchtemp)
        {
            if (key < searchTemp->flightID)
                searchTemp = searchTemp->left;
            
            else
                searchTemp = searchTemp->right;
        }

        return searchTemp;
    }

    Node* minimum(Node* temp)  // min value -> in right subtree, left most node
    {
        while (temp->left != nullptr)
        {
            temp = temp->left;
        }

        return temp;
    }

    void transplant(Node* replaceN, Node* ReplacerN)  //replace nodes -> when key deleted, need to cover up space -> successor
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
        Node* temp = search(key); // search for correct pos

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
            Node* successorN = minimum(temp->right);  // finding successor to replace delete node with-> right subtrees' leftmost node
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


    void inorder (Node* x)  // left root right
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

    double flightDuration(int key)  // !!! UPDATE: No arrivalTime is there anymore in data members. So use ETA for prog to cacl arrival tim eitslef
    // using departure time + flightduration
    {
        Node* temp = search(key);

        if (temp == nullptr)
        {
            cout << "Flight not found! " << endl;
            return 0;
        }

        else
        {
            string depT = temp->departureTime;
            double duration = temp->flightDuration;

            double minDuration = duration * 60;  // converting 1.75 into minutes -> 1.75*60 = 105 mins

            // conversion of hours to min (for depT)
            double depHours = stoi(depT.substr(0, 2));  // first two chars -> hours (09)
            double depMins = stoi(depT.substr(3, 2)); // last wo chars -> min ones (30)
        
            // now converting:
            double minsConv = depHours*60;  // 09*60  
            double totalMin = minsConv + depMins + minDuration;   // conversionnn done

            double ETA = totalMin / 60;  // converting back to hours
            return ETA; // gives the calculate ETA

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
        Node* node= search(key);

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
            deletion(key);

        else if (changeStatus == "Delayed")
        {
            double delayTime;
            cout << "Enter the delayed minutes: ";
            cin >> delayTime; 

            node = search(key);
            node->status = "Delayed";  // updating status

            double NETA = node->expectedArrivalTime + delayTime / 60;
            cout << "Previous expected time of arrival: " << node->expectedArrivalTime << " (hours)" << endl;
            cout << "Updated expected time of arriaval: " << NETA << endl;
            node->expectedArrivalTime = NETA;  // updated  
        }

        else if (changeStatus == "Early") // flight is early when it departed early 
        {
            string newDepTime;
            cout << "Enter the new departure time (hh:mm): " << newDepTime << endl;
            cin >> newDepTime;

            node->departureTime = newDepTime;
            node->status = "Early";

        
            double NETA = flightDuration(key);

            cout << "Updated expected time of arriaval: " << NETA  << endl;  
    
            node->expectedArrivalTime = NETA; // updated stored
        }
        cout << "Record updated successfully!" << endl;
    }

    // special featured function - searching flights of same route - displays list
    void searchByRoute(Node* temp, string DAirport, string SAirport, bool& found)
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

    void saveRecords(Node* temp, ofstream& outputFile)  // writing to file
    {
        if (temp == nullptr) // if empty tree - nothing to print
            return;

        else
        {
            saveRecords(temp->left, outputFile);  // since inorder: left, node, right

            outputFile << temp->flightID << "," << temp->sourceAirport << "," << temp->destAirport << "," << temp->airline << "," << temp->departureTime << "," << flightDuration(temp->flightID) << "," << temp->flightDuration << "," << temp->status << endl;

            saveRecords(temp->right, outputFile); // now right side
        }
        // display();
    }

    void loadRecords(ifstream& inputFile)  // reading - ifstream
    {
        int ID;
        double flightDuration, expectedArrivalTime;
        string sourceAirport, destAirport, airlineName, departureTime, flightStatus;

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

            getline(inputFile, line, ',');
            expectedArrivalTime = stod(line);

            getline(inputFile, line, ',');  // as in string
            flightDuration = stod(line);


            getline(inputFile, flightStatus);

            if (search(ID) == nullptr)  // skipping out if record already loaded in file
                insert(ID, sourceAirport, destAirport, airlineName, departureTime, expectedArrivalTime, flightDuration, flightStatus);
        }
    }

    
};

int main()
{
    BST tree;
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
            double flightDuration;
            double eta = 0;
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

                tree.insert(ID, sourceAirport, destAirport, airlineName, departureTime, eta, flightDuration, flightStatus);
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

                Node* result = tree.search(key);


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

    }while(choice != 0);
};
