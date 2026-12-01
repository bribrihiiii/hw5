/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <iostream>

using namespace std;

bool DEBUG = false; // turn on to print stuff

Search::Search(Mothership &mothership)
    : mothership(mothership)
{
}

SearchResult Search::findShipwreck()
{
  int numRobots = mothership.getRobotCount();
  seafloorSurvey.number_of_robots = numRobots;

  // ---------- STEP 1: figure out where the abysses are ----------
  // every robot starts out being able to go the whole tether
  for (int i = 0; i < numRobots; i++)
  {
    maxSegment.push_back(TETHER_LENGTH);
  }

  const vector<Location> &abysses = mothership.getAbysses();
  for (int i = 0; i < (int)abysses.size(); i++)
  {
    int r = abysses[i].robot;
    int s = abysses[i].segment;
    if (r >= 0 && r < numRobots)
    {
      // stop one before the abyss. also if theres 2 abysses use the closer one
      if (s - 1 < maxSegment[r])
      {
        maxSegment[r] = s - 1;
      }
    }
  }

  // ---------- STEP 2: put all the robots in the priority queue ----------
  for (int i = 0; i < numRobots; i++)
  {
    if (mothership.getRobotPosition(i) < maxSegment[i])
    {
      RobotInfo info;
      info.signal = 0;
      info.position = mothership.getRobotPosition(i);
      info.robotNum = i;
      pq.push(info);
    }
  }

  /* OLD WAY (round robin) - worked but was really slow
  for (int r = 0; r < numRobots; r++) {
    mothership.switchToRobot(r);
    mothership.driveActiveRobot(100);
  }
  */

  // ---------- STEP 3: actually search ----------
  while (!pq.empty())
  {
    RobotInfo current = pq.top();
    pq.pop();

    int robot = current.robotNum;

    // the queue might have old info in it bc i cant change stuff thats already
    // in a priority queue. so if the info doesnt match anymore just skip it
    // (a newer one should be in there somewhere)
    if (current.position != mothership.getRobotPosition(robot))
    {
      continue;
    }
    Location tempLoc;
    tempLoc.robot = robot;
    tempLoc.segment = mothership.getRobotPosition(robot);
    int signalNow = seafloorSurvey.getSignalStrength(tempLoc);
    if (signalNow != current.signal)
    {
      continue;
    }

    if (mothership.getRobotPosition(robot) >= maxSegment[robot])
    {
      continue; // this robot is done
    }

    if (mothership.getActiveRobot() != robot)
    {
      mothership.switchToRobot(robot);
    }

    if (DEBUG == true)
    {
      cout << "using robot " << robot << " signal " << current.signal << endl;
    }

    int drives = 0;
    bool keepGoing = true;
    while (keepGoing == true)
    {
      int pos = mothership.getRobotPosition(robot);
      int howMuchLeft = maxSegment[robot] - pos;
      if (howMuchLeft <= 0)
      {
        break;
      }

      int amount = 100;
      if (howMuchLeft < 100)
      {
        amount = howMuchLeft;
      }

      DriveResult result = mothership.driveActiveRobot(amount);
      drives++;

      if (result.reason == DriveStopReason::ShipwreckFound)
      {
        if (DEBUG == true)
        {
          cout << "FOUND IT!!! robot " << robot << endl;
        }
        SearchResult found;
        found.isFound = true;
        found.location.robot = robot;
        found.location.segment = mothership.getRobotPosition(robot);
        return found;
      }

      if (result.reason == DriveStopReason::DebrisFound)
      {
        Location debrisLoc;
        debrisLoc.robot = robot;
        debrisLoc.segment = mothership.getRobotPosition(robot);
        seafloorSurvey.recordDebris(debrisLoc);

        // the robots next to this one have a different signal now
        // so put them in the queue again with the new signal
        int leftOne = robot - 1;
        if (leftOne < 0)
        {
          leftOne = numRobots - 1;
        }
        int rightOne = robot + 1;
        if (rightOne >= numRobots)
        {
          rightOne = 0;
        }

        if (leftOne != robot && mothership.getRobotPosition(leftOne) < maxSegment[leftOne])
        {
          Location l;
          l.robot = leftOne;
          l.segment = mothership.getRobotPosition(leftOne);
          RobotInfo leftInfo;
          leftInfo.signal = seafloorSurvey.getSignalStrength(l);
          leftInfo.position = mothership.getRobotPosition(leftOne);
          leftInfo.robotNum = leftOne;
          pq.push(leftInfo);
        }
        if (rightOne != robot && rightOne != leftOne && mothership.getRobotPosition(rightOne) < maxSegment[rightOne])
        {
          Location l2;
          l2.robot = rightOne;
          l2.segment = mothership.getRobotPosition(rightOne);
          RobotInfo rightInfo;
          rightInfo.signal = seafloorSurvey.getSignalStrength(l2);
          rightInfo.position = mothership.getRobotPosition(rightOne);
          rightInfo.robotNum = rightOne;
          pq.push(rightInfo);
        }
      }

      // should i keep driving this robot or switch?
      // switching is 200 ticks so always do at least 4 drives first
      if (drives < 4)
      {
        keepGoing = true;
      }
      else if (pq.empty())
      {
        keepGoing = true; // nobody else left lol
      }
      else
      {
        Location me;
        me.robot = robot;
        me.segment = mothership.getRobotPosition(robot);
        int mySignal = seafloorSurvey.getSignalStrength(me);
        // keep going if theres debris around here and nobody else is better
        if (mySignal > 0 && mySignal >= pq.top().signal)
        {
          keepGoing = true;
        }
        else
        {
          keepGoing = false;
        }
      }
    }

    // put the robot back in with its new position + signal (if its not done)
    if (mothership.getRobotPosition(robot) < maxSegment[robot])
    {
      Location loc;
      loc.robot = robot;
      loc.segment = mothership.getRobotPosition(robot);
      RobotInfo putBack;
      putBack.signal = seafloorSurvey.getSignalStrength(loc);
      putBack.position = mothership.getRobotPosition(robot);
      putBack.robotNum = robot;
      pq.push(putBack);
    }
  }

  // didnt find it :(
  SearchResult notFound;
  notFound.isFound = false;
  notFound.location = Location{};
  return notFound;
}