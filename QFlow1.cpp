#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <iomanip>

using namespace std;

const int MAX_CUSTOMERS = 100;
const int TOTAL_COUNTERS = 3;
const int TOTAL_SERVICES = 3;
const int AVG_TIME = 5;

struct ContactInfo
{
    string phone;
    string address;
};

struct Customer
{
    int token;
    string name;
    string service;
    string status;
    bool priority;
    ContactInfo contact;
};

typedef Customer CustomerRecord;

struct Counter
{
    int number;
    bool available;
    int currentToken;
    int completed;
};

string serviceNames[TOTAL_SERVICES] =
{
    "Document Service",
    "Payment Service",
    "General Enquiry"
};

void documentService()
{
    cout << "Document service selected.\n";
}

void paymentService()
{
    cout << "Payment service selected.\n";
}

void enquiryService()
{
    cout << "General enquiry selected.\n";
}

void (*serviceActions[TOTAL_SERVICES])() =
{
    documentService,
    paymentService,
    enquiryService
};

class User
{
public:
    virtual void displayRole() = 0;

    virtual ~User()
    {
    }
};

class Staff : public User
{
public:
    void displayRole()
    {
        cout << "Role: Service Centre Staff\n";
    }
};

class CustomerUser : public User
{
public:
    void displayRole()
    {
        cout << "Role: Customer\n";
    }
};


class QueueManager;

class CustomerManager
{
private:
    CustomerRecord *customers;
    int customerCount;
    int nextToken;

    set<int> uniqueTokens;
    map<int, int> tokenPosition;

    static int totalRegistered;

public:

    CustomerManager()
    {
        customers = new CustomerRecord[MAX_CUSTOMERS];
        customerCount = 0;
        nextToken = 1001;
    }

    ~CustomerManager()
    {
        delete[] customers;
        customers = nullptr;
    }

    static int getTotalRegistered()
    {
        return totalRegistered;
    }

    int getCount() const
    {
        return customerCount;
    }

    // Using this pointer
    CustomerRecord& getRecord(int index)
    {
        return this->customers[index];
    }

    CustomerRecord* getPointer(int index)
    {
        if (index >= 0 && index < customerCount)
            return &customers[index];

        return nullptr;
    }

    void registerCustomer()
    {
        if (customerCount >= MAX_CUSTOMERS)
        {
            cout << "Customer limit reached!\n";
            return;
        }

        CustomerRecord c;

        c.token = 0;
        c.status = "Registered";

        cout << "\nEnter customer name: ";
        getline(cin >> ws, c.name);

        cout << "\nSelect Service\n";
        cout << "1. Document Service\n";
        cout << "2. Payment Service\n";
        cout << "3. General Enquiry\n";
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
            case 1:
                c.service = serviceNames[0];
                break;

            case 2:
                c.service = serviceNames[1];
                break;

            case 3:
                c.service = serviceNames[2];
                break;

            default:
                cout << "Invalid service choice!\n";
                return;
        }

        cout << "Enter phone number: ";
        cin >> c.contact.phone;

        cout << "Enter address: ";
        getline(cin >> ws, c.contact.address);

        int p;

        cout << "Priority customer? (1-Yes, 0-No): ";
        cin >> p;

        c.priority = (p == 1);

        customers[customerCount] = c;

        customerCount++;
        totalRegistered++;

