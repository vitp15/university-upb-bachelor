#!/usr/bin/python3
import sys
import struct
import wrapper
import threading
import time
from wrapper import recv_from_any_link, send_to_link, get_switch_mac, get_interface_name

class BpduDetails:
    def __init__(self, own_bridge_id: int, root_bridge_id: int, root_path_cost: int, root_port: int):
        self.own_bridge_id = own_bridge_id
        self.root_bridge_id = root_bridge_id
        self.root_path_cost = root_path_cost
        self.root_port = root_port

def parse_ethernet_header(data):
    # Unpack the header fields from the byte array
    #dest_mac, src_mac, ethertype = struct.unpack('!6s6sH', data[:14])
    dest_mac = data[0:6]
    src_mac = data[6:12]
    
    # Extract ethertype. Under 802.1Q, this may be the bytes from the VLAN TAG
    ether_type = (data[12] << 8) + data[13]

    vlan_id = -1
    # Check for VLAN tag (0x8100 in network byte order is b'\x81\x00')
    if ether_type == 0x8200:
        vlan_tci = int.from_bytes(data[14:16], byteorder='big')
        vlan_id = vlan_tci & 0x0FFF  # extract the 12-bit VLAN ID
        ether_type = (data[16] << 8) + data[17]

    return dest_mac, src_mac, ether_type, vlan_id

def create_vlan_tag(vlan_id):
    # 0x8100 for the Ethertype for 802.1Q
    # vlan_id & 0x0FFF ensures that only the last 12 bits are used
    return struct.pack('!H', 0x8200) + struct.pack('!H', vlan_id & 0x0FFF)

def send_bpdu_every_sec(bpdu_details: BpduDetails, interfaces, interface_types, blocked_interfaces):
    while True:
        if bpdu_details.own_bridge_id == bpdu_details.root_bridge_id:
            for i in interfaces:
                if interface_types[get_interface_name(i)] == "T" and not i in blocked_interfaces:
                    # i know that length was 52
                    send_to_link(i, 52, initial_bpdu_packet(bpdu_details.root_bridge_id, i))
        time.sleep(1)

def initial_bpdu_packet(root_id, interface):
    # dest|src|length (=38 in hex \00 \26)
    ethernet_802_3 = bytes.fromhex("0180C2000000") + get_switch_mac() + bytes.fromhex("0026")
    # dsap|ssap|control
    logical_link_control = bytes.fromhex("424203")
    bpdu_header = bytes.fromhex("00000000")
    # flags|root_bridge_id (priority \00 mac)
    bpdu_config1 = bytes.fromhex("00" + format(int(root_id), "#04x")[2:] + "00") + get_switch_mac()
    # cost|bridge_id (priority \00 mac)
    bpdu_config2 = bytes.fromhex("00000000" + format(int(root_id), "#04x")[2:] + "00") + get_switch_mac()
    # port_id(priorty interace)
    bpdu_config3 = bytes.fromhex(format(int(root_id), "#04x")[2:] + format(int(interface), "#04x")[2:])
    # message_age=1|max_age=20|hello_time=2|forward_delay=15
    # \01 \00 \14 \00 \02 \00 \0f \00
    bpdu_config4 = bytes.fromhex("0100140002000f00")
    return ethernet_802_3 + logical_link_control + bpdu_header + bpdu_config1 + bpdu_config2 + bpdu_config3 + bpdu_config4

def process_bpdu(interface, bpdu_details: BpduDetails, data, length, interfaces, interface_types, bloked_interfaces: set):
    root_bridge_id = int.from_bytes(data[22:23], byteorder="big")
    sender_bridge_id = int.from_bytes(data[34:35], byteorder="big")
    cost = int.from_bytes(data[30:34], byteorder="big")
    if root_bridge_id < bpdu_details.root_bridge_id:
        if bpdu_details.root_bridge_id == bpdu_details.own_bridge_id:
            for i in interfaces:
                if interface_types[get_interface_name(i)] == "T":
                    bloked_interfaces.add(i)

        bpdu_details.root_bridge_id = root_bridge_id
        bpdu_details.root_path_cost = cost + 10
        bpdu_details.root_port = interface

        if bpdu_details.root_port in bloked_interfaces:
            bloked_interfaces.remove(bpdu_details.root_port)

        for i in interfaces:
            updated_data = update_bpdu_data(data, bpdu_details.own_bridge_id, bpdu_details.root_path_cost)
            if interface_types[get_interface_name(i)] == "T":
                send_to_link(i, 52, updated_data)
    elif root_bridge_id == bpdu_details.root_bridge_id:
        if interface == bpdu_details.root_port and cost + 10 < bpdu_details.root_path_cost:
            bpdu_details.root_path_cost = cost + 10
        elif interface != bpdu_details.root_port:
            if cost > bpdu_details.root_path_cost:
                if interface in bloked_interfaces:
                    bloked_interfaces.remove(interface)
    elif sender_bridge_id == bpdu_details.own_bridge_id:
        bloked_interfaces.add(interface)

    if bpdu_details.own_bridge_id == bpdu_details.root_bridge_id:
        bloked_interfaces.clear()

