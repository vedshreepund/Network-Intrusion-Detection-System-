#include "../../include/capture/PacketCapture.h"
#include "../../include/parser/Packet.h"

#include <iostream>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <net/ethernet.h>

void PacketCapture::packetHandler(u_char* userData,
                                  const struct pcap_pkthdr* header,
                                  const u_char* packet)
{
    // Parse Ethernet header
    struct ether_header* ethHeader = (struct ether_header*) packet;

    if (ntohs(ethHeader->ether_type) != ETHERTYPE_IP)
        return; // Ignore non-IP packets

    // Parse IP header (after Ethernet header)
    struct ip* ipHeader = (struct ip*)(packet + sizeof(struct ether_header));

    std::string srcIP = inet_ntoa(ipHeader->ip_src);
    std::string dstIP = inet_ntoa(ipHeader->ip_dst);

    Packet pkt(srcIP, dstIP, ntohs(ethHeader->ether_type));

    std::cout << "IP Packet: "
              << pkt.srcIP
              << " -> "
              << pkt.dstIP
              << std::endl;
}

void PacketCapture::startCapture()
{
    char errbuf[PCAP_ERRBUF_SIZE];

    char* dev = pcap_lookupdev(errbuf);
    if (dev == nullptr) {
        std::cerr << "Error finding device: " << errbuf << std::endl;
        return;
    }

    std::cout << "Using device: " << dev << std::endl;

    pcap_t* handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);
    if (handle == nullptr) {
        std::cerr << "Couldn't open device: " << errbuf << std::endl;
        return;
    }

    std::cout << "Starting packet capture...\n";

    pcap_loop(handle, 0, packetHandler, nullptr);

    pcap_close(handle);
}
