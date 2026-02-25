
#pragma once
#include <string>
#include <vector>
#include "header/common.h"

using namespace std;
using namespace Eigen;

#define DATAPACKETSIZE 1248
#define POSITIONPACKETSIZE 554



typedef unsigned char   u_char;
typedef unsigned short  u_short;
typedef unsigned int    u_int;
typedef unsigned long   u_long;


class PcapData
{
public:
	PcapData();
	~PcapData();

public:

	struct Channel
	{
		double range; //Distance to object in meters
		int intensity; //Calibrated reflectivity. Range between 0-255
	};
	
	struct Block
	{
		double azimuth; //Azimuth Angle in degrees
		vector<Channel> channels; //Information about the block

	};

	struct DataPacket
	{
		vector<Block> blocks; //12 blocks that belongs to the packet
		double timeStamp; //Time stamp for the packet
		int sensorType; //16 or 32 depending on the channel type
		int returnType; //0 = strongest return, 1 = last return, 2 = dual return
		int epoch; //Store the epoch at which the data was captured
	};

	vector<DataPacket> dataPackets;//all data packets for the current pcap file being read

	struct PositionPacket
	{
		double systemTimeStamp;
		double GPSTimeStamp; //Time stamp for the packet
		string validity; //A = "OK", V = "INVALID"
		double latitude; //Current latitude
		string northSouth; //N = "North", S = "South"
		double longitude; //Current longitude
		string eastWest; //E = "East", W = "West"
		int dataPacketCount; //Number of data packets before position packet

		//double speed; //Speed in knots
		//double course; //True course
		//double dateStamp; //Date stamp
		//double variation; //Variation
		//string tempEastWest; //Need clarification?? ~ Ron


	};

	vector<PositionPacket> positionPackets; //all position packets for the current pcap file being read

	struct Point {
		double X=-1; //Position X
		double Y = -1; //Position Y
		double Z = -1; //Position Z
		int laserID = -1; //LaserID (0-31)
		int intensity = -1; //intensity value (0-255)
		double timeStamp = -1; //GPS time
		double range;
		int returnType = 0; // 0 = Strongest/Second-strongest; 1 = Last return
	};

public:
	
	//pIndex: Packet index, bIndex: Block index, cIndex: Channel Index
	//Data Packet
	void addNewDataPacket();
	void addNewBlock(u_int pIndex);
	void addNewChannel(u_int pIndex, u_int bIndex);
	void addBlockAzimuth(u_int pIndex, u_int bIndex, vector<u_char> azimuth);
	void addDataPacketEpoch(u_int pIndex, int epoch);
	double addDataPacketTimeStamp(u_int pIndex, vector<u_char> timeStamp);
	void addDataPacketInfo(u_int pIndex, vector<u_char> factoryByte);
	void addChannelRange(u_int pIndex, u_int bIndex, u_int cIndex, vector<u_char> range);
	void addChannelIntensity(u_int pIndex, u_int bIndex, u_int cIndex, u_char intensity);

	//Position Packet
	void addNewPositionPacket();
	int checkIfTimeStampExists(vector<u_char> gprmcMessage, vector<u_char> timeStamp);
	double addPositionPacketTimeStamp(u_int pIndex, int dataCount, vector<u_char> positionData);
	bool addPositionPacketGPRMCMessage(u_int pIndex, vector<u_char> gprmcMessage);

	//

	//Routine function to convert hex to number decimal
	unsigned long convtodecnum(char hex[]);

	//Routine to convert hex to ASCII text
	char hexToAscii(char first, char second);

	//Clear Data to being processing next set of packets
	void ClearPcapData();
};

	struct LiDAR_scan
	{
		vector<PcapData::Block> blocks;
		vector<double> timetag_list; //initial time
	};

//raw lidar measurement: 
struct LidarMeas
{
	double timetag; //timetag of firing, second
	double azimuth; //azimuth of firing, degree
	double omega; // omega angle of firing, degree
	double range; //Distance to object in meters, m
	int intensity; //Calibrated reflectivity. Range between 0-255
	Vector3d rILu; //rILu: point I to lidar unit

	double score = -1; //smoothness
	int flag = 1; //0: range beyond the range, -1: neighboring has invalid point, 1 planar point, 2 edge point

};