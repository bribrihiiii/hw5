/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  int number_of_robots = 0; // have to set this in search.cpp before using

private:
  //std::vector<Location> debrisLocations; // old way, was too slow
  //std::map<int, std::vector<int>> debrisMap; // 2nd try, also kinda slow

  // debrisList[robot] = all the segments that robot found debris at (in order)
  std::vector<std::vector<int>> debrisList;

  int countOneRobot(int robot, int seg) const;
};