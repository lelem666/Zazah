#include <gtest/gtest.h>
#include "NetworkDevice.h"

class NetworkDeviceTest : public ::testing::Test {
protected:
    void SetUp() override {
        device = std::make_unique<NetworkDevice>("TEST-SW-01", DeviceType::SWITCH, VendorType::CISCO);
    }

    std::unique_ptr<NetworkDevice> device;
};

TEST_F(NetworkDeviceTest, ConstructorSetsBasicProperties) {
    EXPECT_EQ(device->getHostname(), "TEST-SW-01");
    EXPECT_EQ(device->getDeviceType(), DeviceType::SWITCH);
    EXPECT_EQ(device->getVendorType(), VendorType::CISCO);
}

TEST_F(NetworkDeviceTest, SetManagementIP) {
    device->setManagementIP("192.168.1.10");
    EXPECT_EQ(device->getManagementIP(), "192.168.1.10");
}

TEST_F(NetworkDeviceTest, AddInterface) {
    Interface interface;
    interface.name = "GigabitEthernet0/1";
    interface.description = "Test interface";
    interface.ip_address = "192.168.1.1";
    interface.enabled = true;
    
    device->addInterface(interface);
    
    EXPECT_EQ(device->getInterfaces().size(), 1);
    EXPECT_EQ(device->getInterfaces()[0].name, "GigabitEthernet0/1");
    EXPECT_EQ(device->getInterfaces()[0].description, "Test interface");
}

TEST_F(NetworkDeviceTest, AddVLAN) {
    VLAN vlan;
    vlan.id = 10;
    vlan.name = "USERS";
    vlan.description = "User VLAN";
    
    device->addVLAN(vlan);
    
    EXPECT_EQ(device->getVLANs().size(), 1);
    EXPECT_EQ(device->getVLANs()[0].id, 10);
    EXPECT_EQ(device->getVLANs()[0].name, "USERS");
}

TEST_F(NetworkDeviceTest, AddRoute) {
    RoutingEntry route;
    route.network = "192.168.0.0/24";
    route.next_hop = "192.168.1.1";
    route.interface = "GigabitEthernet0/1";
    route.metric = 1;
    
    device->addRoute(route);
    
    EXPECT_EQ(device->getRoutes().size(), 1);
    EXPECT_EQ(device->getRoutes()[0].network, "192.168.0.0/24");
    EXPECT_EQ(device->getRoutes()[0].next_hop, "192.168.1.1");
}

TEST_F(NetworkDeviceTest, DuplicateInterfaceReplacement) {
    Interface interface1;
    interface1.name = "GigabitEthernet0/1";
    interface1.description = "First interface";
    
    Interface interface2;
    interface2.name = "GigabitEthernet0/1";
    interface2.description = "Second interface";
    
    device->addInterface(interface1);
    device->addInterface(interface2);
    
    EXPECT_EQ(device->getInterfaces().size(), 1);
    EXPECT_EQ(device->getInterfaces()[0].description, "Second interface");
}

TEST_F(NetworkDeviceTest, DuplicateVLANReplacement) {
    VLAN vlan1 = {10, "USERS", "User VLAN"};
    VLAN vlan2 = {10, "STAFF", "Staff VLAN"};
    
    device->addVLAN(vlan1);
    device->addVLAN(vlan2);
    
    EXPECT_EQ(device->getVLANs().size(), 1);
    EXPECT_EQ(device->getVLANs()[0].name, "STAFF");
}

TEST_F(NetworkDeviceTest, GetDeviceTypeString) {
    EXPECT_EQ(device->getDeviceTypeString(), "Switch");
    
    NetworkDevice router("TEST-RTR-01", DeviceType::ROUTER, VendorType::JUNIPER);
    EXPECT_EQ(router.getDeviceTypeString(), "Router");
}

TEST_F(NetworkDeviceTest, GetVendorTypeString) {
    EXPECT_EQ(device->getVendorTypeString(), "Cisco");
    
    NetworkDevice juniper_device("TEST-SW-02", DeviceType::SWITCH, VendorType::JUNIPER);
    EXPECT_EQ(juniper_device.getVendorTypeString(), "Juniper");
}

TEST_F(NetworkDeviceTest, EmptyHostnameThrowsException) {
    EXPECT_THROW(NetworkDevice("", DeviceType::SWITCH, VendorType::CISCO), std::invalid_argument);
}