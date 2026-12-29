// Network connection to the edpJoy server(s): one TCP + one UDP socket per slot.
#pragma once
#include <nds.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <netinet/in.h>
class Label;
class Net {
public:
    int tcp[4];
    int udp[4];
    bool wifiOk;
    bool connected[4];
    char *ipText;
    char *macText;
    Label *status;
    char unusedBytes1[8];
    sockaddr_in addr[4];
    char unusedBytes2[9];
    bool unusedFlag;
    Net()
    {
      wifiOk = false;
      for (int i = 0; i < 4; i++) connected[i] = false;
      status = 0;
      unusedFlag = false;
      ipText = new char[0x1c];
      ipText = new char[0x14];  // as in the original: the first one is lost and macText never set (a slip, most likely)
    }

    // the steps of a connection
    inline void show(const char *s);  // on the status label, if there is one
    inline void connectWifi();
    inline void connectTcp(int slot, char *host, int port);
    inline void openUdp(int slot);
    inline void close(int slot);

    // splits a URL into malloc'd scheme/host/path and a port (defaults http://, 40, /)
    __attribute__((noinline)) int splitUrl(char *&scheme, char *&host, char *&path, int &port, char *url);
    // sends a UDP packet to one slot, or to every connected slot (slot 9)
    inline void send(void *buf, int len, int slot);
    __attribute__((noinline, noclone)) void send_ool(void *buf, int len, int slot);   // the same, called
};
