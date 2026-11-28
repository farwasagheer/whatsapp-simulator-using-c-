#include <iostream>
#include <string>
#include <ctime>
#include <limits>
using namespace std;

// Function to clear screen
void clearScreen() {
#ifdef _WIN32
    system("cls");  // Clear console on Windows
#else
    system("clear"); // Clear console on Linux/Mac
#endif
}

// Function to pause the screen until user presses Enter
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
    cin.get(); // Wait for Enter
}

// Structure to store user information
struct User {
    string phoneNumber;
    string name;
    string status;

    // Constructor: sets default values
    User() {
        phoneNumber = "";
        name = "";
        status = "Hey there! I am using WhatsApp.";
    }

    // Function to set user data
    void setUser(string phone, string userName) {
        phoneNumber = phone;
        name = userName;
    }
};

// Structure to store message information
struct Message {
    string sender;
    string content;
    time_t timestamp;

    // Constructor initializes empty message with current time
    Message() {
        sender = "";
        content = "";
        timestamp = time(0);
    }

    // Function to set message data
    void setMessage(string senderName, string messageContent) {
        sender = senderName;
        content = messageContent;
        timestamp = time(0); // Current system time
    }
};

// Node structure for linked list of messages
struct MessageNode {
    Message message; // Stores message data
    MessageNode* next; // Pointer to next node

    // Constructor initializes pointer to NULL
    MessageNode() {
        next = NULL;
    }
};

// Class to manage chat (linked list of messages)
class Chat {
private:
    MessageNode* head; // First message
    MessageNode* tail; // Last message

public:
    // Constructor initializes empty chat
    Chat() {
        head = NULL;
        tail = NULL;
    }

    // Function to send message (add at end)
    void sendMessage(string sender, string content) {
        MessageNode* newNode = new MessageNode();
        newNode->message.setMessage(sender, content);

        if (head == NULL) { // Empty chat
            head = tail = newNode;
        } else {
            tail->next = newNode; // Add at end
            tail = newNode;
        }
    }

    // Function to delete last message
    void deleteLastMessage() {
        if (head == NULL) { // No messages
            cout << "No messages to delete!\n";
            return;
        }

        if (head == tail) { // Only one message
            delete head;
            head = tail = NULL;
            return;
        }

        // Traverse to second last message
        MessageNode* temp = head;
        while (temp->next != tail) {
            temp = temp->next;
        }

        delete tail; // Delete last message
        tail = temp;
        tail->next = NULL;
    }

    // Function to display all messages
    void displayMessages() {
        MessageNode* temp = head;
        while (temp != NULL) {
            string timeStr = ctime(&temp->message.timestamp);
            if (!timeStr.empty() && timeStr[timeStr.length() - 1] == '\n')
                timeStr.erase(timeStr.length() - 1); // Remove newline

            cout << "[" << timeStr << "] " << temp->message.sender << ": "
                 << temp->message.content << endl;
            temp = temp->next;
        }
    }

