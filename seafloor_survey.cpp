/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

using namespace std;

void SeafloorSurvey::recordDebris(Location location)
{
  int robot = location.robot;
  int seg = location.segment;

  // make the big list if it isnt made yet
  if ((int)debrisList.size() < number_of_robots)
  {
    debrisList.resize(number_of_robots);
  }
  if (robot < 0 || robot >= (int)debrisList.size())
  {
    return; // shouldnt happen
  }

  // check its not already in there
  bool alreadyInList = false;
  if (debrisList[robot].size() > 0)
  {
    if (debrisList[robot][debrisList[robot].size() - 1] == seg)
    {
      alreadyInList = true;
    }
  }

  if (alreadyInList == false)
  {
    debrisList[robot].push_back(seg);
  }
}

// counts how much debris one robot found between seg-500 and seg+500
int SeafloorSurvey::countOneRobot(int robot, int seg) const
{
  if (robot < 0 || robot >= (int)debrisList.size())
  {
    return 0;
  }
  if (debrisList[robot].size() == 0)
  {
    return 0;
  }

  const vector<int> &theList = debrisList[robot];

  // the list is already sorted bc robots only go forward so i can use
  // lower_bound and upper_bound (found these on cppreference, they do binary search)
  // before i was looping through the whole list and it was super slow
  auto startOfRange = lower_bound(theList.begin(), theList.end(), seg - 500);
  auto endOfRange = upper_bound(theList.begin(), theList.end(), seg + 500);

  int howMany = endOfRange - startOfRange;
  return howMany;
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  int total = 0;

  int robot = location.robot;
  int seg = location.segment;

  total = total + countOneRobot(robot, seg);

  if (number_of_robots < 2)
  {
    return total;
  }


  int left_robot;
  if (robot == 0)
  {
    left_robot = number_of_robots - 1; // wrap around bc its a circle
  }
  else
  {
    left_robot = robot - 1;
  }
  total = total + countOneRobot(left_robot, seg);


  int right_robot;
  if (robot == number_of_robots - 1)
  {
    right_robot = 0;
  }
  else
  {
    right_robot = robot + 1;
  }

  // if theres only 2 robots left and right are the same one so dont count it twice
  if (right_robot != left_robot)
  {
    total = total + countOneRobot(right_robot, seg);
  }

  return total;
}