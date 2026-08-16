# MiniNmap - Fast Multithreaded Port Scanner 🚀

MiniNmap is a lightning-fast, custom-built TCP port scanner written in C++11. It utilizes multithreading and non-blocking sockets to scan all 65,535 TCP ports in just a few seconds.

## Features
*   **High Performance**: Scans 65k+ ports in ~6 seconds.
*   **Multithreading**: Uses C++11 threads for concurrent scanning (Batch sizes of 500-1000).
*   **Non-blocking Sockets**: Implements `fcntl` and `select()` for strict timeout control.
*   **Service Resolution**: Automatically detects and displays the service running on open ports (HTTP, SSH, FTP, etc.).

## Installation
Clone the repository and compile the code using `make`:

```bash
git clone [https://github.com/Majd-071/mininmap.git](https://github.com/Majd-071/mininmap.git)
cd mininmap
make
