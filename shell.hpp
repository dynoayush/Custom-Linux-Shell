#pragma once
#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "jobs.hpp"
using namespace std;

bool executeCommand(vector<string> tokens);
void executePipeline(vector<vector<string>> cmds);
vector<string> split(const string &s);
vector<vector<string>> splitPipes(const vector<string> &tokens);
bool handleRedirection(vector<string> &cmd);
char **vecToArgs(const vector<string> &v);
