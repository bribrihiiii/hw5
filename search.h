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
  int signal;
  int position;
  int robotNum;
};

// for the priority queue. took me forever to get this right
// (if it returns true then a goes BELOW b in the queue)
struct CompareRobots
{
  bool operator()(const RobotInfo &a, const RobotInfo &b) const
  {
    if (a.signal < b.signal)
    {
      return true;
    }
    if (a.signal > b.signal)
    {
      return false;
    }
    // same signal so whoever went less far goes first
    if (a.position > b.position)
    {
      return true;
    }
    if (a.position < b.position)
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
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL

  std::vector<int> maxSegment; // how far each robot can go before the abyss
  std::priority_queue<RobotInfo, std::vector<RobotInfo>, CompareRobots> pq;

  // int robotsExplored = 0; // dont need this anymore
};