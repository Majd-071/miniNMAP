#ifndef PORTSCANNER_HPP
#define PORTSCANNER_HPP
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <netdb.h>
// Multithreading headers
#include <thread>
#include <vector>
#include <mutex>

using namespace std;

class PortScanner {
    private:
        string target_ip;  
    public:
        PortScanner(std::string ip);    
        bool Scanport(int port);
        void ScanRange(int start_port, int end_port);
        ~PortScanner() {
            // Destructor implementation (if needed)
        }   
};
#endif