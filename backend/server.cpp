
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

class Person
{
protected:
    string name;
};

class Patient : public Person
{
private:
    string id;
    string department;

public:
    Patient(string i, string n, string d)
    {
        id = i;
        name = n;
        department = d;
    }

    string record()
    {
        return id + "|" + name + "|" + department;
    }
};

class Doctor : public Person
{
private:
    string id;
    string specialization;

public:
    Doctor(string i, string n, string s)
    {
        id = i;
        name = n;
        specialization = s;
    }

    string record()
    {
        return id + "|" + name + "|" + specialization;
    }
};
    
class Appointment
{
private:
    string id;
    string patientName;
    string doctorName;
    string date;
    string time;

public:
    Appointment(string i, string p, string d,
                string dt, string t)
    {
        id = i;
        patientName = p;
        doctorName = d;
        date = dt;
        time = t;
    }

    string record()
    {
        return id + "|" + patientName + "|" +
               doctorName + "|" + date + "|" + time;
    }
};

class Bill
{
private:
    string id;
    string patientName;

    double consultationFee;
    double testCharges;
    double medicineCharges;

public:
    Bill(string i, string p, double c,
         double t, double m)
    {
        id = i;
        patientName = p;
        consultationFee = c;
        testCharges = t;
        medicineCharges = m;
    }

    double calculateTotal()
    {
        return consultationFee +
               testCharges +
               medicineCharges;
    }

    string record()
    {
        stringstream ss;

        ss << id << "|"
           << patientName << "|"
           << consultationFee << "|"
           << testCharges << "|"
           << medicineCharges << "|"
           << calculateTotal();

        return ss.str();
    }
};

class MedicalRecord
{
private:
    string id;
    string patientName;
    string diagnosis;
    string treatment;
    string medicines;

public:
    MedicalRecord(string i, string p,
                  string d, string t, string m)
    {
        id = i;
        patientName = p;
        diagnosis = d;
        treatment = t;
        medicines = m;
    }

    string record()
    {
        return id + "|" +
               patientName + "|" +
               diagnosis + "|" +
               treatment + "|" +
               medicines;
    }
};


class Hospital
{
public:
	
string getDoctors()
{
    ifstream file("web_doctors.txt");
    string line, result;

    while (getline(file, line))
    {
        result += line + "\n";
    }

    return result;
}

bool addDoctor(string name, string specialization)
{
    if (name.empty() || specialization.empty())
        return false;

    if (name.find_first_of("|\r\n") != string::npos ||
        specialization.find_first_of("|\r\n") != string::npos)
        return false;

    ifstream input("web_doctors.txt");
    string line;
    int count = 0;

    while (getline(input, line))
        count++;

    input.close();

    stringstream id;
    id << "D" << count + 1;

    Doctor doctor(id.str(), name, specialization);

    ofstream file("web_doctors.txt", ios::app);

    if (!file)
        return false;

    file << doctor.record() << endl;
    file.close();

    return !file.fail();
}

string getAppointments()
{
    ifstream file("web_appointments.txt");
    string line, result;

    while (getline(file, line))
    {
        result += line + "\n";
    }

    return result;
}

bool addAppointment(string patientName,
                    string doctorName,
                    string date,
                    string time)
{
    if (patientName.empty() || doctorName.empty() ||
        date.empty() || time.empty())
        return false;

    string fields = patientName + doctorName + date + time;

    if (fields.find_first_of("|\r\n") != string::npos)
        return false;

    ifstream input("web_appointments.txt");

    string line;
    int count = 0;

    while (getline(input, line))
        count++;

    input.close();

    stringstream id;
    id << "A" << count + 1;

    Appointment appointment(id.str(),
                            patientName,
                            doctorName,
                            date,
                            time);

    ofstream file("web_appointments.txt", ios::app);

    if (!file)
        return false;

    file << appointment.record() << endl;

    file.close();

    return !file.fail();
}
    
string getBills()
{
    ifstream file("web_bills.txt");
    string line, result;

    while (getline(file, line))
    {
        result += line + "\n";
    }

    return result;
}

bool addBill(string patientName,
             double consultationFee,
             double testCharges,
             double medicineCharges)
{
    if (patientName.empty())
        return false;

    if (patientName.find_first_of("|\r\n") != string::npos)
        return false;

    if (consultationFee < 0 ||
        testCharges < 0 ||
        medicineCharges < 0)
        return false;

    ifstream input("web_bills.txt");

    string line;
    int count = 0;

    while (getline(input, line))
        count++;

    input.close();

    stringstream id;
    id << "B" << count + 1;

    Bill bill(id.str(),
              patientName,
              consultationFee,
              testCharges,
              medicineCharges);

    ofstream file("web_bills.txt", ios::app);

    if (!file)
        return false;

    file << bill.record() << endl;

    file.close();

    return !file.fail();
}

string getMedicalRecords()
{
    ifstream file("web_medical_records.txt");
    string line, result;

    while (getline(file, line))
    {
        result += line + "\n";
    }

    return result;
}

bool addMedicalRecord(string patientName,
                      string diagnosis,
                      string treatment,
                      string medicines)
{
    if (patientName.empty() || diagnosis.empty() ||
        treatment.empty() || medicines.empty())
        return false;

    string fields = patientName + diagnosis +
                    treatment + medicines;

    if (fields.find_first_of("|\r\n") != string::npos)
        return false;

    ifstream input("web_medical_records.txt");

    string line;
    int count = 0;

    while (getline(input, line))
        count++;

    input.close();

    stringstream id;
    id << "MR" << count + 1;

    MedicalRecord record(id.str(),
                         patientName,
                         diagnosis,
                         treatment,
                         medicines);

    ofstream file("web_medical_records.txt", ios::app);

    if (!file)
        return false;

    file << record.record() << endl;

    file.close();

    return !file.fail();
}

