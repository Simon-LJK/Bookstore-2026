#include "MemoryRiver.hpp"

struct money_info{
    long long sum_income=0,sum_cost=0;
};

class Log_system{
private:
    MemoryRiver<money_info,1> file{"money_in_and_out.txt"};
    void opt(long long x){
        cout<<x/100<<"."<<x/10%10<<x%10;
    }
public:
    Log_system(){
        if(!file.is_open())
            file.initialise();
    }
    void add(long long income,long long cost){
        int count;
        file.get_info(count,1);
        money_info now;
        if(count) file.read(now,count);
        count++;
        now.sum_income+=income;
        now.sum_cost+=cost;
        file.write_info(count,1);
        file.update(now,count);
    }
    bool Print(int cnt=-1){
        if(cnt==0){
            cout<<'\n';
            return true;
        }
        int count;
        file.get_info(count,1);
        if(cnt==-1) cnt=count;
        if(cnt>count) return false;
        int l=count-cnt;
        money_info pre;
        if(l!=0) file.read(pre,l);
        int r=count;
        money_info now;
        if(r!=0) file.read(now,r);
        cout<<"+ ";
        opt(now.sum_income-pre.sum_income);
        cout<<" - ";
        opt(now.sum_cost-pre.sum_cost);
        cout<<"\n";
        return true;
    }
};