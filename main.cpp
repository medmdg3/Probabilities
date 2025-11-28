#include "Probabilities.h"
#include "Permutation.h"
#include "Repetition.h"
using namespace std;
using namespace Probabilities;


//Example 1: We threw two 6 sided dice once each. what is the probability that the value of the second throw is strictly bigger than the first one
void Example1() {
    Repetition<int> rep(6);
    auto f=[&](vector<int> a){
        return a[0]<a[1];
    };
    cout<<EV<int>(rep,f,-1,2)<<endl;
}



//Example 2: What is the probability of hitting a pair in Texas Holdem
void Example2() {
    Permutation<int> per(52);
    auto f=[&](vector<int> &a){
        bool b[13]={false};
        for (auto &x:a) {
            if (b[x%13])return true;
            b[x%13]=true;
        }
        return false;
    };
    cout<<EV<int>(per,f,100000,7)<<endl;
}



//Example 3: We keep throwing one six sided dice until it hits the same value two times in a row, then we sum the values it achieved. What is the expected value of that sum?void Example3() {
void Example3(){
    Repetition<int> rep(6);
    auto stop=[&](vector<int> &a){
        if (a.size()<2)return false;
        return a.back()==a[a.size()-2];
    };
    auto f=[&](vector<int> &a){
        int ans=0;
        for (auto &x:a)ans+=x;
        return ans;
    };
    cout<<EV<int>(rep,stop,f,100000)<<endl;;
}



//Example 4: We pick a random number X between 101 and 10000. We repeat the following operations until X<=100: If the number is a perfect square, we replace it with sqrt(X). If not, we add a random integer value to it between 1 and min(100,sqrt(X)). What is the expected number of moves needed?
void Example4() {
    set<int> perfectSquares;
    for (int i=0;i<=10000;i++) {
        perfectSquares.insert(i*i);
    }
    auto f=[&]()->double{
        int X=rand()%(9900)+101;
        int ans=0;
        while (X>100) {
            ans++;
            int t=sqrt(X);
            if (t*t==X) {
                X=t;
            }else {
                X+=rand()%min(100,t)+1;
            }
        }
        return ans;
    };
    cout<<EV(f,10000)<<endl;
}
int main() {
    srand(time(0));
    Example1();
    Example2();
    Example3();
    Example4();
}