// Network connection to the edpJoy server(s): one TCP + one UDP socket per slot.
#pragma once
#include <nds.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <netinet/in.h>
class Label;
class Net {
public:
    int tcp[4] = {};
    int udp[4] = {};
    bool wifiOk = false;
    bool connected[4] = {};
    char *ipText = 0;
    char *macText = 0;
    Label *status = 0;
    char unusedBytes1[8];
    sockaddr_in addr[4] = {};
    char unusedBytes2[9];
    bool unusedFlag;
    Net()
    {
      wifiOk = false;
      for (int i = 0; i < 4; i++) connected[i] = false;
      status = 0;
      unusedFlag = false;
      ipText = newText(0x14);
      macText = newText(0x14);
      *ipText = *macText = 0;
    }

    // is a server connected in this slot, or in any (slot 9)
    bool isConnected(int slot)
    {
      if (slot < 4) return connected[slot];
      return connected[0] || connected[1] || connected[2] || connected[3];
    }
    // the steps of a connection
    inline void show(const char *s);  // on the status label, if there is one
    inline void connectWifi();
    inline void connectTcp(int slot, char *host, int port);
    inline void openUdp(int slot);
    inline void close(int slot);

    // splits a URL into malloc'd scheme/host/path and a port (defaults http://, 40, /)
    int splitUrl(char *&scheme, char *&host, char *&path, int &port, char *url);
    // sends a UDP packet to one slot, or to every connected slot (slot 9)
    inline void send(void *buf, int len, int slot);
};