        cout << "\nCustomer registered successfully!\n";
    }

    int generateToken(int index)
    {
        if (index < 0 || index >= customerCount)
            return -1;

        if (customers[index].token != 0)
            return -1;

        customers[index].token = nextToken;
        customers[index].status = "Waiting";

        uniqueTokens.insert(nextToken);
        tokenPosition[nextToken] = index;

        nextToken++;

        return customers[index].token;
    }

    void generatePendingTokens(QueueManager& qm);

    int recursiveSearch(int token, int index)
    {
        if (index >= customerCount)
            return -1;

        if (customers[index].token == token)
            return index;

        return recursiveSearch(token, index + 1);
    }


    void displayCustomer(CustomerRecord *ptr)
    {
        if (ptr == nullptr)
        {
            cout << "Customer not found.\n";
            return;
        }

        cout << "\nToken: " << ptr->token;
        cout << "\nName: " << ptr->name;
        cout << "\nService: " << ptr->service;
        cout << "\nPhone: " << ptr->contact.phone;
        cout << "\nStatus: " << ptr->status;
        cout << "\nPriority: "
             << (ptr->priority ? "Yes" : "No") << "\n";
    }

    void displayAll()
    {
        if (customerCount == 0)
        {
            cout << "No customers registered.\n";
            return;
        }

        for (int i = 0; i < customerCount; i++)
        {
            displayCustomer(&customers[i]);
        }
    }


    void searchCustomer()
    {
        int token;

        cout << "Enter token number: ";
        cin >> token;

        int index = recursiveSearch(token, 0);

        if (index == -1)
            cout << "Customer not found.\n";
        else
            displayCustomer(getPointer(index));
    }

    CustomerRecord* getAllCustomers()
    {
        return customers;
    }

    bool addLoadedCustomer(CustomerRecord c)
    {
        if (customerCount >= MAX_CUSTOMERS)
            return false;

        if (c.token != 0 && uniqueTokens.count(c.token))
            return false;

        customers[customerCount] = c;

        if (c.token != 0)
        {
            uniqueTokens.insert(c.token);
            tokenPosition[c.token] = customerCount;

            if (c.token >= nextToken)
                nextToken = c.token + 1;
        }

        customerCount++;
        totalRegistered++;

        return true;
    }

    friend void customerSummary(CustomerManager& cm);
};

int CustomerManager::totalRegistered = 0;

void customerSummary(CustomerManager& cm)
{
    cout << "\nTotal registered customers: "
         << cm.customerCount << "\n";
}

class QueueManager
{
private:
    list<int> priorityQueue;
    list<int> normalQueue;

public:

    void addToQueue(int token, bool priority)
    {
        if (priority)
            priorityQueue.push_back(token);
        else
            normalQueue.push_back(token);
    }

    void displayQueue()
    {
        cout << "\nPriority Queue: ";

        for (list<int>::iterator it = priorityQueue.begin();
             it != priorityQueue.end(); ++it)
        {
            cout << *it << " ";
        }

        cout << "\nNormal Queue: ";

        for (int token : normalQueue)
        {
            cout << token << " ";
        }

        cout << "\n";
    }

    bool isWaiting(int token)
    {
        return find(priorityQueue.begin(),
                    priorityQueue.end(), token)
                    != priorityQueue.end()
            ||
               find(normalQueue.begin(),
                    normalQueue.end(), token)
                    != normalQueue.end();
    }

    void removeToken(int token)
    {
        priorityQueue.remove(token);
        normalQueue.remove(token);
    }

    int getWaitingCount()
    {
        return (int)(priorityQueue.size() + normalQueue.size());
    }

    list<int>& getPriorityQueue()
    {
        return priorityQueue;
    }

    list<int>& getNormalQueue()
    {
        return normalQueue;
    }
};

void CustomerManager::generatePendingTokens(QueueManager& qm)
{
    bool generated = false;

    for (int i = 0; i < customerCount; i++)
    {
        if (customers[i].token == 0)
        {
            int token = generateToken(i);

            if (token != -1)
            {
                qm.addToQueue(token, customers[i].priority);

                cout << customers[i].name
                     << " received token " << token << "\n";

                generated = true;
            }
        }
    }

    if (!generated)
        cout << "No customers are waiting for tokens.\n";
}

class CounterManager
{
private:
    Counter counters[TOTAL_COUNTERS];

    int serviceStats[TOTAL_COUNTERS][TOTAL_SERVICES];

    bool compatibility[TOTAL_COUNTERS][TOTAL_SERVICES];

    int getServiceIndex(string service)
    {
        for (int i = 0; i < TOTAL_SERVICES; i++)
        {
            if (service == serviceNames[i])
                return i;
        }

        return -1;
    }

public:

    CounterManager()
    {
        for (int i = 0; i < TOTAL_COUNTERS; i++)
        {
            counters[i].number = i + 1;
            counters[i].available = true;
            counters[i].currentToken = 0;
            counters[i].completed = 0;

            for (int j = 0; j < TOTAL_SERVICES; j++)
                serviceStats[i][j] = 0;
        }

        compatibility[0][0] = true;
        compatibility[0][1] = false;
        compatibility[0][2] = true;

        compatibility[1][0] = false;
        compatibility[1][1] = true;
        compatibility[1][2] = true;

        compatibility[2][0] = true;
        compatibility[2][1] = true;
        compatibility[2][2] = false;
    }

