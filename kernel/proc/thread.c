#include <thread.h>
#include <gdt.h>
#include <memory_paging.h>
#include <string.h>
#include <panic.h>
#include <timer.h>
#include <types.h>

extern void jump_to_frame(_regs_t* frame);

/* --- threads --- */
static thread_t  threads[MAX_THREADS];
static thread_t* current_thread = NULL;
static uint      thread_count   = 0;
static uint      next_tid       = 1;

/* --- queue --- */
static thread_t run_queue_head = {0};
static thread_t run_queue_tail = {0};
static uint     run_queue_len  = 0;


/* --- init ---*/
void sched_init(void) {
    memset(threads, 0, sizeof(threads));
    run_queue_head.next = &run_queue_tail;
    run_queue_head.prev = NULL;
    run_queue_tail.next = NULL;
    run_queue_tail.prev = &run_queue_head;
}

/* --- queue utils --- */
static void queue_push(thread_t* th) {
    th->next = &run_queue_tail;
    th->prev = run_queue_tail.prev;

    run_queue_tail.prev->next = th;
    run_queue_tail.prev = th;
    run_queue_len++;
}

static thread_t* queue_pop(void) {
    if(run_queue_len == 0) return NULL;

    thread_t* th = run_queue_head.next;
    th->prev->next = th->next;
    th->next->prev = th->prev;
    run_queue_len++;

    return th;
}

/* --- sched realisation --- */
thread_t* sched_next(void) {
    return queue_pop();
}

void sched_block(thread_t *th) {
    th->state = TH_BLOCKED;
}

void sched_wake(thread_t *th) {
    if(th->state == TH_BLOCKED) {
        th->state = TH_READY;
        queue_push(th);
    }
}

void sched_switch(_regs_t *frame) {
    if(!current_thread || !frame) return;

    current_thread->frame = frame;
    current_thread->state = TH_READY;

    thread_t* next = sched_next();
    if(!next) {
        current_thread->state = TH_RUNNING;
        return;
    }

    next->state = TH_RUNNING;
    current_thread = next;

    jump_to_frame(frame);
}

void sched_on_timer(_regs_t *reg) {
    if(!current_thread)
        return;

    current_thread->frame = (_regs_t*)reg;
    current_thread->state = TH_READY;

    thread_t* next = sched_next();
    if(next && next != current_thread) {
        next->state = TH_RUNNING;
        current_thread = next;
        sched_switch(current_thread->frame);
    }
}

void sched_on_syscall(_regs_t *reg) {
    if(!current_thread)
        return;

    current_thread->frame = (_regs_t*)reg;
    current_thread->state = TH_READY;

    thread_t* next = sched_next();
    if(next && next != current_thread) {
        next->state = TH_RUNNING;
        current_thread = next;
        sched_switch(current_thread->frame);
    }
}

void thread_exit(int code) {
    if(!current_thread)
        return;

    current_thread->exit_code = code;
    current_thread->state     = TH_FREE;
    thread_count--;
    sched_switch(NULL);
}

thread_t* thread_create(ullong entry, ullong cr3, ullong stack_top, int user) {
    if(!current_thread)
        return NULL;

    thread_t* th = NULL;
    for(uint i = 0; i < MAX_THREADS; ++i) {
        if(threads[i].state == TH_FREE) {
            th = &threads[i];
            break;
        }
    }
    if(!th)
        return NULL;

    memset(th, 0, sizeof(thread_t));

    ullong kstack = (ullong)alloc_pages(KSTACK_PAGES);
    if(!kstack)
        return NULL;

    ullong frame_phys = (ullong)alloc_pages(1);
    if(!frame_phys) {
        free_page((void*)kstack);
    }

    _regs_t* reg = (_regs_t*)frame_phys;
    memset(reg, 0, PAGE_SIZE);
    kstack += KSTACK_PAGES * PAGE_SIZE;

    reg->rsp = stack_top;
    reg->rip = entry;
    reg->cs  = GDT_USER_CODE | 3;
    reg->ss  = GDT_USER_DATA | 3;
    reg->rflags = 0x202;

    if(cr3) {
        vmm_switch(cr3);
    }

    th->frame      = reg;
    th->kstack_top = kstack;
    th->state      = TH_READY;
    th->tid        = next_tid++;
    thread_count++;

    queue_push(th);
    return th;
}
