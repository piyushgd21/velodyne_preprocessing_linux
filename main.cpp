
#include <map>
#include <pcap.h>
#include <pcl/point_types.h>
#include "../header/tic_toc.h"
#include "../header/common.h"
#include "../header/PcapData.h"
#include <boost/filesystem.hpp>


const std::map<std::string, int> kSensorNameToType = { {"HDL32E",32},{"VLP32C",33},{"VLP16",16} ,{"VLP16HR",17} };

//*********************************************************
// Get omega anlge for each laser beam
//*********************************************************
void getOmegaAngle(int sensorType, int channel, double &omega)
{
    // Information for original VLP-16
    if (sensorType == 16)
    {
        if (channel == 0)
            omega = -15;

        else if (channel == 1)
            omega = 1;

        else if (channel == 2)
            omega = -13;

        else if (channel == 3)
            omega = 3;

        else if (channel == 4)
            omega = -11;

        else if (channel == 5)
            omega = 5;

        else if (channel == 6)
            omega = -9;

        else if (channel == 7)
            omega = 7;

        else if (channel == 8)
            omega = -7;

        else if (channel == 9)
            omega = 9;

        else if (channel == 10)
            omega = -5;

        else if (channel == 11)
            omega = 11;

        else if (channel == 12)
            omega = -3;

        else if (channel == 13)
            omega = 13;

        else if (channel == 14)
            omega = -1;

        else if (channel == 15)
            omega = 15;

        else
        {
            omega = 999; // Invalid channel
            cout << "Invalid channel" << endl;
        }
    }
    else if (sensorType == 17) // vlp hi-res
    {
        if (channel == 0)
            omega = -10;

        else if (channel == 1)
            omega = 0.67;

        else if (channel == 2)
            omega = -8.67;

        else if (channel == 3)
            omega = 2;

        else if (channel == 4)
            omega = -7.33;

        else if (channel == 5)
            omega = 3.33;

        else if (channel == 6)
            omega = -6;

        else if (channel == 7)
            omega = 4.67;

        else if (channel == 8)
            omega = -4.67;

        else if (channel == 9)
            omega = 6;

        else if (channel == 10)
            omega = -3.33;

        else if (channel == 11)
            omega = 7.33;

        else if (channel == 12)
            omega = -2;

        else if (channel == 13)
            omega = 8.67;

        else if (channel == 14)
            omega = -0.67;

        else if (channel == 15)
            omega = 10;

        else
        {
            omega = 999; // Invalid channel
            cout << "Invalid channel" << endl;
        }
    }
    else if (sensorType == 32) // HDL-32E
    {
        if (channel == 0)
            omega = -30.67;

        else if (channel == 1)
            omega = -9.33;

        else if (channel == 2)
            omega = -29.33;

        else if (channel == 3)
            omega = -8.00;

        else if (channel == 4)
            omega = -28.00;

        else if (channel == 5)
            omega = -6.66;

        else if (channel == 6)
            omega = -26.66;

        else if (channel == 7)
            omega = -5.33;

        else if (channel == 8)
            omega = -25.33;

        else if (channel == 9)
            omega = -4.00;

        else if (channel == 10)
            omega = -24.00;

        else if (channel == 11)
            omega = -2.67;

        else if (channel == 12)
            omega = -22.67;

        else if (channel == 13)
            omega = -1.33;

        else if (channel == 14)
            omega = -21.33;

        else if (channel == 15)
            omega = 0;

        else if (channel == 16)
            omega = -20.00;

        else if (channel == 17)
            omega = 1.33;

        else if (channel == 18)
            omega = -18.67;

        else if (channel == 19)
            omega = 2.67;

        else if (channel == 20)
            omega = -17.33;

        else if (channel == 21)
            omega = 4.00;

        else if (channel == 22)
            omega = -16.00;

        else if (channel == 23)
            omega = 5.33;

        else if (channel == 24)
            omega = -14.67;

        else if (channel == 25)
            omega = 6.67;

        else if (channel == 26)
            omega = -13.33;

        else if (channel == 27)
            omega = 8.00;

        else if (channel == 28)
            omega = -12.00;

        else if (channel == 29)
            omega = 9.33;

        else if (channel == 30)
            omega = -10.67;

        else if (channel == 31)
            omega = 10.67;
        else
        {
            omega = 999; // Invalid channel
            cout << "Invalid channel" << endl;
        }
    }

    else if (sensorType == 33) // VLP-32C
    {
        if (channel == 0)
            omega = -25;

        else if (channel == 1)
            omega = -1;

        else if (channel == 2)
            omega = -1.667;

        else if (channel == 3)
            omega = -15.639;

        else if (channel == 4)
            omega = -11.31;

        else if (channel == 5)
            omega = 0;

        else if (channel == 6)
            omega = -0.667;

        else if (channel == 7)
            omega = -8.843;

        else if (channel == 8)
            omega = -7.254;

        else if (channel == 9)
            omega = 0.333;

        else if (channel == 10)
            omega = -0.333;

        else if (channel == 11)
            omega = -6.148;

        else if (channel == 12)
            omega = -5.333;

        else if (channel == 13)
            omega = 1.333;

        else if (channel == 14)
            omega = 0.667;

        else if (channel == 15)
            omega = -4;

        else if (channel == 16)
            omega = -4.667;

        else if (channel == 17)
            omega = 1.667;

        else if (channel == 18)
            omega = 1;

        else if (channel == 19)
            omega = -3.667;

        else if (channel == 20)
            omega = -3.333;

        else if (channel == 21)
            omega = 3.333;

        else if (channel == 22)
            omega = 2.333;

        else if (channel == 23)
            omega = -2.667;

        else if (channel == 24)
            omega = -3;

        else if (channel == 25)
            omega = 7;

        else if (channel == 26)
            omega = 4.667;

        else if (channel == 27)
            omega = -2.333;

        else if (channel == 28)
            omega = -2;

        else if (channel == 29)
            omega = 15;

        else if (channel == 30)
            omega = 10.333;

        else if (channel == 31)
            omega = -1.333;
        else
        {
            omega = 999; // Invalid channel
            cout << "Invalid channel" << endl;
        }

        //	omega = -omega;
    }

    else
    {
        cout << "Sensor type not found." << endl;
    }
}

