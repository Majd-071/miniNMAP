#include "PortScanner.hpp"
#include <iostream>
#include <string>

using namespace std;

int main(int argc,char* argv[]) {
    // Check if the correct number of arguments is provided
    if (argc < 2) {
        cout <<"[-] Error: IP is missing!" << endl;
        cout <<"[i] usage: ./mininmap <IP>" << endl;
        return 1;
    }
    // Get the target IP from command line arguments
    string target_ip = argv[1];
    // Initialize the PortScanner with the target IP
    PortScanner scanner(target_ip);
    // Start the scan 
    scanner.ScanRange(1, 65535);
    return 0;
}
