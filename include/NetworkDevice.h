#pragma once
#include <string>
#include <map>
#include <vector>

enum class DeviceType {
    SWITCH,
    ROUTER,
    FIREWALL,
    ACCESS_POINT
};

enum class VendorType {
    CISCO,
    JUNIPER,
    HUAWEI,
    ARISTA,
    GENERIC
};

struct Interface {
    std::string name;
    std::string ip_address;
    std::string subnet_mask;
    std::string description;
    bool enabled = true;
    int vlan_id = 0;
    std::string access_mode = "access"; // access, trunk
    std::vector<int> allowed_vlans;
};

struct VLAN {
    int id;
    std::string name;
    std::string description;
};

struct RoutingEntry {
    std::string network;
    std::string next_hop;
    std::string interface;
    int metric = 1;
};

class NetworkDevice {
public:
    NetworkDevice(const std::string& hostname, DeviceType type, VendorType vendor);
    virtual ~NetworkDevice() = default;

    // Getters
    const std::string& getHostname() const { return hostname_; }
    DeviceType getDeviceType() const { return device_type_; }
    VendorType getVendorType() const { return vendor_type_; }
    const std::string& getManagementIP() const { return management_ip_; }
    const std::vector<Interface>& getInterfaces() const { return interfaces_; }
    const std::vector<VLAN>& getVLANs() const { return vlans_; }
    const std::vector<RoutingEntry>& getRoutes() const { return routes_; }

    // Setters
    void setHostname(const std::string& hostname) { hostname_ = hostname; }
    void setManagementIP(const std::string& ip) { management_ip_ = ip; }
    void setDomainName(const std::string& domain) { domain_name_ = domain; }
    void setEnablePassword(const std::string& password) { enable_password_ = password; }

    // Configuration methods
    void addInterface(const Interface& interface);
    void addVLAN(const VLAN& vlan);
    void addRoute(const RoutingEntry& route);
    void setGlobalConfig(const std::string& key, const std::string& value);

    // Utility methods
    std::string getDeviceTypeString() const;
    std::string getVendorTypeString() const;

protected:
    std::string hostname_;
    DeviceType device_type_;
    VendorType vendor_type_;
    std::string management_ip_;
    std::string domain_name_;
    std::string enable_password_;
    
    std::vector<Interface> interfaces_;
    std::vector<VLAN> vlans_;
    std::vector<RoutingEntry> routes_;
    std::map<std::string, std::string> global_config_;
};