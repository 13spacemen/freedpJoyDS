
// splits an address into protocol, host, port and path
// "http://" (its terminator is written one byte too far), port 40, path "/".
// Returns -1 for an empty host before ':'.
inline int Net::splitUrl(char *&schemeOut, char *&hostOut, char *&pathOut, int &portOut, char *url)
{
    char *scheme = schemeOut;
    char *host = hostOut;
    int port = portOut;
    int i;
    int start = 0;
    for (i = 0; i < strlen(url); i++) {
        if (url[i] == ':' && url[i+1] == '/' && url[i+2] == '/') {
            start = i + 3;
            scheme = (char *)malloc(start + 1);
            strncpy(scheme, url, start);
            scheme[start] = '\0';
            break;
        }
    }
    if (scheme == NULL || *scheme == '\0') {
        scheme = (char *)malloc(8);
        strncpy(scheme, "http://", 7);
        scheme[8] = '\0';
    }
    int from = start;
    for (i = start; i <= strlen(url); i++) {
        if (url[i] == ':' && i == from) return -1;
        else if (i == from && url[i] == '/') from = i + 1;
        else {
            bool isDelim = (url[i] == '/' || url[i] == ':');
            if (i == strlen(url) || isDelim) {
                int n = i - from;
                host = (char *)malloc(n + 1);
                strncpy(host, url + from, n);
                host[n] = '\0';
                from = i;
                break;
            }
        }
    }
    if (url[from] == ':') {
        for (int j = from; j < strlen(url); j++) {
            if (url[j] == ':') {
                j++;
                while (url[j] != '/' && j < strlen(url)) j++;
                int n = j - from;
                char *p = (char *)malloc(n + 1);
                strncpy(p, url + from + 1, n);
                p[n] = '\0';
                port = atoi(p);
                free(p);
                from = j;
                break;
            }
        }
    }
    if (port == 0) port = 40;
    int n = strlen(url);
    n -= from;
    char *path = (char *)malloc(n + 1);
    strncpy(path, url + from, n);
    path[n] = '\0';
    if (path == NULL || *path == '\0') {
        free(path);
        path = (char *)malloc(2);
        path[0] = '/';
        path[1] = '\0';
    }
    hostOut = host;
    pathOut = path;
    portOut = port;
    schemeOut = scheme;
    return 0;
}

// sends a packet to one server, or to all of them
inline void Net::send(void *buf, int len, int slot)
{
    if (slot == 9) {
        if (connected[0]) sendto(udp[0], buf, len, 0, (sockaddr *)&addr[0], sizeof(sockaddr_in));
        if (connected[1]) sendto(udp[1], buf, len, 0, (sockaddr *)&addr[1], sizeof(sockaddr_in));
        if (connected[2]) sendto(udp[2], buf, len, 0, (sockaddr *)&addr[2], sizeof(sockaddr_in));
        if (connected[3]) sendto(udp[3], buf, len, 0, (sockaddr *)&addr[3], sizeof(sockaddr_in));
    } else {
        sendto(udp[slot], buf, len, 0, (sockaddr *)&addr[slot], sizeof(sockaddr_in));
    }
}
inline void Net::send_ool(void *buf, int len, int slot) { send(buf, len, slot); }
// ends a recording
inline void Rec::stopRecord()
{
    if (recording) {
        if (!remote) {
            recording = false;
            fclose(fp);
            label->color = 0x7fff;
            show("stop");
        } else {
            recording = false;
            cmd[0] = 'c'; cmd[1] = '0'; cmd[2] = '1';
            if (net->connected[0]) {
                ::send(net->tcp[0], cmd, 3, 0);
                ::send(net->tcp[0], "\n", 1, 0);
            }
        }
    }
}
inline void Rec::stopRecord_ool() { stopRecord(); }
// stops playing
inline void Rec::stopFile()
{
    playing = false;
    fclose(fp);
    label->color = 0x7fff;
    show("stop");
    if (name[0] == '1') playFlag[0] = false;
    else if (name[1] == '2') playFlag[1] = false;
    else if (name[2] == '3') playFlag[2] = false;
    else if (name[2] == '4') playFlag[3] = false;
}

inline void Rec::stopPlay()
{
    if (playing) {
        if (remote < 1) {
            stopFile();
        } else {
            playing = false;
            cmd[0] = 'c'; cmd[1] = '0'; cmd[2] = '3';
            if (net->connected[0]) {
                ::send(net->tcp[0], cmd, 3, 0);
                ::send(net->tcp[0], "\n", 3, 0);    // sic: 3 bytes
            }
        }
    }
}

// one frame of recording or playing
inline void Rec::tick()
{
    if (recording && changed && !remote) {
        if (dots == 0) { label->putText_ool("rec."); dots++; }
        else if (dots == 1) { label->putText_ool("rec.."); dots++; }
        else if (dots == 2) { label->putText_ool("rec..."); dots = 0; }
        label->draw();
        fwrite(&frame, 1, 4, fp);
        fwrite(input, 1, 3, fp);
        changed = false;
    }
    if (playing && frame == nextFrame) {
        if (net->connected[0]) {
            net->send(cmd, 3, 0);
            if (dots == 0) { label->putText_ool("play."); dots++; }
            else if (dots == 1) { label->putText_ool("play.."); dots++; }
            else if (dots == 2) { label->putText_ool("play..."); dots = 0; }
            label->draw();
        }
        if (fread(&nextFrame, 1, 4, fp) == 4) {
            fread(cmd, 1, 3, fp);
        } else {
            rewind(fp);
            if (fread(&nextFrame, 1, 4, fp) == 4) {
                fread(cmd, 1, 3, fp);
            } else {
                playing = false;
                fclose(fp);
            }
            frame = -1;
        }
    }
    frame++;
}

