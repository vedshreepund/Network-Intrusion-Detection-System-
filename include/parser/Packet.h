#ifndef PACKET_H
#define PACKET_H

#include <string>

class Packet {
public:
    std::string srcIP;
    std::string dstIP;
    uint16_t etherType;

    Packet(const std::string& src,
           const std::string& dst,
           uint16_t type)
        : srcIP(src), dstIP(dst), etherType(type) {}
};

#endif
