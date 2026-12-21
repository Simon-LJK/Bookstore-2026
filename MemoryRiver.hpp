/*
    notes:
    ios::beg  //bein
    ios::cur  //current
    ios::end  //end
    ios::app  //append
*/
#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <iostream>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;
using std::cin;
using std::cout;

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

    //用t的值更新位置索引index对应的对象，
    void update(const T &t, int index) {
        // file.open(file_name,std::ios::in|std::ios::out);
        index=index*sizeofT+sizeof(int)*info_len;
        file.seekp(index);
        file.write(reinterpret_cast<const char*>(&t),sizeofT);
        // file.close();
    }


    //读出位置索引index对应的T对象的值并赋值给t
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


#endif //BPT_MEMORYRIVER_HPP