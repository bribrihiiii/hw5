/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <vector>
#include <queue>

#include "mothership.h"
#include "seafloor_survey.h"

struct RobotInfo
{
  long long score; 
  int robotNum;
  int version;     // to tell if this is old info
};

// for the priority queue. took me forever to get this right
// (if it returns true then a goes BELOW b in the queue)
// i want the SMALLEST score on top
struct CompareRobots
{
  bool operator()(const RobotInfo &a, const RobotInfo &b) const
  {
    if (a.score > b.score)
    {
      return true;
    }
    if (a.score < b.score)
    {
      return false;
    }
    if (a.robotNum > b.robotNum)
    {
      return true;
    }
    return false;
  }
};

class Search
{
public:
  explicit Search(Mothership &mothership); 

  SearchResult findShipwreck(); 

private:
  Mothership &mothership; 

  SeafloorSurvey seafloorSurvey; 

  std::vector<int> maxSegment;     // how far each robot can go before the abyss
  std::vector<int> robotVersion;   // goes up by 1 every time i put the robot in the queue
  std::priority_queue<RobotInfo, std::vector<RobotInfo>, CompareRobots> pq;

  // int robotsExplored = 0; // dont need this anymore
};