#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>

using namespace std;

/**
 * @brief Observer interface.
 */
class Observer
{
public:
    virtual void notify(const string& message) = 0;
    virtual ~Observer() {}
};

/**
 * @brief Email notification observer.
 */
class EmailNotification : public Observer
{
private:
    string email;

public:
    EmailNotification(string e)
    {
        email = e;
    }

    void notify(const string& message) override
    {
        cout << "Email sent to " << email
             << ": " << message << endl;
    }
};

/**
 * @brief SMS notification observer.
 */
class SMSNotification : public Observer
{
private:
    string phoneNumber;

public:
    SMSNotification(string number)
    {
        phoneNumber = number;
    }

    void notify(const string& message) override
    {
        cout << "SMS sent to " << phoneNumber
             << ": " << message << endl;
    }
};

/**
 * @brief Factory class for creating notifications.
 */
class NotificationFactory
{
public:
    static shared_ptr<Observer> createNotification(
        const string& type,
        const string& receiver)
    {
        if (type == "EMAIL")
        {
            return make_shared<EmailNotification>(receiver);
        }
        else if (type == "SMS")
        {
            return make_shared<SMSNotification>(receiver);
        }

        return nullptr;
    }
};

/**
 * @brief Singleton Event Manager.
 */
class EventManager
{
private:
    vector<shared_ptr<Observer>> observers;

    // Private constructor prevents external object creation
    EventManager()
    {
    }

public:
    // Delete copy constructor and assignment operator
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    // Singleton access method
    static EventManager& getInstance()
    {
        static EventManager instance;
        return instance;
    }

    void subscribe(shared_ptr<Observer> observer)
    {
        if (observer != nullptr)
        {
            observers.push_back(observer);
        }
    }

    void triggerEvent(const string& message)
    {
        cout << "\nEvent Triggered: "
             << message << endl;

        cout << "Sending Notifications...\n";

        for (const auto& observer : observers)
        {
            observer->notify(message);
        }
    }
};

int main()
{
    EventManager& manager = EventManager::getInstance();

    int count;
    cout << "Enter number of subscribers: ";
    cin >> count;
    cin.ignore(); // Clear leftover newline from input buffer

    for (int i = 0; i < count; i++)
    {
        string type, receiver;

        cout << "\nSubscriber " << i + 1 << " type (EMAIL / SMS): ";
        getline(cin, type);

        // Convert type to uppercase so lowercase inputs like "email" also work
        transform(type.begin(), type.end(), type.begin(), ::toupper);

        cout << "Enter " << (type == "SMS" ? "phone number" : "email address") << ": ";
        getline(cin, receiver);

        shared_ptr<Observer> observer =
            NotificationFactory::createNotification(type, receiver);

        if (observer != nullptr)
        {
            manager.subscribe(observer);
        }
        else
        {
            cout << "Invalid notification type. Skipping subscriber.\n";
        }
    }

    string eventMessage;
    cout << "\nEnter event message to broadcast: ";
    getline(cin, eventMessage);

    manager.triggerEvent(eventMessage);

    return 0;
}