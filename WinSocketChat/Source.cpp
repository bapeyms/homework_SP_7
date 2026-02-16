#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Socket.h"

using namespace std;

int calculateSumFromFile(string filename) 
{
    ifstream file(filename);
    if (!file.is_open()) 
    {
        cout << "ERROR! File couldn't be opened" << filename << endl;
        return -1;
    }

    string name;
    int value;
    int totalSum = 0;

    while (file >> name >> value) 
    {
        totalSum += value;
    }
    file.close();

    return totalSum;
}

int main() 
{
    int nChoice;
    int port = 24242;
    string ipAddress;
    char receiveMessage[MAXSTRLEN];

	cout << "--- MENU ---" << endl;
    cout << "1) Start server" << endl;
    cout << "2) Connect to server" << endl;
    cin >> nChoice;

    if (nChoice == 1) 
    {
        ServerSocket server;
        cout << "Server is running..." << endl;
        server.StartHosting(port);

        while (true) 
        {
            cout << "\tWaiting for request from client..." << endl;

            server.ReceiveData(receiveMessage, MAXSTRLEN);

            if (strcmp(receiveMessage, "get_sum") == 0) 
            {
                cout << "Request received. Calculating sum..." << endl;

                int sum = calculateSumFromFile("order.txt");
                string response = "Total sum: " + to_string(sum);

                char sendBuffer[MAXSTRLEN];
                strcpy_s(sendBuffer, response.c_str());
                server.SendData(sendBuffer);
            }

            if (strcmp(receiveMessage, "end") == 0) break;
        }
    }
    else if (nChoice == 2) 
    {
        cout << "Enter Server IP: ";
        cin >> ipAddress;

        ClientSocket client;
        client.ConnectToServer(ipAddress.c_str(), port);

        int clientMenu;
        while (true) 
        {
            cout << "\n--- CLIENT MENU ---" << endl;
            cout << "1) Get sum of products from server" << endl;
            cout << "2) Disconnect" << endl;
            cin >> clientMenu;

            if (clientMenu == 1) 
            {
                char cmd[] = "get_sum";
                client.SendData(cmd);

                client.ReceiveData(receiveMessage, MAXSTRLEN);
                cout << "\n[SERVER RESPONSE]: " << receiveMessage << endl;
            }
            else 
            {
                char cmd[] = "end";
                client.SendData(cmd);
                break;
            }
        }
        client.CloseConnection();
    }
    return 0;
}