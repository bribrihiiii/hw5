/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <iostream>

using namespace std;

bool DEBUG = false; // turn on to print stuff

// every 1 debris near a robot lets it get this many segments ahead of the others
int DEBRIS_BONUS = 2000;

// only switch robots if someone else is better by more than this much
// (bc switching costs 200 ticks so i dont want to switch all the time)
int SWITCH_EXTRA = 2500;

Search::Search(Mothership &mothership)
    : mothership(mothership)
{
}

SearchResult Search::findShipwreck()
{
  int numRobots = mothership.getRobotCount();
  seafloorSurvey.number_of_robots = numRobots;


  // every robot starts out being able to go the whole tether
  for (int i = 0; i < numRobots; i++)
  {
    maxSegment.push_back(TETHER_LENGTH);
    robotVersion.push_back(0);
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

  for (int i = 0; i < numRobots; i++)
  {
    if (mothership.getRobotPosition(i) < maxSegment[i])
    {
      RobotInfo info;
      info.score = mothership.getRobotPosition(i); // no debris yet so score is just the position
      info.robotNum = i;
      info.version = 0;
      pq.push(info);
    }
  }

  /* OLD WAY (round robin) - worked but was really slow
  for (int r = 0; r < numRobots; r++) {
    mothership.switchToRobot(r);
    mothership.driveActiveRobot(100);
  }
  */

  /* 2nd try - sorted by signal first. this was BAD bc robots would follow a
     little trail of debris forever and go way too far. now the score is
     position minus a bonus for debris so they can only get a little ahead */


  while (!pq.empty())
  {
    RobotInfo current = pq.top();
    pq.pop();

    int robot = current.robotNum;


    if (current.version != robotVersion[robot])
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
      cout << "using robot " << robot << " score " << current.score << endl;
    }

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
        // so put them in the queue again with a new score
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
          int leftSignal = seafloorSurvey.getSignalStrength(l);
          robotVersion[leftOne] = robotVersion[leftOne] + 1;
          RobotInfo leftInfo;
          leftInfo.score = (long long)mothership.getRobotPosition(leftOne) - (long long)DEBRIS_BONUS * leftSignal;
          leftInfo.robotNum = leftOne;
          leftInfo.version = robotVersion[leftOne];
          pq.push(leftInfo);
        }
        if (rightOne != robot && rightOne != leftOne && mothership.getRobotPosition(rightOne) < maxSegment[rightOne])
        {
          Location l2;
          l2.robot = rightOne;
          l2.segment = mothership.getRobotPosition(rightOne);
          int rightSignal = seafloorSurvey.getSignalStrength(l2);
          robotVersion[rightOne] = robotVersion[rightOne] + 1;
          RobotInfo rightInfo;
          rightInfo.score = (long long)mothership.getRobotPosition(rightOne) - (long long)DEBRIS_BONUS * rightSignal;
          rightInfo.robotNum = rightOne;
          rightInfo.version = robotVersion[rightOne];
          pq.push(rightInfo);
        }
      }

      // get rid of old stuff on top of the queue so i can see who's really next
      while (!pq.empty() && pq.top().version != robotVersion[pq.top().robotNum])
      {
        pq.pop();
      }

  
      if (pq.empty())
      {
        keepGoing = true; 
      }
      else
      {
        Location me;
        me.robot = robot;
        me.segment = mothership.getRobotPosition(robot);
        int mySignal = seafloorSurvey.getSignalStrength(me);
        long long myScore = (long long)mothership.getRobotPosition(robot) - (long long)DEBRIS_BONUS * mySignal;
        long long bestOtherScore = pq.top().score;

        // keep going unless somebody else is a lot better than me
        if (myScore <= bestOtherScore + SWITCH_EXTRA)
        {
          keepGoing = true;
        }
        else
        {
          keepGoing = false;
        }
      }
    }

    // put the robot back in with its new score (if its not done)
    if (mothership.getRobotPosition(robot) < maxSegment[robot])
    {
      Location loc;
      loc.robot = robot;
      loc.segment = mothership.getRobotPosition(robot);
      int sig = seafloorSurvey.getSignalStrength(loc);
      robotVersion[robot] = robotVersion[robot] + 1;
      RobotInfo putBack;
      putBack.score = (long long)mothership.getRobotPosition(robot) - (long long)DEBRIS_BONUS * sig;
      putBack.robotNum = robot;
      putBack.version = robotVersion[robot];
      pq.push(putBack);
    }
  }

  // didnt find it 
  SearchResult notFound;
  notFound.isFound = false;
  notFound.location = Location{};
  return notFound;
}