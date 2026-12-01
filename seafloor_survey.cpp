/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

using namespace std;

void SeafloorSurvey::recordDebris(Location location)
{
  int robot = location.robot;
  int seg = location.segment;

  // make a list for the robot if it dosent have one yet
  if (debrisMap.count(robot) == 0)
  {
    vector<int> newList;
    debrisMap[robot] = newList;
  }

  // check its not already in there
  bool alreadyInList = false;
  if (debrisMap[robot].size() > 0)
  {
    if (debrisMap[robot][debrisMap[robot].size() - 1] == seg)
    {
      alreadyInList = true;
    }
  }

  if (alreadyInList == false)
  {
    debrisMap[robot].push_back(seg);
  }
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int total = 0;

  int robot = location.robot;
  int seg = location.segment;

  // ---- the robot itself ----
  if (debrisMap.count(robot) > 0)
  {
    const vector<int> &theList = debrisMap.at(robot);
    int i = theList.size() - 1;
    // start from the end bc the newest debris is closest
    while (i >= 0)
    {
      if (theList[i] < seg - 500)
      {
        break; // everything else is too far back
      }
      if (theList[i] <= seg + 500)
      {
        total = total + 1;
      }
      i = i - 1;
    }
  }

  if (number_of_robots < 2)
  {
    return total;
  }

  // ---- left robot ----
  int left_robot;
  if (robot == 0)
  {
    left_robot = number_of_robots - 1; // wrap around bc its a circle
  }
  else
  {
    left_robot = robot - 1;
  }

  if (debrisMap.count(left_robot) > 0)
  {
    const vector<int> &theList = debrisMap.at(left_robot);
    int i = theList.size() - 1;
    while (i >= 0)
    {
      if (theList[i] < seg - 500)
      {
        break;
      }
      if (theList[i] <= seg + 500)
      {
        total = total + 1;
      }
      i = i - 1;
    }
  }

  // ---- right robot ----
  int right_robot;
  if (robot == number_of_robots - 1)
  {
    right_robot = 0;
  }
  else
  {
    right_robot = robot + 1;
  }

  // if theres only 2 robots left and right are the same one so skip it
  if (right_robot == left_robot)
  {
    return total;
  }

  if (debrisMap.count(right_robot) > 0)
  {
    const vector<int> &theList = debrisMap.at(right_robot);
    int i = theList.size() - 1;
    while (i >= 0)
    {
      if (theList[i] < seg - 500)
      {
        break;
      }
      if (theList[i] <= seg + 500)
      {
        total = total + 1;
      }
      i = i - 1;
    }
  }

  return total;
}