#include "Map.hpp"
#include "Account_system.hpp"
#include "Book_system.hpp"
#include "Log_system.hpp"

#include <iostream>
#include <cstdio>
#include <stack>
#include <set>

using std::stack;
using std::multiset;
using std::set;

Account_system account;
Book_system book;
Log_system logs;

stack<Key> st;
stack<Userid> userid;
vector<ISBN> selected;
multiset<Key> ms;

template<int L>
bool get_str(const string &s,Str<L> &val){
    if(s.empty()||s.size()>L) return false;
    strcpy(val.ch,s.c_str());
    return true;
}
//Userid和Password的限制相同
bool get_userid_password(const string &s,Userid &val){
    for(char c:s)
        if(!(c>='a'&&c<='z')&&!(c>='A'&&c<='Z')&&!(c>='0'&&c<='9')&&c!='_')
            return false;
    return get_str(s,val);
}
bool get_num(const string &s,int &num){
    if(s.empty()||s.size()>10) return false;
    long long x=0;
    for(char c:s){
        if(c<'0'||c>'9') return false;
        x=x*10+c-'0';
    }
    if(x>2147483647) return false;
    num=x;
    return true;
}
//单位为分，小数部分只能有一位或两位
bool get_price(const string &s,long long &price){
    if(s.empty()||s.size()>13||s[0]=='.') return false;
    int p=-1,len=s.size();
    price=0;
    for(int i=0;i<len;i++){
        if(s[i]=='.'&&p==-1) p=i;
        else if(s[i]>='0'&&s[i]<='9') price=price*10+s[i]-'0';
        else return false;
    }
    if(p==-1) price*=100;
    else if(p+2==len) price*=10;
    else if(p+3!=len) return false;
    return true;
}

bool check_keyword(const string &s){
    set<string> words;
    int p=0,len=s.size();
    for(int i=0;i<=len;i++){
        if(i==len||s[i]=='|'){
            if(i==p||words.count(s.substr(p,i-p))) return false;
            words.insert(s.substr(p,i-p));
            p=i+1;
        }
    }
    return true;
}
bool get_arg(const string &s,string &type,ISBN &isbn,book_info &val){
    auto p=s.find('=');
    if(p==string::npos) return false;
    type=s.substr(0,p);
    string t=s.substr(p+1);
    if(type=="-ISBN") return get_str(t,isbn);
    if(type=="-price") return get_price(t,val.price);

    if(t.size()<3||t.front()!='"'||t.back()!='"') return false;
    t=t.substr(1,t.size()-2);
    if(t.find('"')!=string::npos) return false;
    if(type=="-name") return get_str(t,val.bookname);
    if(type=="-author") return get_str(t,val.author);
    if(type=="-keyword") return get_str(t,val.keyword)&&check_keyword(t);
    return false;
}

