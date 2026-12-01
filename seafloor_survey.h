/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>
#include <map>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  int number_of_robots = 0; // have to set this in search.cpp before using

private:
  //std::vector<Location> debrisLocations; // old way, was too slow

  // robot number -> all the segments that robot found debris at
  std::map<int, std::vector<int>> debrisMap;
};