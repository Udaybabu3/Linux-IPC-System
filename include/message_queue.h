#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include "ipc_common.h"
#include <string>
#include <mqueue.h>

class MessageQueueIPC {
public:
    MessageQueueIPC(const std::string& name, bool is_creator, long max_msgs = 10);
    ~MessageQueueIPC();

    void send(const Message& msg);
    Message receive();

private:
    std::string mq_name;
    bool is_creator;
    mqd_t mq_desc;

    void cleanup();
};

#endif // MESSAGE_QUEUE_H