    // Destructor to free memory
    ~Chat() {
        while (head != NULL) {
            MessageNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Class for WhatsApp Group
class Group {
public:
    string groupName;       // Group name
    string members[50];     // Array of member names
    int memberCount;        // Number of members
    Chat groupChat;         // Each group has a chat

    // Constructor
    Group() {
        groupName = "";
        memberCount = 0;
    }

    // Create group by name
    void createGroup(string name) {
        groupName = name;
    }

    // Add member to group
    void addMember(string member) {
        if (memberCount < 50) {
            members[memberCount++] = member;
        } else {
            cout << "Group is full!\n";
        }
    }

    // Display group info
    void displayGroupDetails() {
        cout << "Group Name: " << groupName << endl;
        cout << "Members:\n";
        for (int i = 0; i < memberCount; i++)
            cout << "- " << members[i] << endl;
    }

    // Send message in group
    void sendGroupMessage(string sender, string content) {
        groupChat.sendMessage(sender, content);
    }

    // Delete last message in group
    void deleteLastGroupMessage() {
        groupChat.deleteLastMessage();
    }

    // Display group chat
    void displayGroupChat() {
        cout << "Group Chat for " << groupName << ":\n";
        groupChat.displayMessages();
    }
};

// Node structure for call history stack
struct CallNode {
    string caller;
    string receiver;
    time_t timestamp;
    CallNode* next;

    CallNode() {
        next = NULL;
    }
};

// Class to manage call history (stack)
class CallHistory {
private:
    CallNode* top; // Top of stack

public:
    CallHistory() {
        top = NULL;
    }

    // Add a new call (push)
    void addCall(string caller, string receiver) {
        CallNode* newNode = new CallNode();
        newNode->caller = caller;
        newNode->receiver = receiver;
        newNode->timestamp = time(0);
        newNode->next = top; // Point to previous top
        top = newNode;       // Update top
    }

    // Display all calls
    void displayCallHistory() {
        CallNode* temp = top;
        while (temp != NULL) {
            string timeStr = ctime(&temp->timestamp);
            if (!timeStr.empty() && timeStr[timeStr.length() - 1] == '\n')
                timeStr.erase(timeStr.length() - 1);

            cout << "Call from " << temp->caller
                 << " to " << temp->receiver
                 << " at " << timeStr << endl;
            temp = temp->next;
        }
    }

    // Destructor to free memory
    ~CallHistory() {
        while (top != NULL) {
            CallNode* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// Main WhatsApp application class
class WhatsApp {
private:
    User users[50];     // Array of users
    int userCount;
    Group groups[10];   // Array of groups
    int groupCount;
    CallHistory callHistory; // Call history stack

public:
    WhatsApp() {
        userCount = 0;
        groupCount = 0;
    }

    // Register a new user
    void registerUser(string phone, string name) {
        if (userCount < 50) {
            users[userCount++].setUser(phone, name);
            cout << "User registered successfully!\n";
        } else {
            cout << "User limit reached!\n";
        }
    }

    // Create a new group
    void createGroup(string name) {
        if (groupCount < 10) {
            groups[groupCount++].createGroup(name);
            cout << "Group created successfully!\n";
        } else {
            cout << "Group limit reached!\n";
        }
    }

    // Add member to existing group
    void addGroupMember(string groupName, string member) {
        for (int i = 0; i < groupCount; i++) {
            if (groups[i].groupName == groupName) {
                groups[i].addMember(member);
                return;
            }
        }
        cout << "Group not found!\n";
    }

    // Send message to group
    void sendMessageToGroup(string groupName, string sender, string content) {
        for (int i = 0; i < groupCount; i++) {
            if (groups[i].groupName == groupName) {
                groups[i].sendGroupMessage(sender, content);
                return;
            }
        }
        cout << "Group not found!\n";
    }

    // Display group chat
    void displayGroupChat(string groupName) {
        for (int i = 0; i < groupCount; i++) {
            if (groups[i].groupName == groupName) {
                groups[i].displayGroupChat();
                return;
            }
        }
        cout << "Group not found!\n";
    }

    // Make a call
    void makeCall(string caller, string receiver) {
        callHistory.addCall(caller, receiver);
        cout << "Call made successfully!\n";
    }

    // Display all users
    void displayAllUsers() {
        cout << "Registered Users:\n";
        for (int i = 0; i < userCount; i++)
            cout << users[i].name << " (" << users[i].phoneNumber << ")\n";
    }

    // Display all groups
    void displayAllGroups() {
        for (int i = 0; i < groupCount; i++)
            groups[i].displayGroupDetails();
    }

    // Display all call history
    void displayAllCallHistory() {
        callHistory.displayCallHistory();
    }
};

// Main function
int main() {
    WhatsApp app; // Create WhatsApp object
    int choice;
    string phone, name, groupName, sender, content, member;

    while (true) {
        // Menu
        cout << "\nWhatsApp Simulation Menu\n";
        cout << "1. Register User\n";
        cout << "2. Create Group\n";
        cout << "3. Add Member to Group\n";
        cout << "4. Send Message to Group\n";
        cout << "5. Display All Users\n";
        cout << "6. Display All Groups\n";
        cout << "7. Display Group Chat\n";
        cout << "8. Make Call\n";
        cout << "9. Display Call History\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer

        switch (choice) {
        case 1:
            cout << "Phone: ";
            getline(cin, phone);
            cout << "Name: ";
            getline(cin, name);
            app.registerUser(phone, name);
            break;

        case 2:
            cout << "Group Name: ";
            getline(cin, groupName);
            app.createGroup(groupName);
            break;

        case 3:
            cout << "Group Name: ";
            getline(cin, groupName);
            cout << "Member Name: ";
            getline(cin, member);
            app.addGroupMember(groupName, member);
            break;

        case 4:
            cout << "Group Name: ";
            getline(cin, groupName);
            cout << "Sender: ";
            getline(cin, sender);
            cout << "Message: ";
            getline(cin, content);
            app.sendMessageToGroup(groupName, sender, content);
            break;

        case 5:
            app.displayAllUsers();
            break;

        case 6:
            app.displayAllGroups();
            break;

        case 7:
            cout << "Group Name: ";
            getline(cin, groupName);
            app.displayGroupChat(groupName);
            break;

        case 8:
            cout << "Caller: ";
            getline(cin, sender);
            cout << "Receiver: ";
            getline(cin, member);
            app.makeCall(sender, member);
            break;

        case 9:
            app.displayAllCallHistory();
            break;

        case 10:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice!\n";
        }

        pauseScreen();
        clearScreen();
    }
}
