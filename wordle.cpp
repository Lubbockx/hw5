#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void Helper(
  // built words
  std::string& curr,
  //letters not yet placed
  std::string remainfloating,
  //original string
  const std::string& pattern,
  const std::set<std::string>& dict,
  //current position in pattern
  size_t curridx,
  std::std<std::string>& results


)

// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    std::set<std::string> results;
    std::string curr;
    Helper(curr, floating, in, dict, 0, results);
    return results;
}

// Define any helper functions here

void Helper(
   std::string& curr;
  std::string remainfloating;
  const std::string& pattern;
  const std::set<std::string>& dict
  size_t curridx;
  std::std<std::string>& results;
)
{
  size_t n = curr.size();

  size_t slots = 0;

  for(int i = idx; i < n; ++i)
  {
    if(curr[i] == '-')
    {
      slots++;
    }
  }

  //retrurn if remaining slots fewer than floating letters
  if(static_cast<int>(remainfloating.size()) > slots)
  {
    return;
  }


  //build the word if length = n
  if(idx == n)
  {
    if(remainfloating.empty() && dict.find(curr) != dict.end())
    {
      results.insert(curr);
    }
    return;
  }

  char charidx = pattern[idx];

  if(charidx != '-')
  {
    Helper(curr, remainfloating, pattern, dict, curridx + 1, results);
  }
  else{
    for(char cha = 'a'; cha <= 'z'; ++cha)
    {
      curr.push_back(cha);

      std::string newfloating = remainfloating;

      //use a copy of a letter if it's one of the required one
      for(size_t i = 0; i < newfloating.size(); ++i)
      {
        if(newfloating[i] == cha)
        {
          newfloating.erase(i, 1);
          break;
        }
      }
      Helper(curr, newfloating, pattern, dict, charidx + 1, results);
      curr.pop_back();
    }
  }

}
