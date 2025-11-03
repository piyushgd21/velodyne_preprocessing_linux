//#include "../header/PcapData.h"
#include "../header/PcapData.h"
#include <fstream>

PcapData::PcapData()
{
}


PcapData::~PcapData()
{
}

//Add new data packet
void PcapData::addNewDataPacket()
{
	DataPacket newDataPacket;
	dataPackets.push_back(newDataPacket);
}

//Data packet information
void PcapData::addDataPacketInfo(u_int pIndex, vector<u_char> factoryByte) {

	//Each hex code is 2 characters
	//size of character = 2 hex code + 1 null char = 3
	char charReturnMode[3]; //Dual or single mode return
	char charChannelType[3]; //Sensor channel: 16 or 32

							 //Reverse the order of hex code and combine them here
							 //buffer size = 2 hex code char + 1 null char = 3
	snprintf(&charReturnMode[0], 3, "%.2x", (const char*)factoryByte[0]);
	snprintf(&charChannelType[0], 3, "%.2x", (const char*)factoryByte[1]);


	//Set return mode
	if (strcmp(charReturnMode, "37") == 0)
	{
		dataPackets[pIndex].returnType = 0; //strongest return
	}
	else if (strcmp(charReturnMode, "38") == 0)
	{
		dataPackets[pIndex].returnType = 1; //last return
	}
	else if (strcmp(charReturnMode, "39") == 0)
	{
		dataPackets[pIndex].returnType = 2; //dual return
	}
	else
	{
		dataPackets[pIndex].returnType = -1;//Data not available
	}

	//	cout << " SENSOR TYPE = " << charChannelType << endl;
	if (strcmp(charChannelType, "21") == 0)
	{
		dataPackets[pIndex].sensorType = 32; //Data from HDL-32E
	}
	else if (strcmp(charChannelType, "22") == 0)
	{
		dataPackets[pIndex].sensorType = 16; //Data from VLP-16/Puck Lite 
	}
	else if (strcmp(charChannelType, "24") == 0)
	{
		dataPackets[pIndex].sensorType = 17; //Data from Puck HiRes
	}
	else if (strcmp(charChannelType, "28") == 0)
	{
		dataPackets[pIndex].sensorType = 33; //Data from VLP-32C
	}
	else
	{
		dataPackets[pIndex].sensorType = -1;//Data not available
		cout << "Invalid channel" << endl;
	}

}


void PcapData::addDataPacketEpoch(u_int pIndex, int epoch)
{
	dataPackets[pIndex].epoch = epoch;
}

//Add new block
void PcapData::addNewBlock(u_int pIndex)
{
	Block newBlock;
	dataPackets[pIndex].blocks.push_back(newBlock);
}

//Add new channel
void PcapData::addNewChannel(u_int pIndex, u_int bIndex)
{
	Channel newChannel;
	dataPackets[pIndex].blocks[bIndex].channels.push_back(newChannel);
}

//Add packet specific data
double PcapData::addDataPacketTimeStamp(u_int pIndex, vector<u_char> timeStamp)
{
	//Each hex code is 2 characters
	//size of character = 2*4 hex code + 1 null char = 9
	char charTimeStamp[9];

	int timeSize = timeStamp.size();

	//Reverse the order of hex code and combine them here
	//buffer size = 2 hex code char + 1 null char = 3
	for (int i = 0; i < timeSize; i++)
	{
		snprintf(&charTimeStamp[i * 2], 3, "%.2x", (const char*)timeStamp[timeSize - i-1]);
	}

	unsigned long decimalTime = convtodecnum(charTimeStamp);

//	dataPackets[pIndex].timeStamp = (double)decimalTime / 1000000; //timestamp in seconds
	dataPackets[pIndex].timeStamp = (double)decimalTime / 1000; //in ms

	return dataPackets[pIndex].timeStamp;

}

//Add block specific data
void PcapData::addBlockAzimuth(u_int pIndex, u_int bIndex, vector<u_char> azimuth)
{
	
	//Each hex code is 2 characters
	//size of character = 2*2 hex code + 1 null char = 5
	char charAzimuth[5];

	//Reverse the order of hex code and combine them here
	//buffer size = 2 hex code char + 1 null char = 3
	snprintf(&charAzimuth[0], 3, "%.2x", (const char*)azimuth[1]);
	snprintf(&charAzimuth[2], 3, "%.2x", (const char*)azimuth[0]);

	unsigned long decimalAzimuth = convtodecnum(charAzimuth);

	dataPackets[pIndex].blocks[bIndex].azimuth = (double)decimalAzimuth / 100;

}

//Add channel specific data
void PcapData::addChannelRange(u_int pIndex, u_int bIndex, u_int cIndex, vector<u_char> range)
{
	//Each hex code is 2 characters
	//size of character = 2*2 hex code + 1 null char = 5
	char charRange[5];

	//Reverse the order of hex code  and combine them here
	//buffer size = 2 hex code char + 1 null char = 3
	snprintf(&charRange[0], 3, "%.2x", (const char*)range[1]);
	snprintf(&charRange[2], 3, "%.2x", (const char*)range[0]);


	unsigned long decimalRange = convtodecnum(charRange);

	dataPackets[pIndex].blocks[bIndex].channels[cIndex].range = (double)decimalRange*2.0 / 1000; //Range in meters

}

