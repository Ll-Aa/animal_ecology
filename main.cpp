#include <unistd.h>
#include <functional>
#include <thread>
#include <vector>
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

void autoBornAnimal(animal* current){
  size_t oldNum = current->getKidNum();
  current->tryBornKid();
  for(size_t i = 0; i < oldNum; ++i){
    autoBornAnimal(current->getKidPtr(i));
  }
}

struct DeadAnimal{
  animal* ptr;
  size_t depth;
};

void findDeadAnimals(animal* current, size_t depth,
                     std::vector<DeadAnimal>& deadAnimals){
  if(current == nullptr) return;
  if(current->isDied()) deadAnimals.push_back({current, depth});
  for(size_t i = 0; i < current->getKidNum(); ++i){
    findDeadAnimals(current->getKidPtr(i), depth + 1, deadAnimals);
  }
}

void deathWorkerFunction(std::vector<DeadAnimal>* deadAnimals){
  for(animal* root : all_top_animal){
    findDeadAnimals(root, 0, *deadAnimals);
  }
}


std::vector<DeadAnimal> calculateDeathsInWorker(){
  std::vector<DeadAnimal> deadAnimals;
  std::thread deathWorker(deathWorkerFunction, &deadAnimals);
  deathWorker.join();
  return deadAnimals;
}


void destroyDeadAnimals(std::vector<DeadAnimal>& deadAnimals){
  for(size_t i = 0; i < deadAnimals.size(); ++i){
    for(size_t j = i+1; j < deadAnimals.size(); ++j){
      if(deadAnimals[i].depth < deadAnimals[j].depth){
        DeadAnimal temp = deadAnimals[i];
        deadAnimals[i] = deadAnimals[j];
        deadAnimals[j] = temp;
      }
    }
  }
  for(size_t i = 0; i < deadAnimals.size(); ++i){
    delete deadAnimals[i].ptr;
  }
  deadAnimals.clear();
}

int main(){
  std::cout<<"===============================test create random animal=========================="<<std::endl;
  animal* randomAnimal = createRandomAnimal("black",80);
  randomAnimal->setBirthTime(time(nullptr) - 22);
  randomAnimal->print();
  animal::addTopAnimal(randomAnimal);
  std::cout<<std::endl;
  while(!(randomAnimal->isDied())){
    std::vector<DeadAnimal> deadAnimals = calculateDeathsInWorker();
    destroyDeadAnimals(deadAnimals);
    for(size_t i = 0; i < all_top_animal.size(); ++i){
        autoBornAnimal(all_top_animal[i]);
    }
    std::cout << std::endl;
    std::cout << "Current animal families:"
              << std::endl;
    for(size_t i = 0; i < all_top_animal.size(); ++i){
        all_top_animal[i]->printFamily(" ");
    }
    std::this_thread::sleep_for(
        std::chrono::seconds(1)
    );
  }
  while(!all_top_animal.empty()){
    auto p = all_top_animal.front();
    delete p;
  }
  all_top_animal.clear();
  return 0;
}
