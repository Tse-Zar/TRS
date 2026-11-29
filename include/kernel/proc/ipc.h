#ifndef IPC_H
#define IPC_H

#include <thread.h>

#define IPC_MSG_MAX  128        // bytes


#define IPC_SEND      (1U << 0)
#define IPC_RECEIVE   (1U << 1)
#define IPC_GRANT     (1U << 2)

typedef ulong word_t;

typedef enum {
    IPC_ENDPOINT = 0,
    IPC_NOTIFICATION,
    IPC_TCB                 // thread control block
} ipc_type_t;

typedef enum {
    IPC_ERR_NOENT  = -5,
    IPC_ERR_RIGTHS = -4,
    IPC_ERR_TYPE,
    IPC_ERR_GEN,
    IPC_ERR_LEN,
    IPC_ERR_DEAD,
    IPC_OK = 0
} ipc_err_t;

typedef struct {
    word_t msg_regs[IPC_MSG_WORDS - 1];  // fastpath
    word_t label;
} ipc_msg_t;

typedef struct {
    ipc_msg_t msg;
    uint      sender_rid;
    uint      has_data;
    ullong    data_len;
} ipc_queue_entry_t;

typedef struct {
    ipc_type_t type;
    uint       gen;                 // generation for use-after-free

} ipc_object;

typedef struct {
    ipc_object* obj;
    uint        gen;
    uint        rights;
    word_t      badge;
} ipc_cap_t;


ipc_err_t ipc_send(thread_t* sender, const ipc_cap_t* ep, ipc_msg_t* msg);
ipc_err_t ipc_recv(thread_t* receiver, const ipc_cap_t* ep, ipc_msg_t* out, word_t* badge_out);
ipc_err_t ipc_reply_recv(thread_t* caller, const ipc_cap_t* reply, const ipc_cap_t* ep, const ipc_msg_t* next, word_t* badge_out);
ipc_err_t ipc_call(thread_t* caller, const ipc_cap_t* ep, ipc_msg_t* msg);

ipc_err_t ipc_signal(thread_t* th, const ipc_cap_t* noti);
ipc_err_t ipc_wait(thread_t* th, const ipc_cap_t* noti, word_t* out);
ipc_err_t ipc_poll(thread_t* th, const ipc_cap_t* noti, word_t* out);

#endif // IPC_H