//*********************************************************
// Get azimuth offset for each laser beam
//*********************************************************
void getAzimuthOffset(int sensorType, int channel, double &azimuthOffset)
{
    // double azimuthOffset;

    // VLP-32C
    if (sensorType == 33)
    {
        if (channel == 17 || channel == 9 || channel == 1 || channel == 27 || channel == 19)
            azimuthOffset = 4.2;

        else if (channel == 29 || channel == 25 || channel == 21 || channel == 13 || channel == 5 || channel == 31 || channel == 23 || channel == 15 || channel == 11 || channel == 7 || channel == 3)
            azimuthOffset = 1.4;

        else if (channel == 30 || channel == 26 || channel == 22 || channel == 18 || channel == 10 || channel == 2 || channel == 24 || channel == 16 || channel == 8 || channel == 4 || channel == 0)
            azimuthOffset = -1.4;

        else if (channel == 14 || channel == 6 || channel == 28 || channel == 20 || channel == 12)
            azimuthOffset = -4.2;
        else
        {
            azimuthOffset = 999; // Invalid channel
            cout << "Invalid channel" << endl;
        }
    }
    else
        azimuthOffset = 0;
}

//*********************************************************
// Reorder the laser beam according to azimuth (smallest to largest)
//*********************************************************
void getOrderedChannel(int sensorType, vector<int> &vec)
{
    // double azimuthOffset;

    // VLP16/Hi res
    if (sensorType == 16 || sensorType == 17)
    {
        vector<int> channelIds{15, 13, 11, 9, 7, 5, 3, 1, 14, 12, 10, 8, 6, 4, 2, 0};
        vec = channelIds;
    }

    // HDL32E
    else if (sensorType == 32)
    {
        vector<int> channelIds{31, 29, 27, 25, 23, 21, 19, 17, 15, 13, 11, 9, 7, 5, 3, 1,
                               30, 28, 26, 24, 22, 20, 18, 16, 14, 12, 10, 8, 6, 4, 2, 0};
        vec = channelIds;
    }
	else if (sensorType == 33)
	{
		vector<int> channelIds{ 29, 30, 25, 26, 21, 22, 17, 13, 18, 14, 9, 5, 10, 6, 1, 2,
			31, 28, 27, 23, 24, 20, 19, 15, 16, 12, 11, 8, 7, 4, 3, 0 };
		vec = channelIds;
	}
    else
    {
        throw std::runtime_error("Wrong sensor type for ordered channel id");
    }
}


//*********************************************************
// Read calibration file
//*********************************************************
void ReadCalibrationFile(ifstream &inputf, vector<SensorCalibrationInput> &beam_IOPs, LiDARUnitCalibration &newCalibration)
{
	//SkipComments_(inputf);
	int lineCount = 0;

    //Swap unwanted data in line stream
	double temp;
	double temp1, temp2, temp3;

	//LiDARUnitCalibration newCalibration;
	SensorCalibrationInput tempLaserCalibration;

    string line;
    while (getline(inputf, line))
    {
        if (line.find_first_of("!") == std::string::npos && (line.find_first_not_of("\t\n\v\f\r") != std::string::npos))
        {
            vector<string> words;
            std::istringstream iss(line);
            do
            {
                // Read a word
                string word;
                iss >> word;
                if (!word.empty())
                    words.push_back(word);
            } while (iss);

            if (lineCount == 0)
            {
                newCalibration.sensorID = words[0];
                newCalibration.sensorLaserCount = stoi(words[1]);
             if(words.size()> 2)
                newCalibration.hiResFlag = stoi(words[2]);
            }
            else if (lineCount == 1)
                newCalibration.calibrationModel = stoi(words[0]);

            else if (lineCount == 2)

                newCalibration.referenceUnitID = words[0];
            else if (lineCount == 3)
            {
                newCalibration.X0 = stod(words[0]);
                newCalibration.Y0 = stod(words[1]);
                newCalibration.Z0 = stod(words[2]);
                newCalibration.omega = stod(words[3]);
                newCalibration.phi = stod(words[4]);
                newCalibration.kappa = stod(words[5]);
            }
            else if (lineCount > 3 && lineCount <= newCalibration.sensorLaserCount + 3)
            {
                tempLaserCalibration.sAlpha = stod(words[0]);
                tempLaserCalibration.delAlpha = stod(words[1]);
                tempLaserCalibration.sBeta = stod(words[2]);
                tempLaserCalibration.delBeta = stod(words[3]);
                tempLaserCalibration.sRange = stod(words[4]);
                tempLaserCalibration.delRange = stod(words[5]);

                newCalibration.laserParameters.push_back(tempLaserCalibration);
            }
            //cout << line<<endl;
            lineCount++;
        }
    }

    cout << lineCount<<endl;
    beam_IOPs = newCalibration.laserParameters;

    for(int i = 0; i < beam_IOPs.size(); i ++)
    {
        if(newCalibration.calibrationModel == 0)
        {
            beam_IOPs[i] = beam_IOPs[0];
        }
        
        tempLaserCalibration = beam_IOPs[i];
        cout <<  tempLaserCalibration.sAlpha
				<<"\t"<< tempLaserCalibration.delAlpha
				<<"\t"<< tempLaserCalibration.sBeta
				<<"\t"<< tempLaserCalibration.delBeta
				<<"\t"<< tempLaserCalibration.sRange
				<<"\t"<< tempLaserCalibration.delRange <<endl;
    }
}


