#include "chicken.h"

uint16_t chicken::chickenCnt = 0;

chicken::chicken():animal(),m_wing(0){}
chicken::chicken(const std::string& color,const time_t& life)
  :animal(2,2,color,"chicken"+std::to_string(chickenCnt),life),m_wing(2){++chickenCnt;}
void chicken::print() const  {
  std::cout<<getName()<<": "
           <<"The leg num is:"
           <<getLeg()
           <<" The eye num is:"
           <<getEye()
           <<" The color is:"
           <<getColor()
           <<" The wing num is:"
           <<m_wing
           <<" The life is:"
           <<getLife()
           <<" The age is:"
           <<getLifeTime()
           <<std::endl;
}

animal* chicken::bornAnimalKid(const std::string& kidColor,const time_t& life)  {
  animal* kid = new chicken(kidColor,life);
  addKid(kid);
  std::cout<<this->getColor()<<" "
           <<this->getName()<<"gave birth to "
           <<kid->getColor()<<" "
           <<kid->getName()<<std::endl;
  return kid;
}

animal* chicken::bornAnimalKid()  {
  return bornAnimalKid(getColor(),getLife());
}


