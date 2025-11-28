
#ifndef MY_APP_PERMUTATION_H
#define MY_APP_PERMUTATION_H
#include "RandomPick.h"
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include <utility>

#define ordered_set __gnu_pbds::tree<int, __gnu_pbds::null_type,std::less<int>, __gnu_pbds::rb_tree_tag,__gnu_pbds::tree_order_statistics_node_update>


template<typename T>
class Permutation: public RandomPick<T>{

    bool isPicking{};
    ordered_set picked;
    std::function<int(int a,int b)> randint;
public:

    explicit Permutation(std::vector<T> content):Permutation(content,[](int a,int b)->int{return rand()%(b-a)+a;}) {
    }
    explicit Permutation(std::vector<T> content,std::function<int(int a,int b)> randint):RandomPick<T>(content),randint(std::move(randint)) {
        picked.clear();
    }

    explicit Permutation(unsigned n){
        RandomPick<T>::size=n;
        for(int i=1;i<=n;i++){
            RandomPick<T>::content.push_back(i);
        }
    }

    std::vector<T>  pickNTimes(int N)override {
        if(N>RandomPick<T>::size)return {};
        if(N>RandomPick<T>::size/10){
            Permutation t(RandomPick<T>::size);
            t.Shuffle();
            std::vector<T> ans(N);
            for(int i=0;i<N;i++)ans[i]=RandomPick<T>::content[t.content[i]];
            return ans;
        }
        std::vector<T> ans(N);
        int ind=0;
        std::map<int,bool> vis;
        while(ind<N){
            int t=std::rand()%RandomPick<T>::size;
            while(vis[t])t=std::rand()%RandomPick<T>::size;
            vis[t]=true;
            ans[ind++]=RandomPick<T>::content[t];
        }
        return ans;
    }

    std::vector<std::vector<T>>  getAllPossibilitiesWithNPicks(int N) override{
        if(N>RandomPick<T>::size)return {};
        std::vector<std::vector<int>> orderedPossibilities(1,std::vector<int>(0));
        for(int i=0;i<N;i++){
            std::vector<std::vector<int>> prevPossibilities=orderedPossibilities;
            orderedPossibilities.clear();
            for(std::vector<int> &possibility:prevPossibilities){
                int lastChosen=-1;
                if(!possibility.empty())lastChosen=possibility.back();
                possibility.push_back(-1);
                for(int j=lastChosen+1;j<=RandomPick<T>::size+i-N;j++){
                    possibility.back()=j;
                    orderedPossibilities.push_back(possibility);
                }
            }
        }
        std::vector<std::vector<T>> possibilities;
        for(auto &possibility:orderedPossibilities){
            possibilities.push_back({});
            do {
                for(auto &y:possibility){
                    possibilities.back().push_back(RandomPick<T>::content[y]);
                }
            } while (next_permutation(possibility.begin(), possibility.end()));
        }
        return possibilities;
    }

    std::vector<T> getNthWayToPickK(int k,long long id) override{
        ordered_set remaining;
        for(auto x:RandomPick<T>::content)remaining.insert(x);
        std::vector<T> ans;
        for(int i=0;i<k;i++){
            ans.push_back(*remaining.find_by_order(id%remaining.size()));
            id/=remaining.size();
            remaining.erase(ans.back());
        }
        if(id)return {};
        return ans;
    }

    void startRandomPick() override{
        isPicking=true;
        picked.clear();
        for(int i=0;i<RandomPick<T>::size;i++)picked.insert(i);
    }

    void endPicks() override{
        isPicking=false;
    }

    T nextPick() override{
        if (!isPicking) startRandomPick();
        int nextPick=rand()%picked.size();
        T element=RandomPick<T>::content[*picked.find_by_order(nextPick)];
        picked.erase(picked.find_by_order(nextPick));
        if(picked.empty())endPicks();

        return element;
    }

};

#endif //MY_APP_PERMUTATION_H