void PcapData::addChannelIntensity(u_int pIndex, u_int bIndex, u_int cIndex, u_char intensity)
{
	//Each hex code is 2 characters
	//size of character = 2hex code + 1 null char = 3
	char charIntensity[3];

	//buffer size = 2 hex code char + 1 null char = 3
	snprintf(&charIntensity[0], 3, "%.2x", (const char*)intensity);

	unsigned long decimalIntensity = convtodecnum(charIntensity);

	dataPackets[pIndex].blocks[bIndex].channels[cIndex].intensity = (int)decimalIntensity; //Intensity value

}

//Add new position packet
void PcapData::addNewPositionPacket()
{
	PositionPacket newPositionPacket;
	positionPackets.push_back(newPositionPacket);
}

//Add position packet specific data
double PcapData::addPositionPacketTimeStamp(u_int pIndex, int dataCount, vector<u_char> timeStamp)
{
	//Each hex code is 2 characters
	//size of character = 2*4 hex code + 1 null char = 9
	char charTimeStamp[9];

	int timeSize = timeStamp.size();

	//Reverse the order of hex code and combine them here
	//buffer size = 2 hex code char + 1 null char = 3
	for (int i = 0; i < timeSize; i++)
	{
		snprintf(&charTimeStamp[i * 2], 3, "%.2x", (const char*)timeStamp[timeSize - i - 1]);
	}

	unsigned long decimalTime = convtodecnum(charTimeStamp);

	//timestamp in seconds
	positionPackets[pIndex].systemTimeStamp = (double)decimalTime / 1000;

	///Debuging truncate system time precision to 1 digit for GPS time synchronization
	//positionPackets[pIndex].systemTimeStamp = floor(positionPackets[pIndex].systemTimeStamp * 10) / 10;

	//End Debug

	positionPackets[pIndex].dataPacketCount = dataCount;

	return positionPackets[pIndex].systemTimeStamp;
}

bool PcapData::addPositionPacketGPRMCMessage(u_int pIndex, vector<u_char> gprmcMessage)
{

	//Each hex code is 2 characters
	//size of character = 2*72 hex code + 1 null char = 9
	char charGprmcMessage[145];

	int gprmcSize = gprmcMessage.size();

	//if (pIndex == 812)
	//	cout << "TEST 1a" << endl;

	//buffer size = 2 hex code char + 1 null char = 3
	std::string newString;
	for (int i = 0; i< gprmcSize; i++)
	{
		snprintf(&charGprmcMessage[i * 2], 3, "%.2x", (const char*)gprmcMessage[i]);
	}

	//if (pIndex == 812)
	//	cout << "TEST 2" << endl;

	//cout << "entered 2...";

	//size of gprmc message buffer
	int length = 145;
	char buf = 0;
	int currentData = 0;

	//string to store gprmc message contents temporarily
	string message;

	//Delimiter for the message contents
	char delimit = ',';

	for (int i = 0; i < length; i++)
	{
		if (i % 2 != 0) {

			char asciiText = hexToAscii(buf, charGprmcMessage[i]);

			if (asciiText == delimit)
			{
				//GPS Time
				if (currentData == 1)
				{

					double hour = stod(message.substr(0, 2));
					double minute = stod(message.substr(2, 2));
					double second = stod(message.substr(4, message.size() - 4));

					//Only GPS time hour from start of day is considered,
					//Since Velodyne time is synchronized from the start of the hour
					positionPackets[pIndex].GPSTimeStamp = hour * 3600 * 1000;// +minute * 60 + second;
					break;

																			  //if (pIndex == 812)
																			  //	cout << "TEST 3" << endl;

																			  //cout << "entered 2a...";

				}
				//Validity
				else if (currentData == 2)
				{
					positionPackets[pIndex].validity = message;


					//if (pIndex == 812)
					//	cout << "TEST 4" << endl;
					//cout << "Validity: " << message << endl;
					//cout << "entered 2b...";

				}
				//Latitude
				else if (currentData == 3)
				{
					//cout << message;
					positionPackets[pIndex].latitude = stod(message);

					//if (pIndex == 812)
					//	cout << "TEST 5" << endl;
					//cout << "entered 2c...";

				}
				//North-south
				else if (currentData == 4)
				{
					positionPackets[pIndex].northSouth = message;
					//cout << "entered 2d...";

				}
				//Longitude
				else if (currentData == 5)
				{
					positionPackets[pIndex].longitude = stod(message);

					//if (pIndex == 812)
					//	cout << "TEST 6" << endl;
					//cout << "entered 2e...";

				}
				//East-west
				else if (currentData == 6)
				{
					positionPackets[pIndex].eastWest = message;

					//if (pIndex == 812)
					//	cout << "TEST 7" << endl;
					//cout << "entered 2f...";

				}

				//cout << currentData << " " << message << endl;
				message.clear();
				currentData++;
			}
			else
			{
				//cout << "entered 2g...";


				//if (pIndex == 812)
				//	cout << "TEST 8" << endl;

				message.push_back(asciiText);
			}

		}
		else {

			//if (pIndex == 812)
			//	cout << "TEST 9" << endl;
			//cout << "entered 2h...";
			buf = charGprmcMessage[i];
		}

		//cout << i << "\n";
	}

	return true;
	//cout << "entered 3...";

	//dataPackets[pIndex].timeStamp = (double)decimalTime / 1000000; //timestamp in seconds

}

