#include "dog.h"

uint16_t dog::dogCnt = 0;

dog::dog():animal(){}
dog::dog(const std::string& color,const time_t& life)
  :animal(4,2,color,"dog"+std::to_string(dogCnt),life){++dogCnt;}

void dog::print() const  {
  std::cout<<getName()<<": "
           <<"The leg num is:"
           <<getLeg()
           <<" The eye num is:"
           <<getEye()
           <<" The color is:"
           <<getColor()
           <<" The life is:"
           <<getLife()
           <<" The age is:"
           <<getLifeTime()
           <<std::endl;
}

animal* dog::bornAnimalKid(const std::string& kidColor,const time_t& life)  {
  animal* kid = new dog(kidColor,life);
  addKid(kid);
  std::cout<<this->getColor()<<" "
           <<this->getName()<<" gave birth to "
           <<kid->getColor()<<" "
           <<kid->getName()<<std::endl;
  return kid;
}

animal* dog::bornAnimalKid()  {
  return new dog(getColor(),getLife());
}