    void allocateCustomer(CustomerManager& cm,
                          QueueManager& qm)
    {
        int selectedCounter = -1;
        int selectedToken = -1;
        int selectedService = -1;

        int lowestWorkload = numeric_limits<int>::max();

        for (int pass = 0; pass < 2; pass++)
        {
            list<int>& currentQueue =
                (pass == 0) ? qm.getPriorityQueue()
                            : qm.getNormalQueue();

            for (int token : currentQueue)
            {
                int index = cm.recursiveSearch(token, 0);

                if (index == -1)
                    continue;

                CustomerRecord *c = cm.getPointer(index);

                int service = getServiceIndex(c->service);

                if (service == -1)
                    continue;

                for (int k = 0; k < TOTAL_COUNTERS; k++)
                {
                    if (counters[k].available &&
                        compatibility[k][service])
                    {
                        int workload = counters[k].completed;

                        if (workload < lowestWorkload)
                        {
                            lowestWorkload = workload;
                            selectedCounter = k;
                            selectedToken = token;
                            selectedService = service;
                        }
                    }
                }

                if (selectedCounter != -1)
                    break;
            }

            if (selectedCounter != -1)
                break;
        }

        if (selectedCounter == -1)
        {
            cout << "No suitable counter available.\n";
            return;
        }

        int index = cm.recursiveSearch(selectedToken, 0);

        CustomerRecord *c = cm.getPointer(index);

        c->status = "In Service";

        counters[selectedCounter].available = false;
        counters[selectedCounter].currentToken = selectedToken;

        qm.removeToken(selectedToken);

        serviceStats[selectedCounter][selectedService]++;

        cout << "\nToken " << selectedToken
             << " allocated to Counter "
             << selectedCounter + 1 << "\n";

        serviceActions[selectedService]();
    }

    void completeService(CustomerManager& cm)
    {
        int number;

        cout << "Enter counter number: ";
        cin >> number;

        if (number < 1 || number > TOTAL_COUNTERS)
        {
            cout << "Invalid counter number.\n";
            return;
        }

        int index = number - 1;

        if (counters[index].available)
        {
            cout << "Counter is already available.\n";
            return;
        }

        int token = counters[index].currentToken;

        int customerIndex = cm.recursiveSearch(token, 0);

        if (customerIndex != -1)
            cm.getRecord(customerIndex).status = "Completed";

        counters[index].available = true;
        counters[index].currentToken = 0;
        counters[index].completed++;

        cout << "Service completed successfully.\n";
    }

    void displayCounters()
    {
        for (int i = 0; i < TOTAL_COUNTERS; i++)
        {
            cout << "\nCounter " << i + 1;
            cout << "\nStatus: "
                 << (counters[i].available
                     ? "Available" : "Busy");

            cout << "\nCompleted services: "
                 << counters[i].completed << "\n";
        }
    }

    void displayCounterReport()
    {
        cout << "\nCounter-wise report\n";

        for (int i = 0; i < TOTAL_COUNTERS; i++)
        {
            cout << "\nCounter " << i + 1 << "\n";

            for (int j = 0; j < TOTAL_SERVICES; j++)
            {
                cout << serviceNames[j] << ": "
                     << serviceStats[i][j] << "\n";
            }
        }
    }

    friend void showAvailableCounters(CounterManager& cm);
};

void showAvailableCounters(CounterManager& cm)
{
    cout << "\nAvailable counters: ";

    for (int i = 0; i < TOTAL_COUNTERS; i++)
    {
        if (cm.counters[i].available)
            cout << cm.counters[i].number << " ";
    }

    cout << "\n";
}


inline int calculateWaitingTime(int peopleAhead,
                                int averageTime)
{
    return peopleAhead * averageTime;
}

 //Call by value
void displayWaitingTime(int minutes)
{
    cout << "Estimated waiting time: "
         << minutes << " minutes.\n";
}

// Call by reference

void increaseCount(int& count)
{
    count++;
}

