/*
    函数与实现功能：
    exist: ISBN是否存在
    query: 查询ISBN对应的book_info
    get_key_word：把一本书的keyword以hash形式全部提取到一个vector里面
    addbook: 添加一本书
    del: 删除一本书
    buy: 卖出
    import: 买入
    show: 查找符合条件的并存到一个vector里面

*/


//输入格式不合法要提前判掉，不要留在这里
//注意最后都得补'\0'
#include "Map.hpp"

struct book_info{
    Bookname bookname;
    Author author;
    Keyword keyword;
    long long price=0;//*100,单位为分
    long long quantity=0;
    bool operator == (const book_info &A) const{
        return bookname==A.bookname&&author==A.author&&keyword==A.keyword&&price==A.price&&quantity==A.quantity;
    }
};

class Book_system{
private:
    Map<book_info> mp1{"Book_system_hs.txt","Book_system_bin.txt"};
    // mp2 : name -> isbn
    Map<ISBN> mp2{"name_to_isbn_hs.txt","name_to_isbn_bin.txt"};
    // mp3 : author -> isbn
    Map<ISBN> mp3{"author_to_isbn_hs.txt","author_to_isbn_bin.txt"};
    // mp4 : keyword -> isbn
    Map<ISBN> mp4{"key_to_isbn_hs.txt","key_to_isbn_bin.txt"};
    void opt(long long x){
        cout<<x/100<<"."<<x/10%10<<x%10<<'\n';
    }
public:
    //每个都要返回是否成功
    //如果return false 主函数中要输出Invalid
    bool exist(Key index){
        return mp1.exist(index);
    }
    book_info query(ISBN isbn){
        return mp1.query(Key{hash.geths(isbn.ch)});
    }
    //注意最后都得补'\0'
    void get_key_word(Keyword keyword,vector<Key>& vec){
        Keyword key;
        int p=0;
        for(int i=0;true;i++){
            if(keyword.ch[i]==' ' || keyword.ch[i]=='|' || keyword.ch[i]=='\0'){
                if(p!=0){
                    key.ch[p]='\0';
                    vec.push_back(Key{hash.geths(key.ch)});
                    p=0;
                }
                if(keyword.ch[i]=='\0') return;
            }
            else{
                key.ch[p]=keyword.ch[i];
                p++;
            }
        }
        return;
    }
    bool add_book(ISBN isbn,book_info val){
        Key index=(Key){hash.geths(isbn.ch)};
        if(exist(index)) return false;
        mp1.insert(index,val);

        index=(Key){hash.geths(val.bookname.ch)};
        mp2.insert(index,isbn);

        index=(Key){hash.geths(val.author.ch)};
        mp3.insert(index,isbn);
        
        vector<Key> vec;
        get_key_word(val.keyword,vec);
        for(Key idx:vec)
            mp4.insert(idx,isbn);
        
        return true;
    }
    //modify 视为删除一本书，再加入一本书
    bool del(ISBN isbn,book_info val){
        Key index=(Key){hash.geths(isbn.ch)};
        if(!exist(index)) return false;
        mp1.del(index,val);

        index=(Key){hash.geths(val.bookname.ch)};
        mp2.del(index,isbn);

        index=(Key){hash.geths(val.author.ch)};
        mp3.del(index,isbn);

        vector<Key> vec;
        get_key_word(val.keyword,vec);
        for(Key idx:vec)
            mp4.del(idx,isbn);
        
        return true;
    }
    //财务需要书名，都isbn吧
    bool buy(ISBN isbn,long long num,long long &incm){
        Key index=(Key){hash.geths(isbn.ch)};
        if(!exist(index)) return false;
        book_info val=mp1.query(index);
        //题目里怎么没说要判断库存？
        if(val.quantity<num) return false;
        val.quantity-=num;
        mp1.modify(index,val);
        opt(val.price*num);
        incm=val.price*num;
        return true;
    }
    bool import(ISBN isbn,long long num){
        Key index=(Key){hash.geths(isbn.ch)};
        if(!exist(index)) return false;
        book_info val=mp1.query(index);
        val.quantity+=num;
        mp1.modify(index,val);
        return true;
    }
    //show 都只返回vector表示集合
    //判断放在外面
    void show_isbn(ISBN isbn,vector<ISBN> &vec){
        Key index=(Key){hash.geths(isbn.ch)};
        if(exist(index))
           vec.push_back(isbn);
    }
    void show_name(Bookname bookname,vector<ISBN> &vec){
        Key index=(Key){hash.geths(bookname.ch)};
        mp2.get_set(index,vec);
    }
    void show_author(Author author,vector<ISBN> &vec){
        Key index=(Key){hash.geths(author.ch)};
        mp3.get_set(index,vec);
    }
    void show_keyword(Keyword keyword,vector<ISBN> &vec){
        Key index=(Key){hash.geths(keyword.ch)};
        mp4.get_set(index,vec);
    }
    void show_all(vector<ISBN> &vec){
        mp2.get_all(vec);
    }
};