char PcapData::hexToAscii(char first, char second)
{
	char hex[5], *stop;
	hex[0] = '0';
	hex[1] = 'x';
	hex[2] = first;
	hex[3] = second;
	hex[4] = 0;
	return strtol(hex, &stop, 16);
}


//Function to convert hex decimal to number decimal
unsigned long PcapData::convtodecnum(char hex[])
{
	char *hexstr;
	int length = 0;
	const int base = 16;     // Base of Hexadecimal Number
	unsigned long decnum = 0;
	int i;

	// Now Find the length of Hexadecimal Number
	for (hexstr = hex; *hexstr != '\0'; hexstr++)
	{
		length++;
	}

	// Now Find Hexadecimal Number
	hexstr = hex;
	for (i = 0; *hexstr != '\0' && i < length; i++, hexstr++)
	{
		// Compare *hexstr with ASCII values
		if (*hexstr >= 48 && *hexstr <= 57)   // is *hexstr Between 0-9
		{
			decnum += (((int)(*hexstr)) - 48) * pow(base, length - i - 1);
		}
		else if ((*hexstr >= 65 && *hexstr <= 70))   // is *hexstr Between A-F
		{
			decnum += (((int)(*hexstr)) - 55) * pow(base, length - i - 1);
		}
		else if (*hexstr >= 97 && *hexstr <= 102)   // is *hexstr Between a-f
		{
			decnum += (((int)(*hexstr)) - 87) * pow(base, length - i - 1);
		}
		else
		{
			cout << "Invalid Hexadecimal Number \n";

		}
	}
	return decnum;
}

//Below Function Deprecated
int PcapData::checkIfTimeStampExists(vector<u_char> gprmcMessage, vector<u_char> timeStamp)
{
	
	
	///////////Debugging only


	//Each hex code is 2 characters
	//size of character = 2*4 hex code + 1 null char = 9
	char charTimeStamp[9];

	int timeSize = timeStamp.size();

	//Reverse the order of hex code and combine them here
	//buffer size = 2 hex code char + 1 null char = 3
	for (int i = 0; i < timeSize; i++)
	{
		snprintf(&charTimeStamp[i * 2], 3, "%.2x", (const char*)timeStamp[timeSize - i - 1]);
	}

	unsigned long decimalTime = convtodecnum(charTimeStamp);

	double systemTimeStamp = (double)decimalTime / 1000000; //timestamp in seconds

	////////////////////////// End debugging. Above statement only for debugging
	
	
	
	
	
	//Each hex code is 2 characters
	//size of character = 2*72 hex code + 1 null char = 145
	char charGprmcMessage[145];

	int gprmcSize = gprmcMessage.size();

	//buffer size = 2 hex code char + 1 null char = 3
	std::string newString;
	for (int i = 0; i< gprmcSize; i++)
	{
		snprintf(&charGprmcMessage[i * 2], 3, "%.2x", (const char*)gprmcMessage[i]);
	}

	//size of gprmc message buffer
	int length = 145;
	char buf = 0;
	int currentData = 0;

	int timeExists = 0;

	//string to store gprmc message contents temporarily
	string message;

	//Delimiter for the message contents
	char delimit = ',';

	for (int i = 0; i < length; i++)
	{
		if (i % 2 != 0){

			char asciiText = hexToAscii(buf, charGprmcMessage[i]);

			if (asciiText == delimit)
			{
				//GPS Time
				if (currentData == 1)
				{
					double hour = stod(message.substr(0, 2));
					double minute = stod(message.substr(2, 2));
					double second = stod(message.substr(4, message.size() - 4));

					double GPSTimeStamp = hour * 3600 + minute * 60 + second;

					if (systemTimeStamp>1000 && systemTimeStamp<1008)
						cout << "position packet: " << systemTimeStamp << "\t" << message <<"\t"<< endl;
					
					for (int i = 0; i < positionPackets.size(); i++)
					{
						if (GPSTimeStamp == positionPackets[i].GPSTimeStamp)
						{
							timeExists = 1;
						}
					}

					return timeExists;
				}

				message.clear();
				currentData++;
			}
			else
			{
				message.push_back(asciiText);
			}

		}
		else{
			buf = charGprmcMessage[i];
		}
	}

}

void PcapData::ClearPcapData()
{
	vector<DataPacket>().swap(dataPackets);

	//Leave the last position packet from the previous read to allow for interpolation
if (positionPackets.size()>20)
	vector<PositionPacket>(positionPackets.end()-10, positionPackets.end()).swap(positionPackets);
	
int testing = 1;
	//vector<PositionPacket>().swap(positionPackets);
}