#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESS_NAME  16
#define MAX_PROCESS_COUNT 8
typedef enum {
	NONE,
	DEAD,
	SLEEP,
	RUN,
	WAIT
} process_state_t;

typedef struct {
	char            name[MAX_PROCESS_NAME];
	unsigned int    pid;
	process_state_t state;
} process_t;

int startproc(const char* name);
int kill_process(int pid);
process_t* get_process(int pid);
#endif // PROCESS_H
