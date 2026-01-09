#include "ns3/core-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

    InternetStackHelper internet;
    internet.Install (nodes);

    for (uint32_t i = 0; i < 14; i++) {
        NodeContainer pair (nodes.Get(i), nodes.Get(i+1));
        NetDeviceContainer devices = p2p.Install (pair);

        Ipv4AddressHelper address;
        std::ostringstream subnet;
        subnet << "10.1." << i+1 << ".0";
        address.SetBase (subnet.str().c_str(), "255.255.255.0");
        address.Assign (devices);
    }
   MobilityHelper mobility;
mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
mobility.Install (nodes);


    AnimationInterface anim ("topology1_p2p.xml");
    anim.SetConstantPosition (nodes.Get(0), 0, 0);

    for (uint32_t i = 1; i < 15; i++)
        anim.SetConstantPosition (nodes.Get(i), i*10, 0);

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
