#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;

// a constant that can be used to indicate an INVALID 
// worker ID if that is useful to your implementation.
// Feel free to not use or delete.
static const Worker_T INVALID_ID = (unsigned int)-1;


// Add prototypes for any helper functions here
bool Helper(
  const AvailabilityMatrix& avail,
  size_t maxShifts,
  size_t dailyNeed,
  //current slot in the day
  size_t slotidx,
  //current day 
  size_t day,
  //shifts used per worker
  std::vector<size_t>& usedshift,
  DailySchedule& sched
)

// Add your implementation of schedule() and other helper functions here

bool Helper(
  const AvailabilityMatrix& avail,
  size_t maxShifts,
  size_t dailyNeed,
  size_t slotidx,
  size_t day,
  std::vector<size_t>& usedshift,
  DailySchedule& sched
)
{
  size_t n = avail.size();
  size_t k = avail[0].size();
  size_t totalslots = n * dailyNeed;

  //complete if filled all days 
  if(day == n)
  {
    return true;
  }

  //next day if all slots for this day are complete
  if(slotidx == dailyNeed)
  {
    return(avail, maxShifts, dailyNeed, 0, day + 1, usedshift, sched);
  }

  day = slotidx / dailyNeed;

  for(size_t w = 0; w < k; w++)
  {
    //check if available 
    if(!avail[day][w])
    {
      continue;
    }

    //check remaining shifts
    if(usedshift[w] >= maxShifts)
    {
      continue;
    }

    bool used = false;

    //check work is not already assigned for the day
    for(size_t i = 0; i < slotidx; ++i)
    {
      if(sched[day][i] == w)
      {
        used = false;
        break;
      }
    }
    
    if (used){
      continue;
    }

    //assign worker to the slot
    sched[day].push_back(w);
    usedshift[w]++;

    //recursive
    if(Helper(avail, maxShifts, dailyNeed, slotidx + 1, day, usedshift, sched))
    {
      return true;
    }

    //backtrack
    sched[day].pop_back();
    usedshift[w]--;
  }
  //backtrack if no worker fit
  return false;
}

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U){
        return false;
    }
    sched.clear();
    // Add your code below

    size_t numDay = avail.size();
    size_t numWorker = avail[0].size();
    // assign the size
    sched.assign(numDay, std::vector<Worker_T>(INVALID_ID));
    //list to track shifts
    std::vector<size_t> usedshift(numWorker, 0);

    //recursive
    return Helper(avail, maxShifts, dailyNeed, slotidx, day, usedshift, sched);

}

