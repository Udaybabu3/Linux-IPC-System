#include "message_queue.h"
#include <stdexcept>
#include <fcntl.h>
#include <sys/stat.h>
#include <iostream>

MessageQueueIPC::MessageQueueIPC(const std::string& name, bool is_creator, long max_msgs)
    : mq_name(name), is_creator(is_creator), mq_desc((mqd_t)-1) {

    int flags = O_RDWR;
    if (is_creator) {
        flags |= O_CREAT | O_EXCL;
        
        struct mq_attr attr;
        attr.mq_flags = 0;
        attr.mq_maxmsg = max_msgs;
        attr.mq_msgsize = sizeof(Message);
        attr.mq_curmsgs = 0;

        mq_desc = mq_open(mq_name.c_str(), flags, 0666, &attr);
    } else {
        mq_desc = mq_open(mq_name.c_str(), flags);
    }

    if (mq_desc == (mqd_t)-1) {
        throw std::runtime_error("mq_open failed for " + mq_name);
    }
}

MessageQueueIPC::~MessageQueueIPC() {
    cleanup();
}

void MessageQueueIPC::cleanup() {
    if (mq_desc != (mqd_t)-1) {
        mq_close(mq_desc);
        mq_desc = (mqd_t)-1;
    }

    if (is_creator) {
        mq_unlink(mq_name.c_str());
    }
}

void MessageQueueIPC::send(const Message& msg) {
    if (mq_send(mq_desc, reinterpret_cast<const char*>(&msg), sizeof(Message), 0) == -1) {
        throw std::runtime_error("mq_send failed");
    }
}

Message MessageQueueIPC::receive() {
    Message msg;
    ssize_t bytes_read = mq_receive(mq_desc, reinterpret_cast<char*>(&msg), sizeof(Message), nullptr);
    if (bytes_read == -1) {
        throw std::runtime_error("mq_receive failed");
    }
    return msg;
}
