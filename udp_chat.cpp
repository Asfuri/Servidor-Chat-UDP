#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>


const int INVALID_SOCKET = -1;
const int SOCKET_ERROR = -1;
const int BUFFER_SIZE = 2048;

std::atomic<bool> isRunning(true);


void receiveMessages(int sock) {
    char buffer[BUFFER_SIZE];
    sockaddr_in senderAddr;
    socklen_t senderAddrSize = sizeof(senderAddr);

    while (isRunning) {
        int bytesReceived = recvfrom(sock, buffer, BUFFER_SIZE - 1, 0, (sockaddr*)&senderAddr, &senderAddrSize);

        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0'; 
            std::cout << "\r\033[K" << "Mensagem de " << ntohs(senderAddr.sin_port) << ": " << buffer << std::endl;
            std::cout << "Você: " << std::flush;
        } else if (bytesReceived == SOCKET_ERROR && isRunning) {
        }
    }
}

int main(int argc, char* argv[]) {
    
    if (argc != 5) {
        std::cerr << "Uso: " << argv[0] << " <ip> <sua_porta> <porta_peer1> <porta_peer2>" << std::endl;
        std::cerr << "Exemplo: " << argv[0] << " 127.0.0.1 8000 8001 8002" << std::endl;
        return 1;
    }

    
    const char* ipAddress = argv[1];
    int myPort = std::stoi(argv[2]);
    int peer1Port = std::stoi(argv[3]);
    int peer2Port = std::stoi(argv[4]);

    
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Erro ao criar o socket." << std::endl;
        return 1;
    }

    
    sockaddr_in localAddr;
    memset(&localAddr, 0, sizeof(localAddr));
    localAddr.sin_family = AF_INET;
    localAddr.sin_port = htons(myPort);
    inet_pton(AF_INET, ipAddress, &localAddr.sin_addr);

    if (bind(sock, (sockaddr*)&localAddr, sizeof(localAddr)) == SOCKET_ERROR) {
        std::cerr << "Erro ao fazer o bind na porta " << myPort << "." << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "Chat iniciado. Escutando na porta " << myPort << ". Digite 'sair' para encerrar." << std::endl;

    sockaddr_in peer1Addr, peer2Addr;
    
    memset(&peer1Addr, 0, sizeof(peer1Addr));
    peer1Addr.sin_family = AF_INET;
    peer1Addr.sin_port = htons(peer1Port);
    inet_pton(AF_INET, ipAddress, &peer1Addr.sin_addr);

    memset(&peer2Addr, 0, sizeof(peer2Addr));
    peer2Addr.sin_family = AF_INET;
    peer2Addr.sin_port = htons(peer2Port);
    inet_pton(AF_INET, ipAddress, &peer2Addr.sin_addr);
    
    std::vector<sockaddr_in> peerAddresses = {peer1Addr, peer2Addr};
    
    std::thread receiverThread(receiveMessages, sock);

    std::string message;
    while (isRunning) {
        std::cout << "Você: " << std::flush;
        std::getline(std::cin, message);

        if (message == "sair") {
            isRunning = false;
            shutdown(sock, SHUT_RDWR);
            close(sock);
            break;
        }

        if (message.empty()) {
            continue;
        }

        for (const auto& peerAddr : peerAddresses) {
            sendto(sock, message.c_str(), message.length(), 0, (sockaddr*)&peerAddr, sizeof(peerAddr));
        }
    }

    if (receiverThread.joinable()) {
        receiverThread.join();
    }
    
    std::cout << "Chat encerrado." << std::endl;
}

