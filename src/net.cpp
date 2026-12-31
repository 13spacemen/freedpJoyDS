#include "net.h"
#include <dswifi9.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include "label.h"

void Net::show(const char *s)
{
  status->putText(s);
  status->draw();
}

bool Net::isConnected(int server)
{
  if (server < Servers) return connected[server];
  for (bool c : connected)
    if (c) return true;
  return false;
}

void Net::connectWifi()
{
  show("connecting access point");
  if (wifiOk) {
    show(ipText);
    return;
  }
  if (!Wifi_InitDefault(true)) {
    show("can't connect access point");
    return;
  }
  wifiOk = true;
  show("connect access point");
  uint ip = Wifi_GetIP();
  sprintf(ipText, "%d.%d.%d.%d", ip & 0xff, ip >> 8 & 0xff, ip >> 16 & 0xff, ip >> 24 & 0xff);
  const u8 *mac = g_envExtraInfo->wlmgr_macaddr;
  sprintf(macText, "%x:%x:%x:%x:%x:%x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

// Takes the host and the port out of "http://host:port/path"; everything but the host can be missing.
static bool splitUrl(const char *url, char *host, uint size, int *port)
{
  const char *start = strstr(url, "://");
  start = start ? start + 3 : url;
  while (*start == '/') start++;
  uint length = strcspn(start, ":/");
  if (length == 0 || length >= size) return false;
  memcpy(host, start, length);
  host[length] = 0;
  *port = start[length] == ':' ? atoi(start + length + 1) : 0;
  if (*port == 0) *port = 40;
  return true;
}

void Net::connectServer(int server, const char *url)
{
  char host[0x100];
  int port;
  hostent *h = splitUrl(url, host, sizeof host, &port) ? gethostbyname(host) : 0;
  if (!h) {
    show("can't connect server");
    return;
  }
  show("creating socket");
  tcp[server] = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in &a = address[server];
  a.sin_family = AF_INET;
  a.sin_port = htons(port);
  a.sin_addr.s_addr = *(u32 *)h->h_addr_list[0];
  show("connecting ...");
  if (connect(tcp[server], (sockaddr *)&a, sizeof a) == -1) {
    closesocket(tcp[server]);
    show("can't connect server");
    return;
  }
  connected[server] = true;
  show("connected");
  udp[server] = socket(AF_INET, SOCK_DGRAM, 0);
}

void Net::close(int server)
{
  for (int i = 0; i < Servers; i++)
    if ((server == i || server == AllServers) && connected[i]) {
      shutdown(tcp[i], 0);
      closesocket(tcp[i]);
      closesocket(udp[i]);
      connected[i] = false;
    }
}

void Net::send(const void *packet, int length, int server)
{
  for (int i = 0; i < Servers; i++)
    if ((server == i || server == AllServers) && connected[i])
      sendto(udp[i], packet, length, 0, (sockaddr *)&address[i], sizeof address[i]);
}
