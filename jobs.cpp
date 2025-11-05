#include "jobs.hpp"
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

map<pid_t, Job> jobs;
int nextJobId = 1;
pid_t foregroundPid = -1;

void listJobs() {
    if (jobs.empty()) cout << "No jobs\n";
    else
        for (auto &j : jobs)
            cout << "[" << j.second.id << "] "
                 << (j.second.stopped ? "Stopped " : "Running ")
                 << j.second.command << " (PID " << j.second.pid << ")\n";
}

pid_t findJobById(int id) {
    for (auto &j : jobs) if (j.second.id == id) return j.second.pid;
    return -1;
}

void fg(int id) {
    pid_t pid = findJobById(id);
    if (pid == -1) { cerr << "fg: no such job\n"; return; }
    kill(pid, SIGCONT);
    foregroundPid = pid;
    int status;
    waitpid(pid, &status, WUNTRACED);
    foregroundPid = -1;
    if (WIFEXITED(status) || WIFSIGNALED(status)) jobs.erase(pid);
    else jobs[pid].stopped = true;
}

void bg(int id) {
    pid_t pid = findJobById(id);
    if (pid == -1) { cerr << "bg: no such job\n"; return; }
    kill(pid, SIGCONT);
    jobs[pid].stopped = false;
}
