// -- c-basic-offset: 4; indent-tabs-mode: nil -- 
#include <math.h>
#include <iostream>
#include <algorithm>
#include "cc.h"
#include "queue.h"
#include <stdio.h>
#include "switch.h"
#include "ecn.h"
using namespace std;

////////////////////////////////////////////////////////////////
//  CC SOURCE. Aici este codul care ruleaza pe transmitatori. Tot ce avem nevoie pentru a implementa
//  un algoritm de congestion control se gaseste aici.
////////////////////////////////////////////////////////////////
int CCSrc::_global_node_count = 0;

CCSrc::CCSrc(EventList &eventlist)
    : EventSource(eventlist,"cc"), _flow(NULL)
{
    _mss = Packet::data_packet_size();
    _acks_received = 0;
    _nacks_received = 0;

    _highest_sent = 0;
    _next_decision = 0;
    _flow_started = false;
    _sink = 0;

	_state = STARTUP;
	_base_rtt = UINT64_MAX;
	_estiamted_bandwidth = 0;
	_last_bandwidth = 0;
	_bandwidth_period_start = eventlist.now();
	_drain_start = eventlist.now();
	_probe_bw_start = eventlist.now();
	_rtt_updated = false;
  
    _node_num = _global_node_count++;
    _nodename = "CCsrc " + to_string(_node_num);

    _cwnd = 10 * _mss;
    _ssthresh = 0xFFFFFFFFFF;
    _flightsize = 0;
    _flow._name = _nodename;
    setName(_nodename);
}

/* Porneste transmisia fluxului de octeti */
void CCSrc::startflow(){
    cout << "Start flow " << _flow._name << " at " << timeAsSec(eventlist().now()) << "s" << endl;
    _flow_started = true;
    _highest_sent = 0;
    _packets_sent = 0;

    while (_flightsize + _mss < _cwnd)
        send_packet();
}

/* Initializeaza conexiunea la host-ul sink */
void CCSrc::connect(Route* routeout, Route* routeback, CCSink& sink, simtime_picosec starttime) {
    assert(routeout);
    _route = routeout;
    
    _sink = &sink;
    _flow._name = _name;
    _sink->connect(*this, routeback);

    eventlist().sourceIsPending(*this,starttime);
}


/* Variabilele cu care vom lucra:
    _nacks_received
    _flightsize -> numarul de bytes aflati in zbor
    _mss -> maximum segment size
    _next_decision 
    _highest_sent
    _cwnd
    _ssthresh
    
    CCAck._ts -> timestamp ACK
    eventlist.now -> timpul actual
    eventlist.now - CCAck._tx -> latency
    
    ack.ackno();
    
    > Puteti include orice alte variabile in restul codului in functie de nevoie.
*/
/* TODO: In mare parte aici vom avea implementarea algoritmului si in functie de nevoie in celelalte functii */


//Aceasta functie este apelata atunci cand dimensiunea cozii a fost depasita iar packetul cu numarul de secventa ackno a fost aruncat.
void CCSrc::processNack(const CCNack& nack){    
    //cout << "CC " << _name << " got NACK " <<  nack.ackno() << _highest_sent << " at " << timeAsMs(eventlist().now()) << " us" << endl;    
    _nacks_received ++;    
    _flightsize -= _mss;    
}    
    
/* Process an ACK.  Mostly just housekeeping*/    
void CCSrc::processAck(const CCAck& ack) {    
    CCAck::seq_t ackno = ack.ackno();    
    
    _acks_received++;    
    _flightsize -= _mss;    

	uint64_t rtt = eventlist().now() - ack.ts();
	bool bandwidth_period = false;
	bool updated_rtt = false, updated_bandwidth = false;
	uint64_t bandwidth, prev_bandwidth;

	if (rtt < _base_rtt) {
		_base_rtt = rtt;
		updated_rtt = true;
		_rtt_updated = true;
	}

	// our bandwidth = data transfered in 0.05 s
	if (_bandwidth_period_start + 50'000'000 < eventlist().now()) {
		_bandwidth_period_start = eventlist().now();
		bandwidth = (_acks_received - _last_acks_recived) * _mss;
		_last_bandwidth = bandwidth;
		_last_acks_recived = _acks_received;
		if (bandwidth > _estiamted_bandwidth || _rtt_updated) {
			prev_bandwidth = _estiamted_bandwidth;
			_estiamted_bandwidth = bandwidth;
			updated_bandwidth = true;
			_rtt_updated = false;
		}
		bandwidth_period = true;
	}

	if (_state == STARTUP && bandwidth_period) {
		if (bandwidth < prev_bandwidth + 0.15 * prev_bandwidth &&
			abs(((int64_t) rtt - (int64_t) _base_rtt)) > 0.15 * _base_rtt) {
			// bandwidth dont rise more than 15%
			_state = DRAIN;
			_drain_start = eventlist().now();
			_cwnd *= 0.76;
			if (_cwnd < _mss) {
				_cwnd = _mss;
			}
		} else {
			_cwnd += _mss;
		}
	} else if (_state == DRAIN) {
		if (_drain_start + 1'000'000'000 < eventlist().now()) {
			// after 0.1 second ques are drained go to probeBw
			_state = PROBE_BW;
			_rised = false;
			_drained = false;
			_probe_bw_start = eventlist().now();
			_cwnd_update = eventlist().now();
		}
	} else if (_state == PROBE_BW) {
		// first 0.4 sec - cwnd == 100%
		// next 0.3 sec cwnd -= 30%
		// next 0.3 sec cwnd += 30%
		if (_probe_bw_start + 1'000'000'000 < eventlist().now()) {
			_probe_bw_start = eventlist().now();
			if (_rised) {
				_cwnd /= 1.3;
				if (_cwnd < _mss) {
					_cwnd = _mss;
				}
				_rised = false;
			} else if (_drained) {
				_cwnd /= 0.7;
				_drained = false;
			}

			if (bandwidth_period && bandwidth < prev_bandwidth - 0.1 * prev_bandwidth &&
				rtt > _base_rtt + 0.2 * _base_rtt) {
				// bandwidth is smaller and rtt is bigger
				_cwnd *= 0.9;
				if (_cwnd < _mss) {
					_cwnd = _mss;
				}
			} else if (bandwidth_period && bandwidth < prev_bandwidth - 0.3 * prev_bandwidth &&
						(rtt < _base_rtt + 0.1 * _base_rtt || updated_rtt)) {
				// bandwidth is smaller but rtt is not bigger
				_cwnd += _mss;
			}
		} else if (_probe_bw_start + 6'00'000'000 < eventlist().now()) {
			if (_drained && !_rised) {
				_cwnd /= 0.7;
				_cwnd *= 1.3;
				_drained = false;
				_rised = true;
			}
			if (updated_rtt || updated_bandwidth) {
				_rised = false;
				_probe_bw_start = eventlist().now();
			}
		} else if (_probe_bw_start + 4'00'000'000 < eventlist().now()) {
			if (!_rised && !_drained) {
				_cwnd *= 0.7;
				if (_cwnd < _mss) {
					_cwnd = _mss;
				}
				_drained = true;
			}
			if (updated_rtt || updated_bandwidth) {
				_drained = false;
				_probe_bw_start = eventlist().now();
			}
		}
	}
}    