def update_bpdu_data(data, sender_id, cost):
    new_ethernet_ethernet_802_3 = data[:6] + get_switch_mac()
    bpdu_config2 = bytes.fromhex(format(int(cost), "#010x")[2:] + format(int(sender_id), "#04x")[2:] + "00") + get_switch_mac()
    return new_ethernet_ethernet_802_3 + data[12:30] + bpdu_config2 + data[43:]

def configure_swich(switch_id):
    priority = 0
    interface_types = {}
    with open("configs/switch{}.cfg".format(switch_id), 'r') as file:
        for line in file:
            details = line.replace("\n", "").split(" ")
            if len(details) == 1:
                priority = int(details[0])
            elif len(details) == 2:
                interface_types[details[0]] = details[1]
    return interface_types, priority

def add_802_1_header(data, interface, interface_types, length):
    vlan = interface_types[get_interface_name(interface)]
    if vlan != "T" and data[13:15] != bytes.fromhex("8200"):
        return data[:12] + bytes.fromhex("82000" + format(int(vlan), "#05x")[2:]) + data[12:], length + 4
    else:
        return data, length

def send_to_interface(data, from_interface, to_interface, interface_types, length, vlan_id, bloked_interfaces):
    if interface_types[get_interface_name(to_interface)] == "T":
        if to_interface in bloked_interfaces:
            return
        if vlan_id == -1:
            data, length = add_802_1_header(data, from_interface, interface_types, length)
    else:
        if vlan_id != -1:
            data = data[:12] + data[16:]
            length -= 4
            if int(interface_types[get_interface_name(to_interface)]) != vlan_id:
                return
        elif interface_types[get_interface_name(to_interface)] != interface_types[get_interface_name(from_interface)]:
            return
    send_to_link(to_interface, length, data)

def send_to_all(data, interface, interface_types, length, interfaces, vlan_id, bloked_interfaces):
    for i in interfaces:
        if i != interface:
            send_to_interface(data, interface, i, interface_types, length, vlan_id, bloked_interfaces)

def main():
    # init returns the max interface number. Our interfaces
    # are 0, 1, 2, ..., init_ret value + 1
    switch_id = sys.argv[1]

    num_interfaces = wrapper.init(sys.argv[2:])
    interfaces = range(0, num_interfaces)

    mac_table = {}
    interface_types, priority = configure_swich(switch_id)
    bloked_interfaces = set()
    bpdu_details = BpduDetails(priority, priority, 0, -1)

    print("# Starting switch with id {}".format(switch_id), flush=True)
    print("[INFO] Switch MAC", ':'.join(f'{b:02x}' for b in get_switch_mac()))

    # Create and start a new thread that deals with sending bpdu
    t = threading.Thread(target=send_bpdu_every_sec, args=(bpdu_details, interfaces, interface_types, bloked_interfaces))
    t.start()

    # Printing interface names
    for i in interfaces:
        print(get_interface_name(i))

    while True:
        # Note that data is of type bytes([...]).
        # b1 = bytes([72, 101, 108, 108, 111])  # "Hello"
        # b2 = bytes([32, 87, 111, 114, 108, 100])  # " World"
        # b3 = b1[0:2] + b[3:4].
        interface, data, length = recv_from_any_link()

        dest_mac, src_mac, ethertype, vlan_id = parse_ethernet_header(data)

        # Print the MAC src and MAC dst in human readable format
        dest_mac = ':'.join(f'{b:02x}' for b in dest_mac)
        src_mac = ':'.join(f'{b:02x}' for b in src_mac)

        # Note. Adding a VLAN tag can be as easy as
        # tagged_frame = data[0:12] + create_vlan_tag(10) + data[12:]

        print(f'Destination MAC: {dest_mac.lower()}')
        print(f'Source MAC: {src_mac}')
        print(f'EtherType: {ethertype}')

        print("Received frame of size {} on interface {}".format(length, interface), flush=True)

        mac_table[src_mac] = interface
        if dest_mac.lower() == "01:80:c2:00:00:00":
            process_bpdu(interface, bpdu_details, data, length, interfaces, interface_types, bloked_interfaces)
        elif dest_mac.lower() == "ff:ff:ff:ff:ff:ff":
            send_to_all(data, interface, interface_types, length, interfaces, vlan_id, bloked_interfaces)
        else:
            if dest_mac in mac_table:
                send_to_interface(data, interface, mac_table[dest_mac], interface_types, length, vlan_id, bloked_interfaces)
            else:
                send_to_all(data, interface, interface_types, length, interfaces, vlan_id, bloked_interfaces)

if __name__ == "__main__":
    main()
