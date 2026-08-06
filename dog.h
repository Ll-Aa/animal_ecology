#ifndef DOG_H
#define DOG_H

#include "animal.h"

class dog : public animal{
public:
  dog();
  dog(const std::string& color,const time_t& life);
  virtual void print() const override;
  virtual animal* bornAnimalKid(const std::string& color,const time_t& life) override;
  virtual animal* bornAnimalKid() override;

private:
  static uint16_t dogCnt;
};

#endif
