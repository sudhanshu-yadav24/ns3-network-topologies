/*
Topology Name : Ring Topology
Number of Nodes : 15
*/

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"
#include <cmath>

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    InternetStackHelper internet;
    internet.Install (nodes);

    for (uint32_t i = 0; i < 15; i++) {
        NodeContainer pair (nodes.Get(i), nodes.Get((i + 1) % 15));
        NetDeviceContainer devices = p2p.Install (pair);

        Ipv4AddressHelper address;
        std::ostringstream subnet;
        subnet << "10.4." << i+1 << ".0";
        address.SetBase (subnet.str().c_str(), "255.255.255.0");
        address.Assign (devices);
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (nodes);

    AnimationInterface anim ("topology4_ring.xml");

    double radius = 200.0;
    double centerX = 250.0;
    double centerY = 250.0;

    for (uint32_t i = 0; i < 15; i++) {
        double angle = 2 * M_PI * i / 15;
        anim.SetConstantPosition (
            nodes.Get(i),
            centerX + radius * cos(angle),
            centerY + radius * sin(angle)
        );
    }

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
