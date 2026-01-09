/*
Topology Name : Star Topology
Number of Nodes : 16
*/

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {
    NodeContainer hub;
    hub.Create (1);

    NodeContainer spokes;
    spokes.Create (15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    InternetStackHelper internet;
    internet.Install (hub);
    internet.Install (spokes);

    for (uint32_t i = 0; i < 15; i++) {
        NodeContainer pair (hub.Get(0), spokes.Get(i));
        NetDeviceContainer devices = p2p.Install (pair);

        Ipv4AddressHelper address;
        std::ostringstream subnet;
        subnet << "10.3." << i+1 << ".0";
        address.SetBase (subnet.str().c_str(), "255.255.255.0");
        address.Assign (devices);
    }

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (hub);
    mobility.Install (spokes);

    AnimationInterface anim ("topology3_star.xml");

    anim.SetConstantPosition (hub.Get(0), 250, 250);

    for (uint32_t i = 0; i < 15; i++)
        anim.SetConstantPosition (spokes.Get(i),
                                  250 + 180*cos(i),
                                  250 + 180*sin(i));

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
