#include "signals.hpp"
#include "jobs.hpp"
#include <iostream>
#include <signal.h>
#include <sys/wait.h>

void sigchldHandler(int) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED)) > 0) {
        if (jobs.count(pid)) {
            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                cout << "\n[" << jobs[pid].id << "] Done " << jobs[pid].command << endl;
                jobs.erase(pid);
            } else if (WIFSTOPPED(status)) {
                jobs[pid].stopped = true;
                cout << "\n[" << jobs[pid].id << "] Stopped " << jobs[pid].command << endl;
            } else if (WIFCONTINUED(status)) {
                jobs[pid].stopped = false;
            }
        }
    }
}

void sigintHandler(int) {
    if (foregroundPid > 0) kill(foregroundPid, SIGINT);
}

void sigtstpHandler(int) {
    if (foregroundPid > 0) kill(foregroundPid, SIGTSTP);
}

void setupSignals() {
    signal(SIGCHLD, sigchldHandler);
    signal(SIGINT, sigintHandler);
    signal(SIGTSTP, sigtstpHandler);
}
