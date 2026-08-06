#include <unistd.h>
#include "animal.h"
#include "chicken.h"
#include "dog.h"

animal* createRandomAnimal(const std::string& color,const time_t& life){
  double randomNum = dist(engine);
  if(randomNum < 0.25){
    std::cout<<"The random num is:"<<randomNum<<" chicken born!"<<std::endl;
    return new chicken(color,life);
  }
  else{
    std::cout<<"The random num is:"<<randomNum<<" dog born!"<<std::endl;
    return new dog(color,life);
  } 
}

int main(){
  std::cout<<"===============================test create random animal=========================="<<std::endl;
  animal* randomAnimal = createRandomAnimal("black",80);
  randomAnimal->setBirthTime(time(nullptr) - 22);
  randomAnimal->print();
  animal::addTopAnimal(randomAnimal);
  std::cout<<std::endl;
  std::cout<<"=================================test mother born================================="<<std::endl;
  animal* kid1 = randomAnimal->tryBornKid();
  if(kid1) kid1->print();
  animal* kid_fail = randomAnimal->tryBornKid();
  if(kid_fail) kid_fail->print();
  sleep(3);
  animal* kid2 = randomAnimal->tryBornKid();
  if(kid2) kid2->print();
  std::cout<<std::endl;
  std::cout<<"=================================test kid born===================================="<<std::endl;
  if(kid1) kid1->setBirthTime(time(nullptr) - 20);
  animal* kid3 = kid1->tryBornKid();
  if(kid3) kid3->print();
  animal* kid4 = kid2->tryBornKid();
  if(kid4) kid4->print();
  std::cout<<std::endl;
  std::cout<<"================================print family member==============================="<<std::endl;
  randomAnimal->printFamily(" ");
  std::cout<<"===================================tset delete===================================="<<std::endl;
  for(auto p : all_top_animal){
    p->print();
  }
  delete randomAnimal;
  for(auto p : all_top_animal){
    p->print();
  }
  while(!all_top_animal.empty()){
    auto p = all_top_animal.front();
    delete p;
  }
  all_top_animal.clear();

  return 0;
}

