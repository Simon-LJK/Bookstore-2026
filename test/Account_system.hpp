/*
    函数与实现功能：
    exist: 用户是否存在
    query: 查询userid对应的user_info
    Register: 用户注册
    modify: 更改用户信息
    add: 添加用户
    del: 删除用户
  
*/

#include "Map.hpp"

struct user_info{
    Username username;
    Password password;
    int privilege=0;
    bool operator == (const user_info &A) const{
        return username==A.username&&password==A.password&&privilege==A.privilege;
    }
};

class Account_system{
private:
    Map<user_info> mp1{"Account_system_hs.txt","Account_system_bin.txt"};
public:
    //每个都要返回是否成功
    //如果return false 主函数中要输出Invalid
    bool exist(Key index){
        return mp1.exist(index);
    }
    user_info query(Key index){
        return mp1.query(index);
    }
    bool Register(Key index,user_info val){
        if(exist(index)) return false;
        mp1.insert(index,val); return true;
    }
    //无密码相当于密码串为空串
    bool modify(Key index,user_info val,Password pre_password,bool rt=false){
        if(!exist(index)) return false;
        user_info oldinfo=mp1.query(index);
        if(!rt&&pre_password!=oldinfo.password) return false;
        oldinfo.password=val.password;
        mp1.modify(index,oldinfo);
        return true;
    }
    //注意权限问题，main中判断
    bool add(Key index,user_info val){
        if(exist(index)) return false;
        mp1.insert(index,val); return true;
    }
    //main中判断是否已经登录
    bool del(Key index,user_info val){
        if(!exist(index)) return false;
        mp1.del(index,val); return true;
    }
};