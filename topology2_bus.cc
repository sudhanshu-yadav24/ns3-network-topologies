/*
Topology Name : Bus Topology
Number of Nodes : 20
*/

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/csma-module.h"
#include "ns3/mobility-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main () {
    NodeContainer nodes;
    nodes.Create (20);

    CsmaHelper csma;
    csma.SetChannelAttribute ("DataRate", StringValue ("100Mbps"));
    csma.SetChannelAttribute ("Delay", TimeValue (NanoSeconds (6560)));

    NetDeviceContainer devices = csma.Install (nodes);

    InternetStackHelper internet;
    internet.Install (nodes);

    Ipv4AddressHelper address;
    address.SetBase ("10.2.0.0", "255.255.255.0");
    address.Assign (devices);

    MobilityHelper mobility;
    mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
    mobility.Install (nodes);

    AnimationInterface anim ("topology2_bus.xml");

    for (uint32_t i = 0; i < 20; i++)
        anim.SetConstantPosition (nodes.Get(i), i*20, 50);

    Simulator::Stop (Seconds (10));
    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}