int main(int argc, char **argv)
{

    PcapData *pcap_data_all = new PcapData();
    vector<string> pcap_list;

    string folder = argv[1];
    bool flagTxt = false;
    if (argc == 4)
    {
        string action(argv[3]);
        if (action == "txt")
            flagTxt = true;

        cout << "\tExporting txt? " << flagTxt << endl;
    }

    cout << "Processing folder: " << folder << endl;
    folder = folder + "/";
    string folderPcap = folder + "pcap/";
    string filePcapList = folderPcap + "pcap_list.txt";
    fstream fPcap;
    fPcap.open(filePcapList);

    // load input for each system
    string str;
    while (fPcap >> str)
        pcap_list.push_back(folderPcap + str);

    // load iop of the unit
    string calibFile = folderPcap + string(argv[2]);
	ifstream calibStream(calibFile);

    cout << "Calibration file: " << calibFile <<endl;
    vector<SensorCalibrationInput> sensor_IOP;
	LiDARUnitCalibration LiDARCalibration;
    ReadCalibrationFile(calibStream, sensor_IOP, LiDARCalibration);

    string outputDir = folder + "/sequence";
    boost::filesystem::create_directories(outputDir);
    string outputDirVlp = outputDir + "/vlp";
    boost::filesystem::create_directories(outputDirVlp);

    // = m_LidarFiles[systemID];
    // LidarPara tempPara = m_LidarCalib[systemID];

    // Create an char array to hold the error when a PCAP file could not be loaded.
    TicToc t_loading;
    int skipPositionPackets = 0;

    char errbuff[PCAP_ERRBUF_SIZE];
    for (int i_pcap = 0; i_pcap < pcap_list.size(); i_pcap++)
    {
        string pcap_path = pcap_list[i_pcap];
        pcap_t *pcap = pcap_open_offline(pcap_path.c_str(), errbuff);

        cout << "\tLoading PCAP File: " << pcap_path << endl;

        // Create a header object:
        struct pcap_pkthdr *header;

        // Create a character array using a u_char
        const u_char *data;

        // Loop through all the available packets
        u_int dataPacketCount = 0;
        u_int positionPacketCount = 0;
        u_int globalPacketCount = 0;
        int dataPacketIndex;

        int totalPointCloudPoints = 0;
        int totalPoints = 0;
        int bopPointsExcluded = 0;

        // This report the duration of data collected by the LiDAR sensor
        double systemStartTime = 0, systemEndTime = 0;

        bool bDataPacketProcessData = false;
        bool bAzimuth = false;
        bool bRange = false;
        bool bIntensity = false;

        // Check to see if the last read packet is a position packet
        // We start processing data immediately after a position packet is read after 1 seconds
        bool bStartProcess = false;

        int returnValue;
        // int skipPositionPackets = 0;
        int packetNum = 0;

        // go through pcap file
        while (returnValue = pcap_next_ex(pcap, &header, &data) >= 0)
        {
            packetNum++;

            if (header->len != header->caplen)
            {
                cout << "Warning! Capture size different than packet size: " << header->len << "bytes" << endl;
                continue;
            }

            // Check to see if data packet or position packet
            if (header->caplen == DATAPACKETSIZE)
            {
                // Add new data packet here
                pcap_data_all->addNewDataPacket();

                dataPacketIndex = pcap_data_all->dataPackets.size() - 1;

                // Initialize block count and channel count here
                u_int blockCount = -1;
                u_int channelCount = -1;

                // Loop through the data packet
                for (u_int i = 0; (i < header->caplen); i++)
                {

                    // Start of each packet has 42 byte packet header

                    // Each block has 2 byte block header +
                    // 2 bytes azimuth + 32*(2 bytes distance + 1 bytes reflectivity)
                    //= 2 + 2 + 32 x 3 = 100 bytes of data

                    // End of each packet has 4 bytes of timestamp and 2 factory byte data(end)
                    //  = 4 + 2 = 6 bytes

                    // For one data packet -> 12 blocks
                    // For one block -> one time tag, one measurement for 32 beam, 0.2 degree
                    // 0.66ms for one data packet, 0.055 ms for one block.
                    // 100 ms per round. 1 min-> 600 rounds
                    if (i > 41 && (i - 42) % 100 == 0 && i < header->caplen - 6) // check the begining of each block
                    {
                        pcap_data_all->addNewBlock(dataPacketIndex);

                        // Re-nitialize channel count for each block
                        channelCount = -1;

                        // Get ready for azimuth data
                        bAzimuth = true;
                        // printf("%.2x ", data[i]);
                        blockCount++;

                        // Skip the rest of the xFFEE header flag (first two bytes
                        i += 1;
                    }

                    // Azimuth is 2 bytes
                    else if (bAzimuth)
                    {
                        bAzimuth = false;

                        vector<u_char> azimuthData;
                        azimuthData.push_back(data[i]);     // 1st byte
                        azimuthData.push_back(data[i + 1]); // 2nd byte

                        pcap_data_all->addBlockAzimuth(dataPacketIndex, blockCount, azimuthData);

                        // Get ready for range data
                        bRange = true;

                        // Skip the rest of azimuth data
                        i += 1;
                    }

                    // Channel data are 3 bytes
                    // We add the channels starting with the range data
                    else if (bRange)
                    {
                        bRange = false;

                        // If we are not near the end of the packet
                        // Keep adding next available channel
                        if (i < header->caplen - 6 - 1)
                        {

                            // Add a new channel
                            pcap_data_all->addNewChannel(dataPacketIndex, blockCount);
                            channelCount++;

                            vector<u_char> rangeData;
                            rangeData.push_back(data[i]);     // 1st byte
                            rangeData.push_back(data[i + 1]); // 2nd byte

                            pcap_data_all->addChannelRange(dataPacketIndex, blockCount, channelCount, rangeData);

                            // Skip the rest of range data
                            i += 1;

                            // Get ready to collect intensity data for this channel
                            bIntensity = true;
                        }
                    }

                    // We add the channels with the intensity
                    else if (bIntensity)
                    {
                        bIntensity = false;

                        pcap_data_all->addChannelIntensity(dataPacketIndex, blockCount, channelCount, data[i]);

                        // Get ready to receive range data from next channel
                        bRange = true;
                    }

                    // Capture Packet timestamp data
                    // 4 bytes preceeding the last 2 bytes in the packet contain the timestamp data
                    if (i == header->caplen - 6)
                    {
                        // Time stamp is 4 bytes
                        vector<u_char> timeStampData;
                        timeStampData.push_back(data[i]);     // 1st byte
                        timeStampData.push_back(data[i + 1]); // 2nd byte
                        timeStampData.push_back(data[i + 2]); // 3rd byte
                        timeStampData.push_back(data[i + 3]); // 4th byte
                                                              //	printf("test = 2");
                        double packetTime = pcap_data_all->addDataPacketTimeStamp(dataPacketIndex, timeStampData);

                        // Factory byte: Information about type of sensor and number of returns(dual or single)
                        vector<u_char> factoryByteData;
                        factoryByteData.push_back(data[i + 4]); // 1st byte
                        factoryByteData.push_back(data[i + 5]); // 2nd byte

                        pcap_data_all->addDataPacketInfo(dataPacketIndex, factoryByteData);

                        // Skip the remaining time data and unused bytes
                        i += 5;
                    }
                }

                dataPacketCount++;
            }

            if (header->caplen == POSITIONPACKETSIZE)
            {
                // skip position packets in the beginning
                skipPositionPackets++;
                // cout << skipPositionPackets<<endl;
                if (skipPositionPackets <= 500)
                {
                    // Temp data structures to pass position data
                    vector<u_char> timeStamp;    // Time stamp
                    vector<u_char> gprmcMessage; // GPRMC message

                    // Check if the GPS time stamp already exists
                    // First 240 bytes of this packet are ethernet headers and unused data

                    for (u_int i = 240; (i < header->caplen); i++)
                    {

                        // 72 byte GPRMC message
                        if (i >= 248 && i <= 319)
                        {
                            gprmcMessage.push_back(data[i]);
                        }

                        // 4 byte time stamp data
                        if (i >= 240 && i <= 243)
                        {
                            timeStamp.push_back(data[i]);
                        }
                    }

                    pcap_data_all->addNewPositionPacket();

                    int positionPacketIndex = pcap_data_all->positionPackets.size() - 1;
                    int lastDataPacketIndex = pcap_data_all->dataPackets.size() - 1;

                    // Add the collected time stamp and gprmc message to the position packet
                    double positionPacketTime = pcap_data_all->addPositionPacketTimeStamp(positionPacketIndex, dataPacketIndex, timeStamp);

                    bool validPositionPacket = true;
                    validPositionPacket = pcap_data_all->addPositionPacketGPRMCMessage(positionPacketIndex, gprmcMessage);

                    if (validPositionPacket)
                    {
                        // Let's process the data once we have more than one second of data packet
                        if (bDataPacketProcessData)
                        {
                            //	printf("test = 4");
                            bStartProcess = true;
                        }
                        // Show the packet number
                        // printf("Position Packet # %i\n", positionPacketCount);

                        positionPacketCount++;
                        //}
                        //	printf("%d \n", positionPacketCount);
                    }

                } // check the position packets

            } // end of check position packets

        } // end of go through all packets
        cout << "\t\t" << packetNum << "  " << dataPacketCount << "  " << positionPacketCount << endl;
    }

    cout << std::fixed << setprecision(4);
    cout << pcap_data_all->positionPackets[0].GPSTimeStamp << endl;
    cout << pcap_data_all->positionPackets[1].GPSTimeStamp << endl;
    cout << pcap_data_all->positionPackets[499].GPSTimeStamp << endl;

    // adjust the timetag
    for (int i = 1; i < pcap_data_all->dataPackets.size(); i++)
    {
        while (pcap_data_all->dataPackets[i].timeStamp < pcap_data_all->dataPackets[i - 1].timeStamp)
            pcap_data_all->dataPackets[i].timeStamp += 3600000.0;
    }

    // update VLP sensor type and return type
    int vlpType = pcap_data_all->dataPackets[0].sensorType;
    int returnType = pcap_data_all->dataPackets[0].returnType;
    std::cout << "VLP sensor type: " << vlpType << ", return type: " << returnType << endl;

	if (kSensorNameToType.find(LiDARCalibration.sensorID) == kSensorNameToType.end())
	{
		throw::runtime_error("sensor name is not found. ");
		return 0 ;
	}
	if (kSensorNameToType.at(LiDARCalibration.sensorID) != vlpType)
	{
		std::cout << "sensor types are not compatible:" << std::endl;
		std::cout << "sensor type from .scalib is: " << kSensorNameToType.at(LiDARCalibration.sensorID) << std::endl;
		std::cout << "sensor type from .pcap is: " << vlpType << std::endl;
		//system("pause");
		vlpType = kSensorNameToType.at(LiDARCalibration.sensorID);
	}

    system("read -p 'Press Enter to continue...' var");
    //if (vlpType == 16)
    //    vlpType = 17; // @_@ issue with Backpack LiDAR (cpt)
    // m_LidarCalib[systemID].vlpType = vlpType;
    // m_LidarCalib[systemID].returnType = returnType;
    cout << "VLP sensor type: " << vlpType << ", return type: " << returnType << endl;
    cout << "Time of loading: " << t_loading.toc() << "ms" << endl;
    string pOut = outputDir + "/check.txt";
    ofstream outCheck(pOut, ifstream::out);
    // outCheck.open(pOut);
    outCheck << std::setprecision(5) << std::fixed;

    cout << "Number of packects: " << pcap_data_all->dataPackets.size() << endl;
    cout << "Time duration of data: " << (pcap_data_all->dataPackets.back().timeStamp - pcap_data_all->dataPackets[0].timeStamp) / 1000.0 << " s\n";

    for (int i = 0; i < pcap_data_all->dataPackets.size(); i++)
        outCheck << i << "\t" << std::setprecision(5) << pcap_data_all->dataPackets[i].timeStamp << endl;

    // for vlp 32c, double the range
    if (vlpType == 33)
    {
        for (int i = 0; i < pcap_data_all->dataPackets.size(); i++)
        {
            if (pcap_data_all->dataPackets[i].sensorType != 33)
            {
                cout << "Problem: it should be 33 for sensor type, current sensor type is "<< pcap_data_all->dataPackets[i].sensorType << endl;
				continue;
                //system("Pause");
            }
            for (int j = 0; j < pcap_data_all->dataPackets[i].blocks.size(); j++)
            {
                for (int k = 0; k < pcap_data_all->dataPackets[i].blocks[j].channels.size(); k++)
                {
                    pcap_data_all->dataPackets[i].blocks[j].channels[k].range *= 2.0;
                }
            }
        }
    }
    
    //------------------------save the raw data to scan line **************************
    vector<LiDAR_scan> lidarScan;
    int totalNumValidRange = 0;
    double dataPacketsystemTime;
    double tempGPSTime, adjustedPointTime;
    double gpsTime;
    double systemTime1, systemTime2;
    int flag = 0; // flag for a line is started or not
    int currentPositionPacketIndex = 0;

    // azimuth range
    double azimuthStart, azimuthEnd;
    azimuthStart = -1;
    azimuthEnd = -1;
    double rangeStart, rangeEnd;
    rangeStart = -1.0;
    rangeEnd = 10000.0;

    double tDur = 0.1; // 0.1s

    int numBeam;
    double FiringTime, FiringInterval;  // us
    if (vlpType == 32 || vlpType == 33) // for hdl32e vlp32c
    {
        numBeam = 32;
    }
    else if (vlpType == 16 || vlpType == 17)
    {
        numBeam = 16;
    }

    if (vlpType == 32) // for hdl32e
    {
        FiringTime = 46.08;
        FiringInterval = 1.152;
    }
    else
    {
        FiringTime = 55.296;
        FiringInterval = 2.304;
    }

    // scanline related
    vector<double> azimuthOffset, timeOffset, laserOmega;
    for (int i = 0; i < numBeam; i++)
    {
        if (vlpType == 33)                                       // 32 beam, vlp32c
            timeOffset.push_back(FiringInterval * (int(i / 2))); // microsecond)
        else if (vlpType == 16 || vlpType == 17)
            timeOffset.push_back(FiringInterval * i); // microsecond)
        else if (vlpType == 32)                       // hdl32
            timeOffset.push_back(FiringInterval * i); // microsecond)

        double tem;
        getAzimuthOffset(vlpType, i, tem); // only valid for vlp32c
        azimuthOffset.push_back(tem);
        getOmegaAngle(vlpType, i, tem);
        laserOmega.push_back(tem);
    }

    int factor;
    if (returnType == 0 || returnType == 1) // strongest or last return
        factor = 1;
    else if (returnType == 2)
        factor = 2;

    double preAzimuth = NAN;
    double preDataPacketsystemTime = NAN;
    vector<vector<vector<LidarMeas>>> totalScans; // scanline ID, firing ID, beam ID
    vector<vector<LidarMeas>> currentScan;

    /****************** Output *******************************/
    string pTime = outputDir + "/times.txt";
    ofstream outTime(pTime, ifstream::out);
    outTime << std::setprecision(5) << std::fixed;

    double t_bin = 0.0, t_txt = 0.0;
    // export the scan in the format of scan with maximum omage to minimum

    vector<int> orderedScanId;
    getOrderedChannel(vlpType, orderedScanId);

    int lineCount = 0;
    // go through data packets
    double SCAN_DURATION = 100.0; //nominal
 
    // vector<int> vecLines;
    //     vector<int> vecPoints;
    //     vector<double> timeStart;
    //     vector<double> dur
    //outTime << std::setprecision(5) << tAbsolute << "\t" << lineCount << "\t" << numFiring * numBeam << endl;

    for (int i = 0; i < pcap_data_all->dataPackets.size(); i++)
    {
        // --- 1. For a package, 1 timestamp
        dataPacketsystemTime = pcap_data_all->dataPackets[i].timeStamp; // time in ms, second of the hour

        if (preDataPacketsystemTime != NAN && dataPacketsystemTime - preDataPacketsystemTime > 10.0) // gap in lidar data
        {
            cout << "Warning, Gaps in LiDAR data: " << dataPacketsystemTime - preDataPacketsystemTime << " ms.." << endl;
            if (!currentScan.empty())
            {
                totalScans.push_back(currentScan);
                preAzimuth = NAN;
                currentScan.clear();
            }
        }
        preDataPacketsystemTime = dataPacketsystemTime; // update time

        for (int j = 0; j < pcap_data_all->dataPackets[i].blocks.size(); j = j + factor) // go through blocks, if dual return, skip the odd number of block
        {
            int blockID = j;
            // --- 2. For a package, 1 azimuth angle
            // Initial azimuth angle available for the block (0 - 360 range)
            double azimuth_cur = pcap_data_all->dataPackets[i].blocks[j].azimuth;
            double azimuth_next;                                          // azimuth angle of next block
            if (j + factor < pcap_data_all->dataPackets[i].blocks.size()) // next valid block is in the same package
                azimuth_next = pcap_data_all->dataPackets[i].blocks[j + factor].azimuth;
            else
            {
                if (i + 1 < pcap_data_all->dataPackets.size() && (pcap_data_all->dataPackets[i + 1].timeStamp - dataPacketsystemTime < 10.0)) // not the last packets, and next packets is continuous
                    azimuth_next = pcap_data_all->dataPackets[i + 1].blocks[0].azimuth;
                else
                    continue; // skip this block
            }

            if (preAzimuth != NAN && abs(azimuth_cur - preAzimuth) > 180.0) // start a new scan
            {
                if (!currentScan.empty())
                {
                    totalScans.push_back(currentScan);

                    // export --------------
                    while (totalScans.size() > 1)
                    {
                        double tIni = totalScans[0][0][0].timetag;

                        vector<float> lidar_data_buffer;
                        int numFiring = totalScans[0].size();

                        double tAbsolute = tIni + pcap_data_all->positionPackets[0].GPSTimeStamp;

                        double temTimeDur = (totalScans[1][0][0].timetag - tIni);

                        double actualTimeDuration = totalScans[0].back().back().timetag - totalScans[0][0][0].timetag; //in ms
                        actualTimeDuration =  ceil(actualTimeDuration/10.0+0.5)*10.0;

                        temTimeDur = min(temTimeDur, actualTimeDuration);
                        //temTimeDur = temTimeDur > 150.0 ? SCAN_DURATION * 1.1: temTimeDur;


                        outTime << std::setprecision(5) << tAbsolute << "\t" << temTimeDur <<"\t" << lineCount << "\t" << numFiring * numBeam << endl;



                        for (int nFiring = 0; nFiring < numFiring; nFiring++)
                        {
                            int firingID = nFiring;
                            for (int nBeam = 0; nBeam < numBeam; nBeam++) // go through each beam
                            {
                                int beamID = orderedScanId[nBeam];
                                double range = totalScans[0][firingID][beamID].range;
                                double azimuth = totalScans[0][firingID][beamID].azimuth;
                                double omega = totalScans[0][firingID][beamID].omega;
                                double gpsTime = totalScans[0][firingID][beamID].timetag;
                                Vector3d r_i_Lu = totalScans[0][firingID][beamID].rILu;
                                int intensity = totalScans[0][firingID][beamID].intensity;


                                lidar_data_buffer.push_back(float(r_i_Lu(0)));
                                lidar_data_buffer.push_back(float(r_i_Lu(1)));
                                lidar_data_buffer.push_back(float(r_i_Lu(2)));

                                double tRatio = (gpsTime - tIni) / temTimeDur;
                                // lidar_data_buffer.push_back(float(gpsTime));
                                lidar_data_buffer.push_back(float(tRatio));
                                lidar_data_buffer.push_back(float(intensity));

                            }
                        }

                        int num_elements = lidar_data_buffer.size();

                        string binLidar = outputDirVlp + "/" + to_string(lineCount) + ".bin";

                        TicToc t_1;
                        std::ofstream fBinLidar(binLidar, std::ifstream::out | std::ifstream::binary);
                        fBinLidar.write((char *)&lidar_data_buffer[0], num_elements * sizeof(float));
                        fBinLidar.close();
                        t_bin += t_1.toc();

                        TicToc t_2;
                        if (flagTxt)
                        {
                            string txtLidar = outputDirVlp + "/" + to_string(lineCount) + ".txt";
                            std::ofstream fTxtLidar(txtLidar, std::ifstream::out);
                            fTxtLidar << fixed << std::setprecision(6);
                            int count = 0;
                            for (int nEle = 0; nEle < num_elements; nEle += 5)
                            {
								fTxtLidar << lidar_data_buffer[nEle] << "\t" << lidar_data_buffer[nEle + 1] << "\t"
									<< lidar_data_buffer[nEle + 2] << "\t" << lidar_data_buffer[nEle + 3] << "\t"
                                          << lidar_data_buffer[nEle + 4] << "\t"  << count % numBeam << endl;
                                count++;
                            }
                            fTxtLidar.close();
                        }
                        t_txt += t_2.toc();

                        totalScans.erase(totalScans.begin());
                        lineCount++;

                        if (lineCount % 1000 == 0)
                            cout << "Lines " << lineCount << "..." << endl;

                    } // export

                    preAzimuth = NAN;
                    currentScan.clear();
                }
            }
            preAzimuth = azimuth_cur;

            // 12 blocks in a datapackage, 32 channels in a block.
            // for vlp16 & hires, 1 block has two sequences (two measurements from each beam). for 32, 1 block has one sequence
            // in dual return, 2 succesive blocks are corresponds to same measurements.
            int sequence;
            if (vlpType == 33 || vlpType == 32)
            {
                if (returnType == 0 || returnType == 1) // strongest or last return
                    sequence = j;
                else if (returnType == 2)
                    sequence = int(j / 2);
            }
            else if (vlpType == 16 || vlpType == 17)
            {
                if (returnType == 0 || returnType == 1) // strongest or last return
                    sequence = 2 * j;
                else if (returnType == 2)
                    sequence = int(j / 2) * 2;
            }

            // starting system time for this block
            double blockSystemTime = dataPacketsystemTime + FiringTime * double(sequence) / 1000.0; // ms
            // gpsTime = tempGPSTime / 1000.0 + tempPara.UTCTimeOffset; // second, 1 micrometer resolution

            // load data from each block
            int totalSequence = 32 / numBeam; // 1 for 32 beam, 2 for 16 beam
            vector<LidarMeas> firingLidarMeas;
            vector<vector<LidarMeas>> temFirings(totalSequence, firingLidarMeas);
            for (int channelID = 0; channelID < 32; channelID++) // go through each channel
            {
                int sequenceAdditional = floor(double(channelID) / double(numBeam));
                int beamID = channelID % numBeam;
                // adjust azimuth
                double dAzimuth = azimuth_next - azimuth_cur; // 2 sequence, 55.296*2
                if (dAzimuth < 0)
                    dAzimuth += 360.0;
                double azimuth = azimuth_cur + (FiringTime * double(sequenceAdditional) + timeOffset[beamID]) * dAzimuth / (double(totalSequence) * FiringTime);
                azimuth -= azimuthOffset[beamID]; // if ant azimuth offset available

                // adjust time
                double gpsTime = blockSystemTime + (FiringTime * double(sequenceAdditional) + timeOffset[beamID]) / 1000.0;

                double range = pcap_data_all->dataPackets[i].blocks[blockID].channels[channelID].range;
                int intensity = pcap_data_all->dataPackets[i].blocks[blockID].channels[channelID].intensity;

                // if the range is not within boundary, continue
                int flag = 1;
                if (range < rangeStart || range > rangeEnd)
                    flag = 0;

                LidarMeas tempLidarMeas;
                tempLidarMeas.timetag = gpsTime;
                tempLidarMeas.range = range;
                tempLidarMeas.azimuth = azimuth;
                tempLidarMeas.omega = laserOmega[beamID];
                tempLidarMeas.intensity = intensity;
                tempLidarMeas.flag = flag;

                if (flag != 0)
                {
                    // rILu: point I to lidar unit
                    Vector3d r_i_Lu;
                    double azimuth_rad, omega_rad;
                    azimuth_rad = azimuth * M_PI / 180.0;
                    omega_rad = laserOmega[beamID] * M_PI / 180.0;
                    r_i_Lu << range * cos(omega_rad) * sin(azimuth_rad), range * cos(omega_rad) * cos(azimuth_rad), range * sin(omega_rad);
                    

                    double xluf = r_i_Lu(0);
					double yluf = r_i_Lu(1);
					double zluf = r_i_Lu(2);

					double alpha = atan2(xluf, yluf);
					double beta = atan2(zluf, sqrt(xluf*xluf + yluf*yluf));

					range = sqrt(xluf*xluf + yluf*yluf + zluf*zluf);

					double alphaDegrees = alpha * 180 / M_PI;
					double betaDegrees = beta * 180 / M_PI;

                    if (alphaDegrees < 0)
						alphaDegrees = 360.0 + alphaDegrees;

                	double beta_eff = (sensor_IOP[beamID].sBeta*beta) - sensor_IOP[beamID].delBeta;
                    double range_eff = (sensor_IOP[beamID].sRange*range) - sensor_IOP[beamID].delRange;
                    	//Laser unit coordinates
                    Vector3d riLu;
					if (alphaDegrees <= 180) {
						riLu(0) = range_eff*cos(beta_eff)*sin(sensor_IOP[beamID].sAlpha * (alphaDegrees*M_PI / 180) -sensor_IOP[beamID]. delAlpha);
						riLu(1) = range_eff*cos(beta_eff)*cos(sensor_IOP[beamID].sAlpha * (alphaDegrees*M_PI / 180) - sensor_IOP[beamID].delAlpha);
						riLu(2) = range_eff*sin(beta_eff);
					}
					else {
						riLu(0) = range_eff*cos(beta_eff)*sin(((sensor_IOP[beamID].sAlpha * (alphaDegrees)+(1 - sensor_IOP[beamID].sAlpha) * 360)*M_PI / 180) - sensor_IOP[beamID].delAlpha);
						riLu(1) = range_eff*cos(beta_eff)*cos(((sensor_IOP[beamID].sAlpha * (alphaDegrees)+(1 - sensor_IOP[beamID].sAlpha) * 360)*M_PI / 180) -sensor_IOP[beamID]. delAlpha);
						riLu(2) = range_eff*sin(beta_eff);
					}
                    tempLidarMeas.rILu = riLu;
                }

                temFirings[sequenceAdditional].push_back(tempLidarMeas);
            } // end of channel

            for (int nFiring = 0; nFiring < totalSequence; nFiring++)
                currentScan.push_back(temFirings[nFiring]);

        } // end of block
	    std::vector<PcapData::Block> temp;
		pcap_data_all->dataPackets[i].blocks.swap(temp);
    } // end of package

    if (!currentScan.empty())
    {
        totalScans.push_back(currentScan);
        preAzimuth = NAN;
        currentScan.clear();
    }

    cout << "Remaining" << totalScans.size() << endl;
    while (totalScans.size() > 1)
    {
        double tIni = totalScans[0][0][0].timetag;

        vector<float> lidar_data_buffer;
        int numFiring = totalScans[0].size();

        double tAbsolute = tIni + pcap_data_all->positionPackets[0].GPSTimeStamp;

        double temTimeDur = (totalScans[1][0][0].timetag - tIni);
        temTimeDur = temTimeDur > 150.0 ? SCAN_DURATION : temTimeDur;
  
        outTime << std::setprecision(5) << tAbsolute << "\t" << temTimeDur <<"\t" << lineCount << "\t" << numFiring * numBeam << endl;

        for (int nFiring = 0; nFiring < numFiring; nFiring++)
        {
            int firingID = nFiring;
            for (int nBeam = 0; nBeam < numBeam; nBeam++) // go through each beam
            {
                int beamID = orderedScanId[nBeam];
                double range = totalScans[0][firingID][beamID].range;
                double azimuth = totalScans[0][firingID][beamID].azimuth;
                double omega = totalScans[0][firingID][beamID].omega;
                double gpsTime = totalScans[0][firingID][beamID].timetag;
                int intensity = totalScans[0][firingID][beamID].intensity;

                Vector3d r_i_Lu = totalScans[0][firingID][beamID].rILu;

                lidar_data_buffer.push_back(float(r_i_Lu(0)));
                lidar_data_buffer.push_back(float(r_i_Lu(1)));
                lidar_data_buffer.push_back(float(r_i_Lu(2)));

                double tRatio = (gpsTime - tIni) / temTimeDur;
                // lidar_data_buffer.push_back(float(gpsTime));
                lidar_data_buffer.push_back(float(tRatio));
                lidar_data_buffer.push_back(float(intensity));
            }
        }

        int num_elements = lidar_data_buffer.size();

        string binLidar = outputDirVlp + "/" + to_string(lineCount) + ".bin";

        TicToc t_1;
        std::ofstream fBinLidar(binLidar, std::ifstream::out | std::ifstream::binary);
        fBinLidar.write((char *)&lidar_data_buffer[0], num_elements * sizeof(float));
        fBinLidar.close();
        t_bin += t_1.toc();

        TicToc t_2;
        if (flagTxt)
        {
            string txtLidar = outputDirVlp + "/" + to_string(lineCount) + ".txt";
            std::ofstream fTxtLidar(txtLidar, std::ifstream::out);
            fTxtLidar << fixed << std::setprecision(6);
            int count = 0;
            // for (int nEle = 0; nEle < num_elements; nEle += 4)
            // {
            //     fTxtLidar << lidar_data_buffer[nEle] << "\t" << lidar_data_buffer[nEle + 1] << "\t"
            //               << lidar_data_buffer[nEle + 2] << "\t" << lidar_data_buffer[nEle + 3] << "\t"
            //               << count % numBeam << endl;
            //     count++;
            // }
            for (int nEle = 0; nEle < num_elements; nEle += 5)
            {
                fTxtLidar << lidar_data_buffer[nEle] << "\t" << lidar_data_buffer[nEle + 1] << "\t"
                          << lidar_data_buffer[nEle + 2] << "\t" << lidar_data_buffer[nEle + 3] << "\t"
                          << lidar_data_buffer[nEle + 4] << "\t"<< count % numBeam << endl;
                count++;
            }
            fTxtLidar.close();
        }
        t_txt += t_2.toc();

        totalScans.erase(totalScans.begin());
        lineCount++;

    } // export

    cout << "Number of Scan Lines: " << lineCount << endl;
    cout << "Time duration for exporting file: binary - " << t_bin << "; txt - " << t_txt << " ms" << endl;
}