/* Functia de receptie, in functie de ce primeste cheama processLoss sau processACK */
void CCSrc::receivePacket(Packet& pkt) 
{
    if (!_flow_started){
        return; 
    }

    switch (pkt.type()) {
    case CCNACK: 
        processNack((const CCNack&)pkt);
        pkt.free();
        break;
    case CCACK:
        processAck((const CCAck&)pkt);
        pkt.free();
        break;
    default:
        cout << "Got packet with type " << pkt.type() << endl;
        abort();
    }

    //now send packets!
    while (_flightsize + _mss < _cwnd)
        send_packet();
}

// Note: the data sequence number is the number of Byte1 of the packet, not the last byte.
/* Functia care se este chemata pentru transmisia unui pachet */
void CCSrc::send_packet() {
    CCPacket* p = NULL;

    assert(_flow_started);

    p = CCPacket::newpkt(*_route,_flow, _highest_sent+1, _mss, eventlist().now());
    
    _highest_sent += _mss;
    _packets_sent++;

    _flightsize += _mss;

    //cout << "Sent " << _highest_sent+1 << " Flow Size: " << _flow_size << " Flow " << _name << " time " << timeAsUs(eventlist().now()) << endl;
    p->sendOn();
}

void CCSrc::doNextEvent() {
    if (!_flow_started){
      startflow();
      return;
    }
}

////////////////////////////////////////////////////////////////
//  CC SINK Aici este codul ce ruleaza pe receptor, in mare nu o sa aducem multe modificari
////////////////////////////////////////////////////////////////

/* Only use this constructor when there is only one for to this receiver */
CCSink::CCSink()
    : Logged("CCSINK"), _total_received(0) 
{
    _src = 0;
    
    _nodename = "CCsink";
    _total_received = 0;
}

/* Connect a src to this sink. */ 
void CCSink::connect(CCSrc& src, Route* route)
{
    _src = &src;
    _route = route;
    setName(_src->_nodename);
}


// Receive a packet.
// seqno is the first byte of the new packet.
void CCSink::receivePacket(Packet& pkt) {
    switch (pkt.type()) {
    case CC:
        break;
    default:
        abort();
    }

    CCPacket *p = (CCPacket*)(&pkt);
    CCPacket::seq_t seqno = p->seqno();

    simtime_picosec ts = p->ts();
    //bool last_packet = ((CCPacket*)&pkt)->last_packet();

    if (pkt.header_only()){
        send_nack(ts,seqno);      
    
        p->free();

        //cout << "Wrong seqno received at CC SINK " << seqno << " expecting " << _cumulative_ack << endl;
        return;
    }

    int size = p->size()-ACKSIZE; 
    _total_received += Packet::data_packet_size();;

    bool ecn = (bool)(pkt.flags() & ECN_CE);

    send_ack(ts,seqno,ecn);
    // have we seen everything yet?
    pkt.free();
}

void CCSink::send_ack(simtime_picosec ts,CCPacket::seq_t ackno,bool ecn) {
    CCAck *ack = 0;
    ack = CCAck::newpkt(_src->_flow, *_route, ackno,ts,ecn);
    ack->sendOn();
}

void CCSink::send_nack(simtime_picosec ts, CCPacket::seq_t ackno) {
    CCNack *nack = NULL;
    nack = CCNack::newpkt(_src->_flow, *_route, ackno,ts);
    nack->sendOn();
}