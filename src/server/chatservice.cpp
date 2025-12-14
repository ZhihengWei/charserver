#include "chatservice.hpp"
#include <muduo/base/Logging.h>

ChatService& ChatService::instance(){
    static ChatService service;
    return service;
}

ChatService::ChatService(){
    _msgHandlerMap.insert({LOGIN_MSG,std::bind(&ChatService::login,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3)});
    _msgHandlerMap.insert({REG_MSG,std::bind(&ChatService::reg,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3)});
}

//处理登录业务
void ChatService::login(const TcpConnectionPtr& conn,json& js,Timestamp time){
    LOG_INFO<<"login success !!!!!";
}


//处理注册业务
void ChatService::reg(const TcpConnectionPtr& conn,json& js,Timestamp time){
    LOG_INFO<<"reg success !!!!!";
}


MsgHandler ChatService::GetMsgHandler(int msgid){
    //日志记录
    auto it = _msgHandlerMap.find(msgid);
    if(it==_msgHandlerMap.end()){
        return [=](const TcpConnectionPtr& conn,json& js,Timestamp time){
            LOG_ERROR << "msg_id:"<<msgid<<" can not find handler!";
        };
    }else{
        return _msgHandlerMap[msgid];
    }
}








