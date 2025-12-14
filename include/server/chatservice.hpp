#ifndef CHATSERVICE_H
#define CHATSERVICE_H
#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<unordered_map>
#include<functional>
#include "json.hpp"
#include "public.hpp"
#include "usermodel.hpp"

using namespace muduo;
using namespace muduo::net;


using json = nlohmann::json;
using MsgHandler = std::function<void(const TcpConnectionPtr&,json&,Timestamp)>;

class ChatService{
public:
    static ChatService& instance();
    MsgHandler GetMsgHandler(int msgid);
    
private:
    ChatService();
    void login(const TcpConnectionPtr& conn,json& js,Timestamp time);
    void reg(const TcpConnectionPtr& conn,json& js,Timestamp time);
    std::unordered_map<int,MsgHandler> _msgHandlerMap;

    //数据操作类
    UserModel _userModel;
};

#endif