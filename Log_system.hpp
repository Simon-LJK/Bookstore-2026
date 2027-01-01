#include "Map.hpp"

struct money_info{
    long long sum_income=0,sum_cost=0;
};

//report finance 所需信息
struct finance_info{
    ISBN isbn;
    int quantity;
    long long income,cost;
    money_info total;
};

// log / report employee 所需信息
struct operation_info{
    Userid userid{"Guest"};
    int privilege=0;
    Str<300> command;
    char sign=0; 
    long long amount=0;
};

class Log_system{
private:
    MemoryRiver<money_info,1> file{"money_in_and_out.txt"};
    MemoryRiver<finance_info,1> finance{"report_finance.txt"};
    MemoryRiver<operation_info,1> employee{"report_employee.txt"};
    MemoryRiver<operation_info,1> all{"log.txt"};
    
    template<class T>
    void append(MemoryRiver<T,1> &f,const T &val){
        int count;
        f.get_info(count,1);
        f.update(val,count+1);
        f.write_info(count+1,1);
    }

    void opt(long long x){
        cout<<x/100<<"."<<x/10%10<<x%10;
    }
    void opt_signed(long long x){
        if(x<0) cout<<'-',opt(-x);
        else opt(x);
    }

public:
    Log_system(){
        if(!file.is_open()) file.initialise();
        if(!finance.is_open()) finance.initialise();
        if(!employee.is_open()) employee.initialise();
        if(!all.is_open()) all.initialise();
    }
    //交易
    void add(long long income,long long cost,ISBN isbn,int quantity){
        int count;
        file.get_info(count,1);
        money_info now;
        if(count) file.read(now,count);
        count++;
        now.sum_income+=income;
        now.sum_cost+=cost;
        file.write_info(count,1);
        file.update(now,count);
        append(finance,finance_info{isbn,quantity,income,cost,now});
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
    //所有记录
    void add_operation(const operation_info &now){
        append(all,now);
        if(now.privilege==3) append(employee,now);
    }
    void report_finance(){
        int count;
        finance.get_info(count,1);
        cout<<"ID Type ISBN Quantity Income Cost TotalIn TotalOut Net\n";
        for(int i=1;i<=count;i++){
            finance_info a;
            finance.read(a,i);
            cout<<i<<" "<<(a.cost?"Import":"Buy")<<" "<<a.isbn<<" "<<a.quantity<<" ";
            opt(a.income); cout<<" "; opt(a.cost); cout<<" ";
            opt(a.total.sum_income); cout<<" "; opt(a.total.sum_cost); cout<<" ";
            opt_signed(a.total.sum_income-a.total.sum_cost); cout<<'\n';
        }
    }
    void print_operation(bool only_employee){
        auto &f=only_employee?employee:all;
        int count;
        f.get_info(count,1);
        if(only_employee) cout<<"ID Employee Operation\n";
        else cout<<"ID User Privilege Operation\n";
        for(int i=1;i<=count;i++){
            operation_info a;
            f.read(a,i);
            cout<<i<<" "<<a.userid<<" ";
            if(!only_employee) cout<<a.privilege<<" ";
            cout<<a.command;
            if(!only_employee&&a.sign){
                cout<<" "<<a.sign;
                opt(a.amount);
            }
            cout<<'\n';
        }
    }
};