#include "animal.h"
std::vector<animal*> all_top_animal;
std::default_random_engine engine(time(0));
std::uniform_real_distribution<double> dist(0.0,1.0);
std::uniform_int_distribution<int> lifeDist(30,80);
std::uniform_int_distribution<int> colorDist(0,4);
const std::vector<std::string> colorTable = {"black","white","blue","gray","brown"};

std::string getRandomColor(){
  return colorTable[colorDist(engine)];
}

animal::animal()
  :m_leg(0),m_eye(0),m_color("unknown"),m_name("unknown"),m_birthTime(time(nullptr)),m_life(80),m_lastBornTime(0),m_mother(nullptr){}
animal::animal(const uint16_t& nleg,const uint16_t& neye,const std::string& color,const std::string& name,const time_t& life)
  :m_leg(nleg),m_eye(neye),m_color(color),m_name(name),m_birthTime(time(nullptr)),m_life(life),m_lastBornTime(0),m_mother(nullptr){}
void animal::print()const{
  std::cout<<m_name<<": "
           <<"The leg num is:"
           <<m_leg
           <<" The eye num is:"
           <<m_eye
           <<" The color is:"
           <<m_color
           <<" The life is:"
           <<m_life
           <<" The age is:"
           <<getLifeTime()
           <<std::endl;
}
void animal::printFamily(const std::string& indent) const {
  std::cout<<indent<<getName()<<"("<<getColor()<<")"<<std::endl;
  std::string addIndent = indent + "    ";
  for(size_t i = 0;i < getKidNum();++i){
    animal* kid = getKidPtr(i);
    kid->printFamily(addIndent);
  }
}
uint16_t animal::getLeg() const {return m_leg;}
uint16_t animal::getEye() const {return m_eye;}
std::string animal::getColor() const {return m_color;}
std::string animal::getName() const {return m_name;}
time_t animal::getLife() const {return m_life;}
time_t animal::getBirthTime() const {return m_birthTime;}
time_t animal::getLastBornTime() const {
  if(m_lastBornTime <= m_birthTime){
    return -1;
  }
  return m_lastBornTime - m_birthTime;
}
animal* animal::bornAnimalKid(){
  std::cout<<"The base class can not reproduce!"<<std::endl;
  return nullptr;
}
animal* animal::bornAnimalKid(const std::string&,const time_t&){
  std::cout<<"The base class can not reproduce!"<<std::endl;
  return nullptr;
}

void animal::addKid(animal* kid){
  if(kid != nullptr){
    kid->m_mother = this;
    m_kid.push_back(kid);
  }
} 

void animal::removeKid(animal* kid){
  for(auto it = m_kid.begin(); it != m_kid.end(); ++it){
    if(*it == kid){
      m_kid.erase(it);
      return;
    }
  }
}

size_t animal::getKidNum() const {
  return m_kid.size();
}

animal* animal::getKidPtr(size_t idx) const {
  if(idx < m_kid.size()){
    return m_kid[idx];
  }
  else return nullptr;
}

animal* animal::getMother() const {
  return m_mother;
}

time_t animal::getLifeTime() const {
    return time(nullptr)-m_birthTime;
}

bool animal::isDied() const {
  return getLifeTime() >= m_life;
}
  
bool animal::isCanBorn() const{
  if(getLifeTime() < 20 || getLifeTime() > 30){
    return false;
  }
  time_t now = time(nullptr);
  if((now - m_lastBornTime) < 2){
    return false;
  }
  return true;
} 

animal* animal::tryBornKid(){
  if(!isCanBorn()){
    std::cout<<getName()<<" age is:"<<getLifeTime()<<"  last born time is:"<<getLastBornTime()
             <<"  cannot born kid!"<<std::endl;
    return nullptr;
  }
  animal* kid = bornAnimalKid(getRandomColor(),lifeDist(engine));
  if(kid != nullptr){
    m_lastBornTime = time(nullptr);
  }
  kid->print();
  return kid;
}

void animal::addTopAnimal(animal* topAnimal){
  if(topAnimal != nullptr && topAnimal->m_mother == nullptr){
    for(auto ptr: all_top_animal){
      if(ptr == topAnimal) return;
    }
    all_top_animal.push_back(topAnimal);
  }
}

void animal::removeTopAnimal(animal* topAnimal){
  for(auto ptr = all_top_animal.begin();ptr != all_top_animal.end();++ptr){
    if(*ptr == topAnimal){
      all_top_animal.erase(ptr);
      return;
    }
  }
}

void animal::setMotherPtr(animal* mom){
  animal* oldMom = m_mother;
  m_mother = mom;
  if(oldMom == nullptr && m_mother != nullptr){
    animal::removeTopAnimal(this);
  }
  else if(oldMom != nullptr && m_mother == nullptr){
    animal::addTopAnimal(this);
  }
}
 
void animal::setBirthTime(time_t t){
  m_birthTime = t;
}

animal::~animal(){
  animal::removeTopAnimal(this);
  if(m_mother != nullptr){
    m_mother->removeKid(this);
    m_mother = nullptr;
  }

  std::cout<<m_name<<" died!"<<std::endl;
  for(animal* kid : m_kid){
    kid->m_mother = nullptr;
    if(kid->getLifeTime() < 5){
      std::cout<<kid->getName()<<" age is: "<<kid->getLifeTime()<<" too young!"<<std::endl;
      delete kid;
    }
    else {
      std::cout<<kid->getName()<<" survive ,but lose mother"<<std::endl;
      animal::addTopAnimal(kid);
    }
  }
}