string line;
bool read_line(){
    line="";
    int c;
    while((c=getchar())!=EOF){
        if(c=='\r'||c=='\n') break;
        line+=char(c);
    }
    return c!=EOF||!line.empty();
}
bool valid;
void Invalid(){
    valid=false;
    cout<<"Invalid\n";
    return;
}
bool b_quit=0;
void opt(long long x){
    cout<<x/100<<"."<<x/10%10<<x%10;
}
void work(operation_info &now){

    vector<string> str;
    int len=line.size();
    for(int i=0;i<len;){
        if(line[i]==' '){
            i++;
            continue;
        }
        int j=i;
        while(j<len&&line[j]!=' '){
            //可见字符编号33~126，从'!'到'~'
            if(line[j]<'!'||line[j]>'~') return Invalid();
            j++;
        }
        str.push_back(line.substr(i,j-i));
        i=j;
    }
    if(str.empty()){ valid=false; return; }
    int n=str.size();
    string op=str[0];

    string cmd=op;
    for(int i=1;i<n;i++) cmd+=" "+str[i];
    if(!get_str(cmd,now.command)) return Invalid();
    if(!st.empty()){
        now.userid=userid.top();
        now.privilege=account.query(st.top()).privilege;
    }

    //quit/exit 退出
    if(op=="quit"||op=="exit"){
        if(n!=1) return Invalid();
        b_quit=1;
        return;
    }

    //Account_system:先求Key，栈里放Key，然后再用另外一个栈维护select的ISBN(存ISBN)
    //multiset<Key> ms，维护栈里的可重集
    //su,判断exist,是否需要密码，密码对不对
    int privilege=now.privilege;
//    int privilege=(st.empty()?0:account.query(st.top()).privilege);
    if(op=="su"){
        Userid id;
        if((n!=2&&n!=3)||!get_userid_password(str[1],id)) return Invalid();
        Key index{hash.geths(id.ch)};
        if(!account.exist(index)) return Invalid();
        user_info val=account.query(index);
        if(n==2){
            if(privilege<=val.privilege) return Invalid();
        }
        else{
            Password password;
            if(!get_userid_password(str[2],password)||password!=val.password) return Invalid();
        }
        st.push(index);
        userid.push(id);
        selected.push_back(ISBN{});
        ms.insert(index);
        return;
    }
    //logout
    if(op=="logout"){
        if(n!=1||st.empty()) return Invalid();
        ms.erase(ms.find(st.top()));
        st.pop();
        userid.pop();
        selected.pop_back();
        return;
    }
    //register 直接调用库
    if(op=="register"){
        if(n!=4) return Invalid();
        Userid id;
        user_info val;
        if(!get_userid_password(str[1],id)||!get_userid_password(str[2],val.password)) return Invalid();
        if(!get_str(str[3],val.username)) return Invalid();
        val.privilege=1;
        Key index{hash.geths(id.ch)};
        if(!account.Register(index,val)) return Invalid();
        return;
    }
    //passwd 直接调用库
    if(op=="passwd"){
        if(privilege<1||(n!=3&&n!=4)) return Invalid();
        Userid id;
        Password pre_password;
        user_info val;
        if(!get_userid_password(str[1],id)||!get_userid_password(str.back(),val.password)) return Invalid();
        if(n==3&&privilege!=7) return Invalid();
        if(n==4&&!get_userid_password(str[2],pre_password)) return Invalid();
        if(!account.modify(Key{hash.geths(id.ch)},val,pre_password,n==3)) return Invalid();
        return;
    }
    //useradd 先读取当前操作者的权限，判断大小，再决定是否要调用库
    if(op=="useradd"){
        if(privilege<3||n!=5) return Invalid();
        Userid id;
        user_info val;
        if(!get_userid_password(str[1],id)||!get_userid_password(str[2],val.password)) return Invalid();
        if(str[3]!="1"&&str[3]!="3") return Invalid();
        val.privilege=str[3][0]-'0';
        if(val.privilege>=privilege) return Invalid();
        if(!get_str(str[4],val.username)) return Invalid();
        Key index{hash.geths(id.ch)};
        if(!account.add(index,val)) return Invalid();
        return;
    }
    //delete 调用库
    if(op=="delete"){
        Userid id;
        if(privilege<7||n!=2||!get_userid_password(str[1],id)) return Invalid();
        Key index{hash.geths(id.ch)};
        if(ms.find(index)!=ms.end()) return Invalid();
        if(!account.del(index,account.query(index))) return Invalid();
        return;
    }

//--------------------------------------
    
    //Log_system
    //现在只处理show finance ([Count])?
    //Log的修改在前面顺便维护掉，这里只负责查询
    if(op=="show"&&n>=2&&str[1]=="finance"){
        if(privilege<7||n>3) return Invalid();
        int cnt=-1;
        if(n==3&&!get_num(str[2],cnt)) return Invalid();
        if(!logs.Print(cnt)) return Invalid();
        return;
    }
    if(op=="report"){
        if(privilege<7||n!=2) return Invalid();
        if(str[1]=="finance") logs.report_finance();
        else if(str[1]=="employee") logs.print_operation(true);
        else return Invalid();
        return;
    }
    if(op=="log"){
        if(privilege<7||n!=1) return Invalid();
        logs.print_operation(false);
        return;
    }
    //其他的Log 类型先不管

//--------------------------------------

    //Book_system

    //show:判断附加参数是否为空，keyword是否有多个,调用对应的show
    if(op=="show"){
        if(privilege<1||n>2) return Invalid();
        vector<ISBN> vec;
        if(n==1) book.show_all(vec);
        else{
            ISBN isbn;
            book_info val;
            string type;
            if(!get_arg(str[1],type,isbn,val)) return Invalid();
            if(type=="-ISBN") book.show_isbn(isbn,vec);
            else if(type=="-name") book.show_name(val.bookname,vec);
            else if(type=="-author") book.show_author(val.author,vec);
            else if(type=="-keyword"){
                if(strchr(val.keyword.ch,'|')) return Invalid();
                book.show_keyword(val.keyword,vec);
            }
            else return Invalid();
        }
        if(vec.empty()) cout<<'\n';
        for(ISBN isbn:vec){
            book_info val=book.query(isbn);
            cout<<isbn<<'\t'<<val.bookname<<'\t'<<val.author<<'\t'<<val.keyword<<'\t';
            opt(val.price);
            cout<<'\t'<<val.quantity<<'\n';
        }
        return;
    }
    //buy 调用库
    if(op=="buy"){
        ISBN isbn;
        int num;
        if(privilege<1||n!=3||!get_str(str[1],isbn)||!get_num(str[2],num)||!num)
            return Invalid();
        long long incm;
        if(!book.buy(isbn,num,incm)) return Invalid();
        logs.add(incm,0,isbn,num);
        now.sign='+';
        now.amount=incm;
        return;
    }
    //select 权限，判断是否有，维护栈
    if(op=="select"){
        ISBN isbn;
        if(privilege<3||n!=2||!get_str(str[1],isbn)) return Invalid();
        if(!book.exist(Key{hash.geths(isbn.ch)})) book.add_book(isbn,book_info{});
        selected.back()=isbn;
        return;
    }
    //modify 先读取原来内容存起来，然后得出新修改得到的内容，判断是否重复，是否合法，如果合法，执行del和insert操作
    if(op=="modify"){
        if(privilege<3||n<2||n>6||!selected.back().ch[0]) return Invalid();
        ISBN oldisbn=selected.back(),isbn=oldisbn;
        book_info oldval=book.query(oldisbn),val=oldval;
        set<string> used;
        for(int i=1;i<n;i++){
            string type;
            if(!get_arg(str[i],type,isbn,val)||used.count(type)) return Invalid();
            used.insert(type);
        }
        //原ISBN也在库里，所以改成原ISBN也会判掉
        if(used.count("-ISBN")&&book.exist(Key{hash.geths(isbn.ch)})) return Invalid();
        book.del(oldisbn,oldval);
        book.add_book(isbn,val);
        if(isbn!=oldisbn){
            for(ISBN &s:selected)
                if(s==oldisbn) s=isbn;
        }
        return;
    }
    //import调用库
    if(op=="import"){
        if(privilege<3||n!=3||selected.back().ch[0]=='\0') return Invalid();
        int num;
        long long cost;
        if(!get_num(str[1],num)||!num||!get_price(str[2],cost)||!cost) return Invalid();
        if(!book.import(selected.back(),num)) return Invalid();
        logs.add(0,cost,selected.back(),num);
        now.sign='-';
        now.amount=cost;
        return;
    }

//--------------------------------------

    //都不是，则为非法操作
    return Invalid();
}
int main(){
    Userid id{"root"};
    Key index{hash.geths(id.ch)};
    if(!account.exist(index))
        account.Register(index,user_info{Username{"root"},Password{"sjtu"},7});

    while(read_line()){
        operation_info now;
        valid=true;
        work(now);
        if(valid) logs.add_operation(now);
        if(b_quit) return 0;
    }
    return 0;
}