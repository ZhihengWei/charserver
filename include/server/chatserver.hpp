#ifndef CHATSERVER_H
#define CHATSERVER_H

#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>

using namespace muduo::net;
using namespace muduo;

class ChatServer{
public:
    ChatServer(EventLoop* loop,
            const InetAddress& listenAddr,
            const string& nameArg);

    void start();
private:
    TcpServer _server;
    EventLoop* _loop;

    void onConnectCallback(const TcpConnectionPtr&);
    void onMessageCallback(const TcpConnectionPtr&,
                            Buffer*,
                            Timestamp);
};


#endif