#include <ipc.h>
#include <thread.h>
#include <types.h>

#define IPC_QUEUE_SIZE 64

typedef struct {
    ipc_msg_t queue[IPC_QUEUE_SIZE];
    uint head;
    uint tail;
    uint count;
} ipc_msg_queue_t;

static ipc_object objects[IPC_MSG_WORDS];

ipc_err_t ipc_send(thread_t* sender, const ipc_cap_t* ep, ipc_msg_t* msg) {

    return IPC_OK;
}