    string getPatients()
    {
        ifstream file("web_patients.txt");
        string line, result;

        while (getline(file, line))
        {
            result += line + "\n";
        }

        return result;
    }

    bool addPatient(string name, string department)
    {
        if (name.empty() || department.empty())
            return false;

        if (name.find_first_of("|\r\n") != string::npos ||
            department.find_first_of("|\r\n") != string::npos)
            return false;

        ifstream input("web_patients.txt");
        string line;
        int count = 0;

        while (getline(input, line))
            count++;

        input.close();

        stringstream id;
        id << "P" << count + 1;

        Patient patient(id.str(), name, department);

        ofstream file("web_patients.txt", ios::app);

        if (!file)
            return false;

        file << patient.record() << endl;
        file.close();

        return !file.fail();
    }
};

string readFile(string path)
{
    ifstream file(path.c_str(), ios::binary);
    stringstream content;
    content << file.rdbuf();
    return content.str();
}

void respond(SOCKET client, string status,
             string type, string body)
{
    stringstream response;

    response << "HTTP/1.1 " << status << "\r\n"
             << "Content-Type: " << type << "\r\n"
             << "Content-Length: " << body.size() << "\r\n"
             << "Cache-Control: no-store\r\n"
             << "Connection: close\r\n\r\n"
             << body;

    string message = response.str();
    int sent = 0;

    while (sent < (int)message.size())
    {
        int n = send(client, message.c_str() + sent,
                     message.size() - sent, 0);

        if (n <= 0)
            break;

        sent += n;
    }
}

