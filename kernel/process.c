#include <process.h>
#include <app.h>
#include <string.h>

static process_t procs[MAX_PROCESS_COUNT];
static unsigned int next_pid = 0;

int startproc(const char* name) {
    if(!name || !*name || next_pid + 1 > MAX_PROCESS_COUNT) {
        return 1;
    }

    process_t* proc = &procs[next_pid];
    proc->pid = next_pid++;
    proc->state = WAIT;
    strcpy(proc->name,strrchr(name, '/'));

    startapp(name);
	return 0;
}
