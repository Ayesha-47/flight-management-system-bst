#include <iostream>
#include <cstring>
#include <fstream>
#include <string>  // !!! IMP for stoi conversions etc

using namespace std;

// Project: Flight Management system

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
    string arrivalTime;        // 11:15
    double flightDuration;     // 1.75 hours / 1:45
    int ticketPrice;        // 18000
    string status;          // scheduled

    // constructor - parameterized
    Node(int id, string source, string dest, string airlineN, string departureT, string arrivalT, double duration, int tPrice, string Fstatus)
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
    }
};

class BST
{
public:
    Node* root;

    BST()  // constructor
    {
        root = nullptr;
    }

    void insert(int fID, string sAirport, string dAirport, string airlineName, string depTime, string arriveTime, double Fduration, int price, string state)
    {
        Node* newNode = new Node(fID, sAirport, dAirport, airlineName, depTime, arriveTime, Fduration, price, state);  // node to add
        
        Node* temp = root;  // temp starts the search from root and moves till correct pos found
        Node* trailTemp = nullptr;   // it trails temp pointer -> to remember the prev node visited by temp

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
    }

    Node* search(int key)
    {
        Node* searchTemp = root; // temp variable to begin search from root

        while ((searchTemp != nullptr) && (searchTemp->flightID != key))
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

    Node* transplant(Node* replaceN, Node* ReplacerN)
    {
        if (replaceN->parent == NULL)
            root = ReplacerN;

        else if (replaceN == replaceN->parent->left)
            replaceN->parent->left = ReplacerN;
        
        else
            replaceN->parent->right = ReplacerN;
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
            Node* successorN = minimum(temp->right);  // finding successor to replace delete node with

            if (successorN->parent != temp)
            {
                transplant(successorN, successorN->right);
                successorN->right = temp->right;  // attaching node of del's (temp's) right subtree to searchPtr;
                temp->right->parent = temp;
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
            cout << x->arrivalTime << " ";
            cout << x->flightDuration << " ";
            cout << x->ticketPrice << " ";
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
            cout << "Inorder: ";
            inorder(root);
            cout << endl;
        }
    }

    void flightDuration(int key)
    {
        Node* temp = search(key);

        if (temp == nullptr)
        {
            cout << "Flight not found! " << endl;
            return;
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

            cout << "Flight Duration (ETA): " << ETA << endl;

            // now for delayed/early/ on time -> need arrival time - it is in string -> conversion

            string arr = temp->arrivalTime;  // "11:15"

            double arrHours = stoi(arr.substr(0, 2)); // 11
            double arrMins = stoi(arr.substr(3, 2));  // 15

            double totalArrivMins = arrHours*60 + arrMins;   // 11*60 = 660 + 15 = 675

            if (totalArrivMins > totalMin)
                cout << "Flight is delayed! " << endl;
            
            else if (totalArrivMins < totalMin)
                cout << "Flight is early! " << endl;
            
            else
                cout << "Flight is on time! " << endl;

        }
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
            cout << "Arrival time: " << temp->arrivalTime << endl;
            cout << "Flight Duration: " << temp->flightDuration << endl;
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

    void saveRecords(Node* temp, ofstream& outputFile)  // writing to file
    {
        if (temp == nullptr) // if empty tree - nothing to print
            return;

        else
        {
            saveRecords(temp->left, outputFile);  // since inorder: left, node, right

            outputFile << temp->flightID << " " << temp->sourceAirport << " " << temp->destAirport << " " << temp->airline << " " << temp->departureTime << " " << temp->arrivalTime << " " << temp->flightDuration << " " << temp->ticketPrice << " " << temp->status << endl;

            saveRecords(temp->right, outputFile); // now right side
        }
        display();
    }

    void loadRecords(ifstream& inputFile)  // reading - ifstream
    {
        int ID, ticketPrice;
        double flightDuration;
        string sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightStatus;

        string line;

        while (inputFile >> ID)  // reading from file - get line gives in string -> so need conv for int and double data!!
        {
            ID = stoi(line);  // converting string to int

            getline(inputFile, sourceAirport, ' ');
            getline(inputFile, destAirport, ' ');
            getline(inputFile, airlineName, ' ');
            getline(inputFile, departureTime, ' ');
            getline(inputFile, arrivalTime, ' ');

            getline(inputFile, line, ' ');
            flightDuration = stod(line); // needed conversion from string to double

            getline(inputFile, line, ' ');
            ticketPrice = stoi(line); // conversion to int

            getline(inputFile, flightStatus);

            insert(ID, sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightDuration, ticketPrice, flightStatus);
            // once read from file, we add the data to the tree.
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
        cout << "6. Surprise feature (searching flights through route) " << endl;
        cout << "7. Save flights to file " << endl;
        cout << "8. Loads flights from file " << endl;
        cout << "9. Exit " << endl;

        cout << endl;
        cout << "Enter a choice: ";
        cin >> choice;

        if (choice == 1)  // insertion
        {
            int ID, ticketPrice;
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

            cout << "Enter the flight status (scheduled/delayed/cancelled): ";
            cin >> flightStatus;

            tree.insert(ID, sourceAirport, destAirport, airlineName, departureTime, arrivalTime, flightDuration, ticketPrice, flightStatus);
            cout << "Flight successfully added!" << endl;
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
                    tree.display();
                    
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

                tree.deletion(key);
                cout << "Flight successfully deleted!" << endl;
            }
        }
        

        else if (choice == 4) // display
        {
            tree.display();
        }

        else if (choice == 5) // flight duration
        {
            int key;
            cout << "Enter the flight ID to calculate flight duration: ";
            cin >> key;

            tree.flightDuration(key);
        }

        else if (choice == 6) // search by route
        {
            tree.searchByRoute();
        }

        else if (choice == 7) // save to file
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

        else if (choice == 8) // load from file
        {
            ifstream inputFile("flights.txt");  // accessing the file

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

        else if (choice == 9) // exit
        {
            cout << "Exiting the program!" << endl;
        }

        else
        {
            cout << "Invalid choice! Please try again." << endl;
        }

    }while(choice != 9);
};