int main()
{
    char path[MAX_PATH];

    GetModuleFileNameA(NULL, path, MAX_PATH);

    string folder(path);

    folder = folder.substr(0,
             folder.find_last_of("\\/"));

    SetCurrentDirectoryA(folder.c_str());

    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0)
        return 1;

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    if (server == INVALID_SOCKET)
    {
        WSACleanup();
        return 1;
    }

    sockaddr_in address;

    ZeroMemory(&address, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(server, (sockaddr*)&address,
             sizeof(address)) == SOCKET_ERROR ||
        listen(server, 5) == SOCKET_ERROR)
    {
        cout << "Server startup failed." << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    Hospital hospital;

    cout << "CareConnect Server Running!" << endl;
    cout << "Open http://localhost:8080" << endl;

    while (true)
    {
        SOCKET client = accept(server, NULL, NULL);

        if (client == INVALID_SOCKET)
            continue;

        DWORD timeout = 3000;

        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
                   (char*)&timeout, sizeof(timeout));

        char buffer[4096];
        string request;

        size_t headerEnd = string::npos;

        while (request.size() < 16384)
        {
            int n = recv(client, buffer,
                         sizeof(buffer), 0);

            if (n <= 0)
                break;

            request.append(buffer, n);

            headerEnd = request.find("\r\n\r\n");

            if (headerEnd != string::npos)
                break;
        }

        if (headerEnd == string::npos)
        {
            closesocket(client);
            continue;
        }

        string method, route;

        stringstream firstLine(request);

        firstLine >> method >> route;

        if (method == "GET" &&
            (route == "/" || route == "/index.html"))
        {
            string page = readFile("../frontend/index.html");

            if (page.empty())
                respond(client, "404 Not Found",
                        "text/plain", "index.html not found");
            else
                respond(client, "200 OK",
                        "text/html; charset=utf-8", page);
        }

        else if (method == "GET" && route == "/style.css")
        {
            respond(client, "200 OK", "text/css",
                    readFile("../frontend/style.css"));
        }

        else if (method == "GET" && route == "/script.js")
        {
            respond(client, "200 OK",
                    "application/javascript",
                    readFile("../frontend/script.js"));
        }
        
else if (method == "GET" && route == "/doctors")
{
    respond(client, "200 OK",
            "text/plain; charset=utf-8",
            hospital.getDoctors());
}

else if (method == "POST" && route == "/addDoctor")
{
    size_t pos = request.find("Content-Length:");
    int length = 0;

    if (pos != string::npos && pos < headerEnd)
        length = atoi(request.c_str() + pos + 15);

    if (length <= 0 || length > 4096)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Invalid request");

        closesocket(client);
        continue;
    }

    string body = request.substr(headerEnd + 4);

    while (body.size() < (size_t)length)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        body.append(buffer, n);
    }

    if (body.size() < (size_t)length)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Incomplete request");

        closesocket(client);
        continue;
    }

    body.resize(length);

    size_t split = body.find('|');

    if (split != string::npos &&
        hospital.addDoctor(
            body.substr(0, split),
            body.substr(split + 1)))
    {
        respond(client, "200 OK",
                "text/plain", "Doctor Saved");
    }
    else
    {
        respond(client, "400 Bad Request",
                "text/plain", "Unable to save doctor");
    }
}       
else if (method == "GET" && route == "/appointments")
{
    respond(client, "200 OK",
            "text/plain; charset=utf-8",
            hospital.getAppointments());
}

else if (method == "POST" && route == "/addAppointment")
{
    size_t pos = request.find("Content-Length:");
    int length = 0;

    if (pos != string::npos && pos < headerEnd)
        length = atoi(request.c_str() + pos + 15);

    if (length <= 0 || length > 4096)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Invalid request");

        closesocket(client);
        continue;
    }

    string body = request.substr(headerEnd + 4);

    while (body.size() < (size_t)length)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        body.append(buffer, n);
    }

    if (body.size() < (size_t)length)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Incomplete request");

        closesocket(client);
        continue;
    }

    body.resize(length);

    stringstream ss(body);

    string patient, doctor, date, time;

    getline(ss, patient, '|');
    getline(ss, doctor, '|');
    getline(ss, date, '|');
    getline(ss, time);

    if (hospital.addAppointment(patient, doctor, date, time))
    {
        respond(client, "200 OK",
                "text/plain", "Appointment Booked");
    }
    else
    {
        respond(client, "400 Bad Request",
                "text/plain", "Booking Failed");
    }
}
    
else if (method == "GET" && route == "/bills")
{
    respond(client, "200 OK",
            "text/plain; charset=utf-8",
            hospital.getBills());
}