void estimateWaitingTime(CustomerManager& cm,
                         QueueManager& qm)
{
    int token;

    cout << "Enter token number: ";
    cin >> token;

    int index = cm.recursiveSearch(token, 0);

    if (index == -1)
    {
        cout << "Customer not found.\n";
        return;
    }

    CustomerRecord *c = cm.getPointer(index);

    if (c->status == "Completed")
    {
        cout << "Service already completed.\n";
        return;
    }

    if (c->status == "In Service")
    {
        cout << "Service is currently in progress.\n";
        return;
    }

    if (c->status != "Waiting")
    {
        cout << "Token has not been generated.\n";
        return;
    }

    int peopleAhead = 0;
    bool found = false;

    if (c->priority)
    {
        for (int t : qm.getPriorityQueue())
        {
            if (t == token)
            {
                found = true;
                break;
            }

            increaseCount(peopleAhead);
        }
    }
    else
    {
        peopleAhead = (int)qm.getPriorityQueue().size();

        for (int t : qm.getNormalQueue())
        {
            if (t == token)
            {
                found = true;
                break;
            }

            increaseCount(peopleAhead);
        }
    }

    if (!found)
    {
        cout << "Token is not in the waiting queue.\n";
        return;
    }

    int waitingTime =
        calculateWaitingTime(peopleAhead, AVG_TIME);

    cout << "Customers ahead: " << peopleAhead << "\n";

    displayWaitingTime(waitingTime);
}

void customerHistory(CustomerManager& cm)
{
    cout << "\nSearch customer details\n";

    cm.searchCustomer();

    cout << "\nCustomer history\n";

    cm.displayAll();
}


void generateReport(CustomerManager& cm,
                    CounterManager& counterManager)
{
    CustomerRecord *data = cm.getAllCustomers();

    vector<int> tokens;
    vector<int> completedTokens;
    vector<string> statuses;

    int waiting = 0;
    int inService = 0;
    int completed = 0;

    int serviceCount[TOTAL_SERVICES] = {0};

    for (int i = 0; i < cm.getCount(); i++)
    {
        if (data[i].token != 0)
            tokens.push_back(data[i].token);

        statuses.push_back(data[i].status);

        if (data[i].status == "Waiting")
            waiting++;
        else if (data[i].status == "In Service")
            inService++;
        else if (data[i].status == "Completed")
        {
            completed++;
            completedTokens.push_back(data[i].token);
        }

        for (int j = 0; j < TOTAL_SERVICES; j++)
        {
            if (data[i].service == serviceNames[j])
                serviceCount[j]++;
        }
    }

    cout << "\n========== SERVICE REPORT ==========\n";

    cout << "Total customers: " << cm.getCount();
    cout << "\nWaiting: " << waiting;
    cout << "\nIn service: " << inService;
    cout << "\nCompleted: " << completed << "\n";

    for (int i = 0; i < TOTAL_SERVICES; i++)
    {
        cout << serviceNames[i] << ": "
             << serviceCount[i] << "\n";
    }

    
    sort(tokens.begin(), tokens.end());

    cout << "\nSorted tokens: ";

    for (int t : tokens)
        cout << t << " ";

    if (!tokens.empty())
    {
        int target = tokens[0];

        if (find(tokens.begin(), tokens.end(), target)
            != tokens.end())
            cout << "\nToken found using find().\n";
    }

    int completedCount =
        count(statuses.begin(), statuses.end(), "Completed");

    cout << "Completed records using count(): "
         << completedCount << "\n";

    reverse(completedTokens.begin(), completedTokens.end());

    cout << "Completed tokens in reverse order: ";

    for (int t : completedTokens)
        cout << t << " ";

    if (!tokens.empty())
    {
        cout << "\nMinimum token: "
             << *min_element(tokens.begin(), tokens.end());

        cout << "\nMaximum token: "
             << *max_element(tokens.begin(), tokens.end());
    }

    cout << "\n";

    counterManager.displayCounterReport();
}

class FileManager
{
public:

    void saveRecords(CustomerManager& cm)
    {
        ofstream file("customers.txt");

        if (!file.is_open())
        {
            throw runtime_error("Unable to open file for saving.");
        }

        CustomerRecord *data = cm.getAllCustomers();

        for (int i = 0; i < cm.getCount(); i++)
        {
            file << data[i].token << "|"
                 << data[i].name << "|"
                 << data[i].service << "|"
                 << data[i].priority << "|"
                 << data[i].status << "|"
                 << data[i].contact.phone << "|"
                 << data[i].contact.address << "\n";
        }

        if (!file.good())
            throw runtime_error("File writing error.");

        file.close();

        cout << "Records saved successfully.\n";
    }

