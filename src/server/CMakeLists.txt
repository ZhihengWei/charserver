# 当前目录下的所有可执行文件
aux_source_directory(. SRC_LIST)
aux_source_directory(./db DB_LIST)



# 指定生成可执行文件
add_executable(ChatServer ${SRC_LIST} ${DB_LIST})

# 链${SRC_LIST}接muduo库
target_link_libraries(ChatServer muduo_net muduo_base mysqlclient pthread)