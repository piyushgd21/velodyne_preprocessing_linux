#pragma once

#include <cmath>
//#include <pcl/point_types.h>
//#include <pcl-1.10/pcl/point_types.h>
#include <Eigen/Core>
#include <Eigen/Dense>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <pcl/point_types.h>

typedef pcl::PointXYZI PointType;
#define MAXWIDTH 255

inline double rad2deg(double radians)
{
  return radians * 180.0 / M_PI;
}

inline double deg2rad(double degrees)
{
  return degrees * M_PI / 180.0;
}

struct SensorCalibrationInput
{
  // Sensor specific parameters
  double sAlpha;
  double delAlpha;
  double sBeta;
  double delBeta;
  double sRange;
  double delRange;
};




	struct LiDARUnitCalibration
	{
	  std::string sensorID;
		int sensorLaserCount; 
		int calibrationModel;//0 = common laser parameters, 1 = individual laser parameters
		std::string referenceUnitID;
		int hiResFlag = 0;
		Eigen::Matrix3d RLuLup;
		
		double X0;
		double Y0;
		double Z0;
		double omega;
		double phi;
		double kappa;
		
		std::vector<SensorCalibrationInput> laserParameters;
	};
