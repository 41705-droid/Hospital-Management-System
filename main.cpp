#include <iostream>
#include <queue>
#include <fstream>
using namespace std;

// ---------------- Patient Structure ----------------
struct Patient {
    int id;
    string name;
    int age;
};

// ---------------- Global Variables ----------------
Patient patients[100];
int patientCount = 0;
queue<int> appointmentQueue;

// ---------------- Function Prototypes ----------------
void loadFromFile();
void saveToFile();

void addPatient();
void deletePatient();
void searchPatient();
void updatePatient();
void displayPatients();

void addAppointment();
void serveAppointment();
void viewNextAppointment();
void displayAppointments();

// ---------------- Main Function ----------------
int main() {
    int choice;
    loadFromFile();   // Load patient data from file

    do {
    cout << "\n========== Hospital Management System ==========\n";
        cout << "1. Add Patient\n";
        cout << "2. Delete Patient\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Display All Patients\n";
        cout << "6. Add Appointment\n";
        cout << "7. Serve Appointment\n";
        cout << "8. View Next Appointment\n";
        cout << "9. Display Appointment Queue\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addPatient(); break;
            case 2: deletePatient(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: displayPatients(); break;
            case 6: addAppointment(); break;
            case 7: serveAppointment(); break;
            case 8: viewNextAppointment(); break;
            case 9: displayAppointments(); break;
case 0: saveToFile(); cout<<"Program exited successfully.\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

// ---------------- File Handling ----------------
void loadFromFile() {
    ifstream file("patients.txt");
    if (!file) return;

    while (file >> patients[patientCount].id
                >> patients[patientCount].name
                >> patients[patientCount].age) {
        patientCount++;
    }
    file.close();
}

void saveToFile() {
    ofstream file("patients.txt");
    for (int i = 0; i < patientCount; i++) {
        file << patients[i].id << " "
             << patients[i].name << " "
             << patients[i].age << endl;
    }
    file.close();
}

// ---------------- Patient Management ----------------
void addPatient() {
    int id, age;
    string name;

    cout << "Enter Patient ID: ";
    cin >> id;

    // Check duplicate ID
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            cout << "Patient ID already exists.\n";
            return;
        }
    }

    cout << "Enter Patient Name: ";
    cin >> name;
    cout << "Enter Patient Age: ";
    cin >> age;

    if (age <= 0) {
        cout << "Invalid age.\n";
        return;
    }

    patients[patientCount] = {id, name, age};
    patientCount++;
    cout << "Patient added successfully.\n";
}

void deletePatient() {
    int id;
    cout << "Enter Patient ID to delete: ";
    cin >> id;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            for (int j = i; j < patientCount - 1; j++)
                patients[j] = patients[j + 1];
            patientCount--;
            cout << "Patient deleted successfully.\n";
            return;
        }
    }
    cout << "Patient not found.\n";
}

void searchPatient() {
    int id;
    cout << "Enter Patient ID to search: ";
    cin >> id;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            cout << "ID: " << patients[i].id
                 << ", Name: " << patients[i].name
                 << ", Age: " << patients[i].age << endl;
            return;
        }
    }
    cout << "Patient not found.\n";
}

void updatePatient() {
    int id;
    cout << "Enter Patient ID to update: ";
    cin >> id;

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            cout << "Enter New Name: ";
            cin >> patients[i].name;
            cout << "Enter New Age: ";
            cin >> patients[i].age;
            cout << "Patient updated successfully.\n";
            return;
        }
    }
    cout << "Patient not found.\n";
}

void displayPatients() {
    if (patientCount == 0) {
        cout << "No patient records available.\n";
        return;
    }

    for (int i = 0; i < patientCount; i++) {
        cout << "ID: " << patients[i].id
             << ", Name: " << patients[i].name
             << ", Age: " << patients[i].age << endl;
    }
}

// ---------------- Appointment Management ----------------
void addAppointment() {
    int id;
    cout << "Enter Patient ID for appointment: ";
    cin >> id;
    appointmentQueue.push(id);
    cout << "Appointment added.\n";
}

void serveAppointment() {
    if (appointmentQueue.empty()) {
        cout << "No appointments available.\n";
        return;
    }
    cout << "Serving Patient ID: " << appointmentQueue.front() << endl;
    appointmentQueue.pop();
}

void viewNextAppointment() {
    if (appointmentQueue.empty()) {
        cout << "No upcoming appointments.\n";
        return;
    }
    cout << "Next Patient ID: " << appointmentQueue.front() << endl;
}

void displayAppointments() {
    if (appointmentQueue.empty()) {
        cout << "Appointment queue is empty.\n";
        return;
    }

    queue<int> temp = appointmentQueue;
    cout << "Appointment Queue: ";
    while (!temp.empty()) {
        cout << temp.front() << " ";
        temp.pop();
    }
    cout << endl;
}
