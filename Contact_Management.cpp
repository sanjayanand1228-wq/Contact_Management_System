
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
using namespace std;

struct Contact
{
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;

// Convert text to lowercase for searching
string toLowerCase(string text)
{
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(tolower(c));
        });

    return text;
}

// Get valid menu input
int getChoice()
{
    string input;
    int choice;

    while (true)
    {
        cout << "\nEnter your choice: ";
        getline(cin, input);

        try
        {
            size_t pos;
            choice = stoi(input, &pos);

            if (pos == input.length())
                return choice;
        }
        catch (...)
        {
            // Invalid input
        }

        cout << "Error: Please enter a valid number!\n";
    }
}

// Get non-empty text
string getInput(string message)
{
    string value;

    while (true)
    {
        cout << message;
        getline(cin, value);

        if (!value.empty())
            return value;

        cout << "Error: Field cannot be empty!\n";
    }
}

// Save contacts permanently
bool saveContacts()
{
    ofstream file("contacts.txt");

    if (!file)
    {
        cout << "Error: Unable to save contacts!\n";
        return false;
    }

    for (const auto &c : contacts)
    {
        file << quoted(c.name) << " "
             << quoted(c.phone) << " "
             << quoted(c.email) << "\n";
    }

    file.close();

    if (!file)
    {
        cout << "Error: Failed to write contact data!\n";
        return false;
    }

    return true;
}

// Load contacts from file
void loadContacts()
{
    ifstream file("contacts.txt");

    if (!file)
        return;

    Contact c;

    while (file >> quoted(c.name)
                >> quoted(c.phone)
                >> quoted(c.email))
    {
        if (c.name.empty() || c.phone.empty())
            continue;

        bool duplicate = false;

        for (const auto &existing : contacts)
        {
            if (existing.phone == c.phone)
            {
                duplicate = true;
                break;
            }
        }

        if (!duplicate)
            contacts.push_back(c);
    }

    file.close();
}

// Add a new contact
void addContact()
{
    Contact c;

    cout << "\n========== ADD CONTACT ==========\n";

    c.name = getInput("Enter name: ");
    c.phone = getInput("Enter phone number: ");

    for (const auto &existing : contacts)
    {
        if (existing.phone == c.phone)
        {
            cout << "Error: Phone number already exists!\n";
            return;
        }
    }

    c.email = getInput("Enter email address: ");

    contacts.push_back(c);

    if (!saveContacts())
    {
        contacts.pop_back();
        return;
    }

    cout << "\nContact added successfully!\n";
}

// View all contacts
void viewContacts()
{
    cout << "\n========== CONTACT LIST ==========\n";

    if (contacts.empty())
    {
        cout << "No contacts available!\n";
        return;
    }

    cout << left
         << setw(20) << "NAME"
         << setw(18) << "PHONE"
         << "EMAIL\n";

    cout << "-------------------------------------------------------\n";

    for (const auto &c : contacts)
    {
        cout << left
             << setw(20) << c.name
             << setw(18) << c.phone
             << c.email << "\n";
    }
}

// Search contacts by name
void searchContact()
{
    string searchName;
    bool found = false;

    cout << "\n========== SEARCH CONTACT ==========\n";

    searchName = getInput("Enter name to search: ");
    searchName = toLowerCase(searchName);

    for (const auto &c : contacts)
    {
        if (toLowerCase(c.name).find(searchName) != string::npos)
        {
            cout << "\nContact Found!\n";
            cout << "Name  : " << c.name << endl;
            cout << "Phone : " << c.phone << endl;
            cout << "Email : " << c.email << endl;

            found = true;
        }
    }

    if (!found)
        cout << "Contact not found!\n";
}

// Delete contact using phone number
void deleteContact()
{
    string phone;

    cout << "\n========== DELETE CONTACT ==========\n";

    phone = getInput("Enter phone number to delete: ");

    for (auto it = contacts.begin(); it != contacts.end(); it++)
    {
        if (it->phone == phone)
        {
            cout << "Contact found: " << it->name << endl;

            Contact deleted = *it;
            int index = it - contacts.begin();

            contacts.erase(it);

            if (!saveContacts())
            {
                contacts.insert(contacts.begin() + index, deleted);
                return;
            }

            cout << "Contact deleted successfully!\n";
            return;
        }
    }

    cout << "Contact not found!\n";
}

// Update contact information
void updateContact()
{
    string phone;

    cout << "\n========== UPDATE CONTACT ==========\n";

    phone = getInput("Enter phone number to update: ");

    for (auto &c : contacts)
    {
        if (c.phone == phone)
        {
            cout << "\nExisting Details:\n";
            cout << "Name  : " << c.name << endl;
            cout << "Phone : " << c.phone << endl;
            cout << "Email : " << c.email << endl;

            Contact old = c;

            cout << "\nEnter new details:\n";

            c.name = getInput("Enter new name: ");

            string newPhone = getInput("Enter new phone number: ");

            for (const auto &other : contacts)
            {
                if (other.phone == newPhone && other.phone != phone)
                {
                    cout << "Error: Phone number already exists!\n";
                    c = old;
                    return;
                }
            }

            c.phone = newPhone;
            c.email = getInput("Enter new email: ");

            if (!saveContacts())
            {
                c = old;
                return;
            }

            cout << "\nContact updated successfully!\n";
            return;
        }
    }

    cout << "Contact not found!\n";
}

// Main function
int main()
{
    loadContacts();

    int choice;

    do
    {
        cout << "\n\n";
        cout << "=====================================\n";
        cout << "       CONTACT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "  1. Add Contact\n";
        cout << "  2. View All Contacts\n";
        cout << "  3. Search Contact\n";
        cout << "  4. Update Contact\n";
        cout << "  5. Delete Contact\n";
        cout << "  6. Exit\n";
        cout << "=====================================\n";

        choice = getChoice();

        switch (choice)
        {
            case 1:
                addContact();
                break;

            case 2:
                viewContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                updateContact();
                break;

            case 5:
                deleteContact();
                break;

            case 6:
                cout << "\nThank you for using Contact Management System!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
