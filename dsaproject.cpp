#include <iostream>
#include <queue>
#include <stack>
#include <string>
using namespace std;

// Node for Linked List
struct Booking {
    int seatNo;
    string name;
    Booking* next;
};

Booking* head = NULL;

// Data Structures
queue<string> waitingList;          // Queue for waiting passengers
stack<pair<int, string>> cancelLog; // Stack for cancelled bookings
char seats[4][5];                   // 4x5 = 20 seats (Array)

// --- Initialize Seats ---
void initializeSeats() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 5; j++)
            seats[i][j] = 'A'; // 'A' = Available
}

// --- Display Seat Map ---
void displaySeats() {
    cout << "\nSeat Map (A = Available, B = Booked):\n";
    int num = 1;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) {
            cout << "[" << num << ":" << seats[i][j] << "] ";
            num++;
        }
        cout << endl;
    }
}

// --- Check if a seat is already booked ---
bool isSeatBooked(int seatNo) {
    Booking* temp = head;
    while (temp) {
        if (temp->seatNo == seatNo)
            return true;
        temp = temp->next;
    }
    return false;
}

// --- Add booking to linked list ---
void addBooking(int seatNo, string name) {
    Booking* newBooking = new Booking{seatNo, name, NULL};

    if (head == NULL)
        head = newBooking;
    else {
        Booking* temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newBooking;
    }

    int row = (seatNo - 1) / 5;
    int col = (seatNo - 1) % 5;
    seats[row][col] = 'B';

    cout << "Seat " << seatNo << " successfully booked for " << name << "!\n";
}

// --- Book a Seat (Choice-Based) ---
void bookSeat(string name) {
    displaySeats();
    int seatNo;
    cout << "Enter desired seat number (1-20): ";
    cin >> seatNo;

    if (seatNo < 1 || seatNo > 20) {
        cout << "Invalid seat number!\n";
        return;
    }

    int row = (seatNo - 1) / 5;
    int col = (seatNo - 1) % 5;

    if (seats[row][col] == 'B') {
        cout << "Seat " << seatNo << " is already booked. " << name << " added to waiting list.\n";
        waitingList.push(name);
        return;
    }

    addBooking(seatNo, name);
}

// --- Cancel Seat ---
void cancelSeat(int seatNo) {
    if (head == NULL) {
        cout << "No bookings available.\n";
        return;
    }

    Booking* temp = head;
    Booking* prev = NULL;
    bool found = false;
    string cancelledName;

    while (temp != NULL) {
        if (temp->seatNo == seatNo) {
            found = true;
            cancelledName = temp->name;
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;
            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    if (!found) {
        cout << "Seat not found or not booked.\n";
        return;
    }

    // Update seat map
    int row = (seatNo - 1) / 5;
    int col = (seatNo - 1) % 5;
    seats[row][col] = 'A';

    // Log cancellation
    cancelLog.push({seatNo, cancelledName});
    cout << "Booking cancelled for " << cancelledName << " (Seat No: " << seatNo << ")\n";

    // Assign to waiting passenger if available
    if (!waitingList.empty()) {
        string nextName = waitingList.front();
        waitingList.pop();
        addBooking(seatNo, nextName);
        cout << nextName << " from waiting list got Seat No " << seatNo << ".\n";
    }
}

// --- Undo Last Cancellation ---
void undoLastCancel() {
    if (cancelLog.empty()) {
        cout << "No recent cancellations to undo.\n";
        return;
    }

    pair<int, string> last = cancelLog.top();
    cancelLog.pop();

    int seatNo = last.first;
    int row = (seatNo - 1) / 5;
    int col = (seatNo - 1) % 5;

    if (seats[row][col] == 'B') {
        cout << "Undo failed: Seat already booked.\n";
        return;
    }

    addBooking(seatNo, last.second);
    cout << "Undo successful: " << last.second << " rebooked on Seat " << seatNo << ".\n";
}

// --- Display All Bookings & Waiting List ---
void displayBookings() {
    cout << "\n--- Confirmed Bookings ---\n";
    if (!head)
        cout << "No confirmed bookings.\n";
    else {
        Booking* temp = head;
        while (temp) {
            cout << "Seat " << temp->seatNo << " - " << temp->name << endl;
            temp = temp->next;
        }
    }

    cout << "\n--- Waiting List ---\n";
    if (waitingList.empty())
        cout << "No passengers in waiting list.\n";
    else {
        queue<string> tempQ = waitingList;
        while (!tempQ.empty()) {
            cout << tempQ.front() << endl;
            tempQ.pop();
        }
    }
}

// --- Main Function ---
int main() {
    initializeSeats();
    int choice;
    string name;
    int seatNo;

    do {
        cout << "\n==== Airline Seat Booking System (Choice-Based, 20 Seats) ====\n";
        cout << "1. Book Seat (Choose Seat)\n";
        cout << "2. Cancel Seat\n";
        cout << "3. Undo Last Cancellation\n";
        cout << "4. Display Bookings & Waiting List\n";
        cout << "5. View Seat Map\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter passenger name: ";
                cin >> name;
                bookSeat(name);
                break;
            case 2:
                cout << "Enter seat number to cancel: ";
                cin >> seatNo;
                cancelSeat(seatNo);
                break;
            case 3:
                undoLastCancel();
                break;
            case 4:
                displayBookings();
                break;
            case 5:
                displaySeats();
                break;
            case 6:
                cout << "Thank you for using the system!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}