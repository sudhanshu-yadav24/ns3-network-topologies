/*
Topology Name : Tree Topology
Number of Nodes : 20
*/

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (20);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    InternetStackHelper internet;
    internet.Install (nodes);

    // Tree connections: parent = (i-1)/2
    for (uint32_t i = 1; i < 20; i++) {
        NodeContainer pair (nodes.Get((i - 1) / 2), nodes.Get(i));
        NetDeviceContainer devices = p2p.Install (pair);

        Ipv4AddressHelper address;
        std::ostringstream subnet;
        subnet << "10.5." << i << ".0";
        address.SetBase (subnet.str().c_str(), "255.255.255.0");
        address.Assign (devices);
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (nodes);

    AnimationInterface anim ("topology5_tree.xml");

    // Position nodes in tree form
    for (uint32_t i = 0; i < 20; i++) {
        anim.SetConstantPosition (
            nodes.Get(i),
            (i % 5) * 120 + 100,
            (i / 5) * 120 + 50
        );
    }

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
