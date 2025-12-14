#include "usermodel.hpp"
#include "mysql.hpp"

bool UserModel::insert(User& user){
    char sql[1024] = {0};
    sprintf(sql,"insert into User(name,password,state) values('%s','%s','%s')",
        user.getName().c_str(),user.getPassword().c_str(),user.getState().c_str());
    MySQL mysql;
    if(mysql.connect()){
        if(mysql.update(sql)){
            //获取成功之后的主键ID
            user.setId(mysql_insert_id(mysql.getConnection())); //这个会返回这个主键ID
            return true;
        }
    }

    return false;
}