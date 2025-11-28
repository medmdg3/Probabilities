//
// Created by Med Mdg on 11/10/2025.
//

#ifndef MY_APP_RANDOMPICK_H
#define MY_APP_RANDOMPICK_H
#include <algorithm>
#include <iostream>
#include <vector>
#include <random>
template<typename T>
class RandomPick{
protected:
    std::vector<T> content;
    unsigned size;
public:
    virtual ~RandomPick() = default;
    RandomPick():content({}),size(0){}
    RandomPick(std::vector<T> content):content(content),size(content.size()){}
    void Shuffle(){
        std::shuffle(content.begin(), content.end(), std::default_random_engine(rand()));
    }
    unsigned getSize(){
        return size;
    }
    virtual std::vector<T> pickNTimes(int N) = 0;
    virtual std::vector<std::vector<T>> getAllPossibilitiesWithNPicks(int N) = 0;
    virtual std::vector<T> getNthWayToPickK(int k,long long n) = 0;
    virtual void startRandomPick() = 0;
    virtual T nextPick() = 0;
    virtual void endPicks() = 0;
};

#endif //MY_APP_RANDOMPICK_H