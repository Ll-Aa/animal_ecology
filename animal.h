#ifndef ANIMAL_H
#define ANIMAL_H

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <random>
#include <cstdint>

class animal;

extern std::vector<animal*> all_top_animal;
extern std::default_random_engine engine;
extern std::uniform_real_distribution<double> dist;
extern std::uniform_int_distribution<int> lifeDist;
extern std::uniform_int_distribution<int> colorDist;
extern const std::vector<std::string> colorTable;

std::string getRandomColor();
animal* createRandomAnimal(const std::string& color,const time_t& life);

class animal{
public:
  animal();
  animal(const uint16_t& nleg,const uint16_t& neye,const std::string& color,const std::string& name,const time_t& life);
  virtual void print() const;
  void printFamily(const std::string& indent) const;
  uint16_t getLeg() const;
  uint16_t getEye() const;
  std::string getColor() const;
  std::string getName() const;
  time_t getLife() const;
  time_t getBirthTime() const;
  time_t getLastBornTime() const;
  time_t getLifeTime() const;
  size_t getKidNum() const;
  animal* getKidPtr(size_t idx) const;
  animal* getMother() const;
  virtual animal* bornAnimalKid();
  virtual animal* bornAnimalKid(const std::string& kidColor,const time_t& life);
  void addKid(animal* kid);
  void removeKid(animal* kid);
  bool isDied() const;
  bool isCanBorn() const;
  animal* tryBornKid();
  static void addTopAnimal(animal* topAnimal);
  static void removeTopAnimal(animal* topAnimal);
  void setMotherPtr(animal* mom);
  void setBirthTime(time_t t);
  virtual ~animal();

private:
  uint16_t m_leg;
  uint16_t m_eye;
  std::string m_color;
  std::string m_name;
  time_t m_birthTime;
  time_t m_life;
  time_t m_lastBornTime;
  std::vector<animal*> m_kid;
  animal* m_mother;

};

#endif
