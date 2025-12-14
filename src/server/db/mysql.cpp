#include "mysql.hpp"
#include <muduo/base/Logging.h>
MySQL::MySQL(){
    _conn = mysql_init(nullptr);
}

MySQL::~MySQL(){
    if(_conn!=nullptr){
        mysql_close(_conn);
    }
}

bool MySQL::connect(){
    MYSQL* p = mysql_real_connect(_conn,server.c_str(),user.c_str(),password.c_str(),
                                    dbname.c_str(),3306,nullptr,0);
    if(!p){
        mysql_query(_conn,"set names gbk");
    }
    return p;
}

bool MySQL::update(std::string sql){
    if(mysql_query(_conn,sql.c_str())){
        LOG_INFO<<sql<<":更新失败！";
        return false;
    }
    return true;
}


MYSQL_RES* MySQL::query(std::string sql){
    if(mysql_query(_conn,sql.c_str())){
        LOG_INFO<<sql<<":查询失败！";
        return nullptr;
    }
    return mysql_use_result(_conn);  
}

MYSQL* MySQL::getConnection(){
    return _conn;
}


