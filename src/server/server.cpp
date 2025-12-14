#include "chatserver.hpp"
#include <functional>
#include <string>
#include "json.hpp"
#include "chatservice.hpp"


using json = nlohmann::json;

ChatServer::ChatServer(EventLoop* loop,
            const InetAddress& listenAddr,
            const string& nameArg)
            :_server(loop,listenAddr,nameArg),_loop(loop){
    
    //注册连接回调
    _server.setConnectionCallback(std::bind(&ChatServer::onConnectCallback,this,_1));
    //注册消息回调
    _server.setMessageCallback(std::bind(&ChatServer::onMessageCallback,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3));

    //设置线程数量
    _server.setThreadNum(4);

}

//收到消息的回调函数
void ChatServer::onMessageCallback(const TcpConnectionPtr& conn,
                        Buffer* buffer,
                        Timestamp time){
    std::string buf = buffer->retrieveAllAsString();
    //反序列化
    json js = json::parse(buf);
    
    auto msgHandler = ChatService::instance().GetMsgHandler(js["msgid"].get<int>());
    
    msgHandler(conn,js,time);
}

//链接来的时候的回调函数
void ChatServer::onConnectCallback(const TcpConnectionPtr& conn){
    if(!conn->connected()){
        conn->shutdown();
    }

}

void ChatServer::start(){
    _server.start();
}