else if (method == "POST" && route == "/addBill")
{
    size_t pos = request.find("Content-Length:");
    int length = 0;

    if (pos != string::npos && pos < headerEnd)
        length = atoi(request.c_str() + pos + 15);

    if (length <= 0 || length > 4096)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Invalid request");

        closesocket(client);
        continue;
    }

    string body = request.substr(headerEnd + 4);

    while (body.size() < (size_t)length)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        body.append(buffer, n);
    }

    if (body.size() < (size_t)length)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Incomplete request");

        closesocket(client);
        continue;
    }

    body.resize(length);

    stringstream ss(body);

    string patient, consultation, tests, medicines;

    getline(ss, patient, '|');
    getline(ss, consultation, '|');
    getline(ss, tests, '|');
    getline(ss, medicines);

    stringstream c(consultation);
    stringstream t(tests);
    stringstream m(medicines);

    double consultationFee, testCharges, medicineCharges;
    char extra;

    if ((c >> consultationFee) && !(c >> extra) &&
        (t >> testCharges) && !(t >> extra) &&
        (m >> medicineCharges) && !(m >> extra) &&
        hospital.addBill(patient, consultationFee,
                         testCharges, medicineCharges))
    {
        respond(client, "200 OK",
                "text/plain", "Bill Generated");
    }
    else
    {
        respond(client, "400 Bad Request",
                "text/plain", "Billing Failed");
    }
}

else if (method == "GET" && route == "/medicalRecords")
{
    respond(client, "200 OK",
            "text/plain; charset=utf-8",
            hospital.getMedicalRecords());
}

else if (method == "POST" && route == "/addMedicalRecord")
{
    size_t pos = request.find("Content-Length:");
    int length = 0;

    if (pos != string::npos && pos < headerEnd)
        length = atoi(request.c_str() + pos + 15);

    if (length <= 0 || length > 4096)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Invalid request");

        closesocket(client);
        continue;
    }

    string body = request.substr(headerEnd + 4);

    while (body.size() < (size_t)length)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        body.append(buffer, n);
    }

    if (body.size() < (size_t)length)
    {
        respond(client, "400 Bad Request",
                "text/plain", "Incomplete request");

        closesocket(client);
        continue;
    }

    body.resize(length);

    stringstream ss(body);

    string patient, diagnosis, treatment, medicines;

    getline(ss, patient, '|');
    getline(ss, diagnosis, '|');
    getline(ss, treatment, '|');
    getline(ss, medicines);

    if (hospital.addMedicalRecord(patient, diagnosis,
                                  treatment, medicines))
    {
        respond(client, "200 OK",
                "text/plain", "Medical Record Saved");
    }
    else
    {
        respond(client, "400 Bad Request",
                "text/plain", "Unable to save record");
    }
}

        else if (method == "GET" && route == "/patients")
        {
            respond(client, "200 OK",
                    "text/plain; charset=utf-8",
                    hospital.getPatients());
        }

        else if (method == "POST" && route == "/addPatient")
        {
            size_t pos = request.find("Content-Length:");

            int length = 0;

            if (pos != string::npos && pos < headerEnd)
                length = atoi(request.c_str() + pos + 15);

            if (length <= 0 || length > 4096)
            {
                respond(client, "400 Bad Request",
                        "text/plain", "Invalid request");

                closesocket(client);
                continue;
            }

            string body = request.substr(headerEnd + 4);

            while (body.size() < (size_t)length)
            {
                int n = recv(client, buffer,
                             sizeof(buffer), 0);

                if (n <= 0)
                    break;

                body.append(buffer, n);
            }

            if (body.size() < (size_t)length)
            {
                respond(client, "400 Bad Request",
                        "text/plain", "Incomplete request");

                closesocket(client);
                continue;
            }

            body.resize(length);

            size_t split = body.find('|');

            if (split != string::npos &&
                hospital.addPatient(
                    body.substr(0, split),
                    body.substr(split + 1)))
            {
                respond(client, "200 OK",
                        "text/plain", "Patient Saved");
            }
            else
            {
                respond(client, "400 Bad Request",
                        "text/plain", "Unable to save patient");
            }
        }

        else
        {
            respond(client, "404 Not Found",
                    "text/plain", "Not Found");
        }

        closesocket(client);
    }

    return 0;
}