    void loadRecords(CustomerManager& cm,
                     QueueManager& qm)
    {
        ifstream file("customers.txt");

        if (!file.is_open())
        {
            throw runtime_error("Unable to open customers.txt.");
        }

        string line;
        int loaded = 0;

        while (getline(file, line))
        {
            stringstream ss(line);
            string field;
            vector<string> fields;

            while (getline(ss, field, '|'))
                fields.push_back(field);

            if (fields.size() != 7)
                continue;

            CustomerRecord c;

            try
            {
                c.token = stoi(fields[0]);
                c.name = fields[1];
                c.service = fields[2];
                c.priority = (fields[3] == "1");
                c.status = fields[4];
                c.contact.phone = fields[5];
                c.contact.address = fields[6];
            }
            catch (const exception&)
            {
                continue;
            }

            if (cm.addLoadedCustomer(c))
            {
                loaded++;

                if (c.status == "Waiting" && c.token != 0)
                    qm.addToQueue(c.token, c.priority);
            }
        }

        file.close();

        cout << loaded << " record(s) loaded.\n";
    }
};

void testCaseOverview()
{
    int passed = 0;
    int failed = 0;

    vector<int> testValues;

    testValues.push_back(10);
    testValues.push_back(20);
    testValues.push_back(30);

    if (testValues.size() == 3)
        passed++;
    else
        failed++;

    if (find(testValues.begin(), testValues.end(), 20)
        != testValues.end())
        passed++;
    else
        failed++;

    if (count(testValues.begin(), testValues.end(), 10) == 1)
        passed++;
    else
        failed++;

    if (*min_element(testValues.begin(), testValues.end()) == 10)
        passed++;
    else
        failed++;

    if (*max_element(testValues.begin(), testValues.end()) == 30)
        passed++;
    else
        failed++;

    cout << "\nTEST CASE OVERVIEW\n";
    cout << "Number of test cases: " << passed + failed;
    cout << "\nPassed: " << passed;
    cout << "\nFailed: " << failed << "\n";
}

int main()
{
    CustomerManager customerManager;
    QueueManager queueManager;
    CounterManager counterManager;
    FileManager fileManager;

    Staff staff;
    CustomerUser customer;
    User *userPointer = &staff;
    userPointer->displayRole();

    int choice;

    do
    {
        cout << "\n===== SMART SERVICE QUEUE SYSTEM =====\n";
        cout << "1. Customer Registration Module\n";
        cout << "2. Token Generation Module\n";
        cout << "3. Queue Management Module\n";
        cout << "4. Counter Allocation Module\n";
        cout << "5. Waiting Time Estimation Module\n";
        cout << "6. Customer Search and History Module\n";
        cout << "7. Report Generation Module\n";
        cout << "8. File Management Module\n";
        cout << "9. Complete Service\n";
        cout << "10. Display Counter Status\n";
        cout << "11. Test Case Overview\n";
        cout << "12. Customer Summary\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter a valid number.\n";
            continue;
        }

        try
        {
            switch (choice)
            {
                case 1:
                    customerManager.registerCustomer();
                    break;

                case 2:
                    customerManager.generatePendingTokens(queueManager);
                    break;

                case 3:
                    queueManager.displayQueue();
                    break;

                case 4:
                    counterManager.allocateCustomer(
                        customerManager, queueManager);
                    break;

                case 5:
                    estimateWaitingTime(
                        customerManager, queueManager);
                    break;

                case 6:
                    customerHistory(customerManager);
                    break;

                case 7:
                    generateReport(
                        customerManager, counterManager);
                    break;

                case 8:
                {
                    int fileChoice;

                    cout << "1. Save Records\n";
                    cout << "2. Load Records\n";
                    cout << "Enter choice: ";
                    cin >> fileChoice;

                    if (fileChoice == 1)
                        fileManager.saveRecords(customerManager);
                    else if (fileChoice == 2)
                        fileManager.loadRecords(
                            customerManager, queueManager);
                    else
                        cout << "Invalid file choice.\n";

                    break;
                }

                case 9:
                    counterManager.completeService(customerManager);
                    break;

                case 10:
                    counterManager.displayCounters();
                    showAvailableCounters(counterManager);
                    break;

                case 11:
                    testCaseOverview();
                    break;
                    
                case 12:
                    customerSummary(customerManager);
                    break;

                case 0:
                    cout << "Thank you for using the system.\n";
                    break;

                default:
                    cout << "Invalid menu choice.\n";
            }
        }
        catch (const exception& e)
        {
            cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 0);

    return 0;
}
