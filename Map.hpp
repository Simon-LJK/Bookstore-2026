#ifndef MAP_HPP
#define MAP_HPP

#include "MemoryRiver.hpp"

#include <iostream>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <cstring>

using std::pair;
using std::make_pair;
using std::vector;
using std::cin;
using std::cout;
using std::ostream;

#define Userid Str<30>
#define Password Str<30>
#define Username Str<30>
#define ISBN Str<20>
#define Bookname Str<60>
#define Author Str<60>
#define Keyword Str<60>
//keyword 加上 | 长度最大可达120？

template<int L>
struct Str{
    char ch[L+1]{};
    bool operator == (const Str &A) const{
        return strcmp(ch,A.ch)==0;
    }
    bool operator != (const Str &A) const{
        return strcmp(ch,A.ch)!=0;
    }
    bool operator < (const Str &A) const{
        return strcmp(ch,A.ch)<0;
    }
    friend ostream& operator <<(ostream &os,const Str &A){
        os<<A.ch;
        return os;
    }
};

struct Hash{
    int bs1=29,mod1=19260817;
    int bs2=31,mod2=19491001;
    pair<int,int> geths(char* ch){
        int len=strlen(ch);
        int hs1=0,hs2=0;
        for(int i=0;i<len;i++)
            hs1=(hs1*bs1+ch[i]+i+114514)%mod1;
        for(int i=0;i<len;i++)
            hs2=(hs2*bs2+ch[i]+i+114514)%mod2;
        return make_pair(hs1,hs2);
    }
}hash;

struct Key{
    pair<int,int> key;
    Key(pair<int,int> _key):key(_key){}
    bool operator == (const Key&A) const{
        return key==A.key;
    }
    bool operator < (const Key&A) const{
        return key<A.key;
    }
};
template<typename valtype>
struct Val{
    Key index;
    bool exi;
    valtype val;
    int nxt;
    Val(Key _index=make_pair(0,0),bool _exi=0, valtype _val={},int _nxt=0):index(_index),exi(_exi),val(_val),nxt(_nxt){}
};
struct linkht{
    int head;
    int tail;
    linkht(int _head=0,int _tail=0):head(_head),tail(_tail){}
};

template<typename valtype>
class Map{
private:
    using bintype=Val<valtype>;
//    fstream file_hs;
    string file_name_hs;
//    fstream file_bin;
    string file_name_bin;
    MemoryRiver<linkht,1> hs;
    MemoryRiver<bintype,0> bin; 
    static constexpr int C=500;
    static constexpr int L=250;
    int newindex;
public:
    Map()=default;
    Map(const string& file_name_hs_ , const string& file_name_bin_):
    file_name_hs(file_name_hs_),file_name_bin(file_name_bin_),
    hs(file_name_hs_),bin(file_name_bin_){
        if(hs.is_open()&&bin.is_open()){
            hs.get_info(newindex,1);
            return;
        }
        hs.initialise(file_name_hs);
        bin.initialise(file_name_bin);
        for(int i=0;i<C;i++){
            linkht nowht(i*L+1,i*L+1);
            hs.update(nowht,i);
            bintype nowval;
            bin.update(nowval,i*L+1);
        }
        newindex=C*L+1;
        hs.write_info(newindex,1);
    }
    // 插入 (index,val)
    void insert(Key index,valtype val){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype pre; bin.read(pre,idht.tail);
        int pretail=idht.tail;
        if(idht.tail%L){
            idht.tail++;
        }
        else{
            idht.tail=newindex;
            newindex+=L;
            hs.write_info(newindex,1);
        }
        pre.nxt=idht.tail;
        bin.update(pre,pretail);
        bintype now(index,1,val,0);
        bin.update(now,idht.tail);
        hs.update(idht,id);
        return;
    }
    // 删除一个 (index,val)
    void del(Key index,valtype val){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        bool fl=1;
        while(p&&fl){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index&&a[i].val==val){
                    fl=0;
                    a[i].exi=0;
                    bin.update(a[i],p+i);
                    break;
                }
            }
            p=a[len-1].nxt;
        }
    }
    //把 index 对应的值改为 val
    //要求 index 不对应多个 val
    void modify(Key index,valtype val){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        bool fl=1;
        while(p&&fl){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index){
                    fl=0;
                    a[i].val=val;
                    bin.update(a[i],p+i);
                    break;
                }
            }
            p=a[len-1].nxt;
        }
    }
    //输出index对应的所有的val
    void find(Key index){
        vector<valtype> vec;
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index)
                    vec.push_back(a[i].val);
            }
            p=a[len-1].nxt;
        }
        if(vec.empty()){
            cout<<"null\n";
        }
        else{
            sort(vec.begin(),vec.end());
            for(valtype v:vec)
                cout<<v<<" ";
            cout<<'\n';
        }
    }
    void get_set(Key index,vector<valtype> &vec){
        vec.clear();
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index)
                    vec.push_back(a[i].val);
            }
            p=a[len-1].nxt;
        }
        if(!vec.empty())
            sort(vec.begin(),vec.end());
    }
    void get_all_id(vector<valtype> &vec,int id){
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1)
                    vec.push_back(a[i].val);
            }
            p=a[len-1].nxt;
        }
    }
    void get_all(vector<valtype> &vec){
        vec.clear();
        for(int id=0;id<C;id++)
            get_all_id(vec,id);
        if(!vec.empty())
            sort(vec.begin(),vec.end());
    }
    //询问 index 对应的 val
    //要求 index 不对应多个 val
    valtype query(Key index){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index)
                    return a[i].val;
            }
            p=a[len-1].nxt;
        }
        return (valtype){};
    }
    //查询是否存在 index
    bool exist(Key index){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        bintype a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
            for(int i=0;i<len;i++){
                if(a[i].exi==1&&a[i].index==index)
                    return true;
            }
            p=a[len-1].nxt;
        }
        return false;
    }
};

#endif