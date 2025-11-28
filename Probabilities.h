//
// Created by Med Mdg on 11/10/2025.
//

#ifndef MY_APP_PROBABILITIES_H
#define MY_APP_PROBABILITIES_H
#include "RandomPick.h"
#include <functional>

namespace Probabilities{

    static double EV(std::function<double()> f,int ntries) {
        if (ntries<=0)return 0;
        double ans=0;
        for (int i=0;i<ntries;i++) {
            ans+=f();
        }
        return ans/ntries;
    }

    template<typename T>
    static double EV(RandomPick<T> &element,std::function<double(std::vector<T> &a )> f,int ntries=-1,int sz=-1){
        if(sz<0)sz=element.getSize();
        double ans=0;
        if(ntries<0){
            int i=0;
            while (true){
                std::vector<T> k=element.getNthWayToPickK(sz,i++);
                if (!k.size())break;
                ans+=f(k);
            }
            if (i==1)return 0;
            ans/=(i-1);
            return ans;
        }
        for(int i=0;i<ntries;i++){
            std::vector<T> t=element.pickNTimes(sz);
            ans+=f(t);
        }
        ans/=ntries;
        return ans;
    }

    template<typename T>
    static double EV(RandomPick<T> &element,std::function<bool(std::vector<T> &a )> stop,std::function<double(std::vector<T> &a )> f,int ntries){
        std::function<double()> evaluate=[&]{
            element.startRandomPick();
            std::vector<T> t={};
            while(!stop(t)){
                t.push_back(element.nextPick());
            }
            element.endPicks();
            return f(t);
        };
        return EV(evaluate,ntries);
    }

};
#endif //MY_APP_PROBABILITIES_H