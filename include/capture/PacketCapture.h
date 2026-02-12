#ifndef PACKET_CAPTURE_H
#define PACKET_CAPTURE_H

#include <pcap.h>

class PacketCapture {
public:
    void startCapture();

private:
    static void packetHandler(u_char* userData,
                              const struct pcap_pkthdr* header,
                              const u_char* packet);
};

#endif
