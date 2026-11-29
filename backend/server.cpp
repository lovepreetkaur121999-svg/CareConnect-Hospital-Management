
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

class Hospital
{
public:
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

