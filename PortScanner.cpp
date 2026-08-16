#include "PortScanner.hpp"
#include <netdb.h>
#include <iomanip>
#include <sys/time.h>
#include <chrono>
#include <fcntl.h>
#include <sys/select.h>

using namespace std;

PortScanner::PortScanner(string ip){
    target_ip = ip;
}
bool PortScanner::Scanport(int port) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return false;
    }
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    // Set up the server address structure
    struct sockaddr_in target;
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = inet_addr(target_ip.c_str());
    
    connect(sock, (struct sockaddr*)&target, sizeof(target));

    fd_set fdset;
    FD_ZERO(&fdset);
    FD_SET(sock, &fdset);

    struct timeval timeout;
    timeout.tv_sec = 1;  // 1 second timeout
    timeout.tv_usec = 0;
    
    bool is_open = false;
    if (select(sock + 1, NULL, &fdset, NULL, &timeout)==1) {
        int so_error;
        socklen_t len = sizeof(so_error);
        getsockopt(sock, SOL_SOCKET, SO_ERROR, &so_error, &len);
        if (so_error == 0) {
            is_open = true; // Port is open
        }
    }
    // Close the socket
    close(sock);

    // Return true if the connection was successful (port is open), false otherwise
    return is_open;
}
    void PortScanner::ScanRange(int start_port, int end_port) {
    auto start_time = chrono::high_resolution_clock::now();// Start measuring time
    cout << "\nStarting MiniNmap on target IP: " << target_ip << "\n" << endl;
    cout << left << setw(15) << "Port" << setw(10) << "State" << "Service" << endl;

    vector<thread> threads;
    mutex mtx;
    size_t batch_size = 500;

    for (int port = start_port; port <= end_port; port++) {
        
        // 1. Create a thread for each port scan
        threads.push_back(thread([this, port, &mtx]() {
            if (this->Scanport(port)) {
                
                mtx.lock(); // Lock the mutex to ensure thread-safe output
                
                struct servent *service = getservbyport(htons(port), "tcp");
                string service_name;
                
                if (service != NULL) {
                    service_name = service->s_name;
                } else {
                    service_name = "unknown";
                }

                string port_str = to_string(port) + "/tcp";
                cout << left << setw(15) << port_str << setw(10) << "Open" << service_name << endl;
                
                mtx.unlock(); // Unlock the mutex after printing
            }
        }));

        // 2. If we have reached the batch size, wait for all threads to finish before starting new ones
        if (threads.size() >= batch_size) {
            for (auto& t : threads) {
                if (t.joinable()) {
                    t.join();
                }
            }
            threads.clear(); // Clear the vector to start a new batch of threads
        }
    }

    // 3. Wait for any remaining threads to finish
    for (auto& t : threads) {
        if (t.joinable()) {
            t.join();
        }
    }
    threads.clear();
    auto end_time = chrono::high_resolution_clock::now(); // End measuring time
    chrono::duration<double> elapsed_seconds = end_time - start_time ;

    cout << "==== Scan completed. ====" << endl;
    cout << "1 Ip address scanned in: " << elapsed_seconds.count() << "s" << endl; 
}