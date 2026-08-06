#ifndef CHICKEN_H
#define CHICKEN_H

#include "animal.h"

class chicken : public animal{
public:
  chicken();
  chicken(const std::string& color,const time_t& life);
  virtual void print() const override;
  virtual animal* bornAnimalKid(const std::string& kidColor,const time_t& life) override;
  virtual animal* bornAnimalKid() override;

private:
  uint16_t m_wing;
  static uint16_t chickenCnt;
};

#endif
