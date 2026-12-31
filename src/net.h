// The connections to the edpJoy servers: for each of the four a TCP and a UDP socket.
// What is sent is described in docs/protocol.md.
#pragma once
#include <nds.h>
#include <sys/types.h>
#include <netinet/in.h>

class Label;

class Net {
public:
  static const int Servers = 4;
  static const int AllServers = 9;     // can be given for a server's number

  bool connected[Servers] = {};
  bool wifiOk = false;
  char ipText[20] = {}, macText[20] = {};

  Net(Label *status) : status(status) {}

  bool isConnected(int server);
  void connectWifi();
  void connectServer(int server, const char *url);
  void close(int server);
  void send(const void *packet, int length, int server);

private:
  Label *status;             // shows what happens
  int tcp[Servers], udp[Servers];
  sockaddr_in address[Servers] = {};

  void show(const char *s);
};
