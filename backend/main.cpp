
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Base Class
class Person
{
protected:
    string name;

public:
    void setName(string n)
    {
        name = n;
    }

    string getName()
    {
        return name;
    }
};

// Derived Class
class Patient : public Person
{
private:
    string patientID;
    string department;

public:
    void registerPatient()
    {
        cout << "Enter Patient ID: ";
        getline(cin, patientID);

        cout << "Enter Patient Name: ";
        getline(cin, name);

        cout << "Enter Department: ";
        getline(cin, department);
    }

    void savePatient()
    {
        ofstream file("patients.txt", ios::app);

        if (file.is_open())
        {
            file << patientID << " | "
                 << name << " | "
                 << department << endl;

            file.close();

            cout << "\nPatient Registered Successfully!\n";
        }
        else
        {
            cout << "Error saving patient record.\n";
        }
    }

    void displayPatients()
    {
        ifstream file("patients.txt");
        string line;

        if (file.is_open())
        {
            cout << "\n--- Patient Records ---\n";

            while (getline(file, line))
            {
                cout << line << endl;
            }

            file.close();
        }
        else
        {
            cout << "No patient records found.\n";
        }
    }
};

// Hospital Management Class
class Hospital
{
public:
    void menu()
    {
        Patient patient;
        int choice;

        do
        {
            cout << "\n============================\n";
            cout << "       CARECONNECT\n";
            cout << " Hospital Management System\n";
            cout << "============================\n";

            cout << "1. Register Patient\n";
            cout << "2. View Patient Records\n";
            cout << "3. Exit\n";

            cout << "Enter your choice: ";

            if (!(cin >> choice))
            {
                cout << "Invalid input.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            cin.ignore(10000, '\n');

            switch (choice)
            {
                case 1:
                    patient.registerPatient();
                    patient.savePatient();
                    break;

                case 2:
                    patient.displayPatients();
                    break;

                case 3:
                    cout << "Thank you for using CareConnect!\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 3);
    }
};

int main()
{
    Hospital hospital;
    hospital.menu();

    return 0;
}

