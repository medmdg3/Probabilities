//
// Created by Med Mdg on 11/10/2025.
//

#ifndef MY_APP_REPETITION_H
#define MY_APP_REPETITION_H

#include "RandomPick.h"

template<typename T>
class Repetition: public RandomPick<T>{

    bool isPicking{};

public:

    explicit Repetition(std::vector<T> content):RandomPick<T>(content) {}

    explicit Repetition(unsigned n){
        RandomPick<T>::size=n;
        for(int i=1;i<=n;i++){
            RandomPick<T>::content.push_back(i);
        }
    }

    std::vector<T>  pickNTimes(int N)override {
        std::vector<T> picks(N);
        for (int i=0;i<N;i++) {
            picks[i]=RandomPick<T>::content[std::rand()%RandomPick<T>::size];
        }
        return picks;
    }

    std::vector<std::vector<T>>  getAllPossibilitiesWithNPicks(int N) override{
        std::vector<std::vector<T>> possibilities(1);
        for (int i=0;i<RandomPick<T>::size;i++) {
            int sz=possibilities.size();
            for (auto &x:possibilities) {
                x.push_back(RandomPick<T>::content[0]);
            }
            possibilities.resize(RandomPick<T>::size*sz);
            int ind=0;
            for (int j=1;j<RandomPick<T>::size;j++) {
                for (int k=0;k<sz;k++) {
                    possibilities[ind]=possibilities[k];
                    possibilities[ind++].back()=RandomPick<T>::content[j];
                }
            }
        }
        return possibilities;
    }

    std::vector<T> getNthWayToPickK(int k,long long id) override{
        std::vector<T> ans(k);
        for(int i=0;i<k;i++){
            ans[i]=RandomPick<T>::content[id%RandomPick<T>::size];
            id/=RandomPick<T>::size;
        }
        if(id)return {};
        return ans;
    }

    void startRandomPick() override{
        isPicking=true;
    }

    void endPicks() override{
        isPicking=false;
    }

    T nextPick() override{
        return RandomPick<T>::content[rand()%RandomPick<T>::size];
    }

};

#endif //MY_APP_REPETITION_H