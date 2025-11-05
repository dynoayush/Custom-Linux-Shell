#pragma once
#include <bits/stdc++.h>
#include <sys/types.h>
using namespace std;

struct Job {
    pid_t pid;
    string command;
    bool stopped;
    int id;
};

extern map<pid_t, Job> jobs;
extern int nextJobId;
extern pid_t foregroundPid;

void listJobs();
pid_t findJobById(int id);
void fg(int id);
void bg(int id);
