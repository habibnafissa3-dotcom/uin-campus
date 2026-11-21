#include <cassert>
#include <cmath>
#include "uincampus/calculs.hpp"
int main(){
 assert(std::abs(uin::somme({12.0,16.0})-28.0)<1e-9);
 assert(std::abs(uin::moyenne({12.0,16.0})-14.0)<1e-9);
 assert(std::abs(uin::moyenne({10.0,20.0},{1.0,3.0})-17.5)<1e-9);
 assert(uin::compterValidees({12.0,9.0,16.0})==2);
 assert(std::abs(uin::arrondir(14.567)-14.57)<1e-9);
 return 0;
}
