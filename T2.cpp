#include <fstream>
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
using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;
using std::strlen;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);
public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {
        if(file_name!="")
            file.open(file_name,std::ios::in|std::ios::out|std::ios::binary);
    }

    bool is_open() const{
        return file.is_open();
    }

    void initialise(string FN = "") {
        if(file.is_open()) file.close();
        if (FN != "") file_name = FN;
        file.open(file_name,std::ios::in|std::ios::out|std::ios::binary|std::ios::trunc);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
    }

    //读出第n个int的值赋给tmp，1_base
    void get_info(int &tmp, int n) {
        if (n > info_len) return;
        // file.open(file_name,std::ios::in|std::ios::out);
        file.seekg((n-1)*sizeof(int));
        file.read(reinterpret_cast<char*>(&tmp),sizeof(int));
        // file.close();
    }

    //将tmp写入第n个int的位置，1_base
    void write_info(int tmp, int n) {
        if (n > info_len) return;
        // file.open(file_name,std::ios::in|std::ios::out);
        file.seekp((n-1)*sizeof(int));
        file.write(reinterpret_cast<char*>(&tmp),sizeof(int));
        // file.close();
    }

    //用t的值更新位置索引index对应的对象，保证调用的index都是由write函数产生
    void update(const T &t, int index) {
        // file.open(file_name,std::ios::in|std::ios::out);
        index=index*sizeofT+sizeof(int)*info_len;
        file.seekp(index);
        file.write(reinterpret_cast<const char*>(&t),sizeofT);
        // file.close();
    }


    //读出位置索引index对应的T对象的值并赋值给t，保证调用的index都是由write函数产生
    void read(T &t, int index) {
        // file.open(file_name,std::ios::in|std::ios::out);
        index=index*sizeofT+sizeof(int)*info_len;
        file.seekg(index);
        file.read(reinterpret_cast<char*>(&t),sizeofT);
        // file.close();
    }

    //批量读取
    void read(T *t,int index,int len){
        index=index*sizeofT+sizeof(int)*info_len;
        file.seekg(index);
        file.read(reinterpret_cast<char*>(t),sizeofT*len);
    }
    //删除位置索引index对应的对象(不涉及空间回收时，可忽略此函数)，保证调用的index都是由write函数产生
    void Delete(int index) {
        /* your code here */
    }
};

struct Hash{
    int bs1=29,mod1=19260817;
    int bs2=31,mod2=19491001;
    pair<int,int> geths(char* ch,int len){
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
};
struct Val{
    Key index;
    bool exi;
    int val;
    int nxt;
    Val(Key _index=make_pair(0,0),bool _exi=0, int _val=0,int _nxt=0):index(_index),exi(_exi),val(_val),nxt(_nxt){}
};

struct linkht{
    int head;
    int tail;
    linkht(int _head=0,int _tail=0):head(_head),tail(_tail){}
};

class Map{
private:
//    fstream file_hs;
    string file_name_hs;
    MemoryRiver<linkht,1> hs;
//    fstream file_bin;
    string file_name_bin;
    MemoryRiver<Val,0> bin; 
    static constexpr int C=500;
    static constexpr int L=250;
    int newindex;
public:
    Map()=default;
    Map(const string& file_name_hs_ , const string& file_name_bin_):
    file_name_hs(file_name_hs_),hs(file_name_hs_),
    file_name_bin(file_name_bin_),bin(file_name_bin_){
        if(hs.is_open()&&bin.is_open()){
            hs.get_info(newindex,1);
            return;
        }
        hs.initialise(file_name_hs);
        bin.initialise(file_name_bin);
        for(int i=0;i<C;i++){
            linkht nowht(i*L+1,i*L+1);
            hs.update(nowht,i);
            Val nowval;
            bin.update(nowval,i*L+1);
        }
        newindex=C*L+1;
        hs.write_info(newindex,1);
    }
    void insert(Key index,int val){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        Val pre; bin.read(pre,idht.tail);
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
        Val now(index,1,val,0);
        bin.update(now,idht.tail);
        hs.update(idht,id);
        return;
    }
    void del(Key index,int val){
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        Val a[L];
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
    void find(Key index){
        vector<int> vec;
        int id=index.key.first%C;
        linkht idht; hs.read(idht,id);
        Val a[L];
        int p=idht.head;
        while(p){
            int len=std::min(L,idht.tail-p+1);
            bin.read(a,p,len);
//            std::cerr<<len<<std::endl;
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
            for(int v:vec)
                cout<<v<<" ";
            cout<<'\n';
        }
    }
}MP("file1.txt","file2.txt");


void solve_insert(){
    char ch[65];
    int val;
    cin>>ch>>val;
    pair<int,int> hsv=hash.geths(ch,strlen(ch));
    MP.insert(Key(hsv),val);
    return;
}

void solve_delete(){
    char ch[65];
    int val;
    cin>>ch>>val;
    pair<int,int> hsv=hash.geths(ch,strlen(ch));
    MP.del(Key(hsv),val);
    return;
}

void solve_find(){
    char ch[65];
    cin>>ch;
    pair<int,int> hsv=hash.geths(ch,strlen(ch));
    MP.find(Key(hsv));
    return;
}

void solve(){
    string str;
    cin>>str;
    if(str=="insert") solve_insert();
    else if(str=="delete") solve_delete();
    else solve_find();
    return;
}

int main(){
    int T; cin>>T;
    while(T--) solve();
    return 0;
}