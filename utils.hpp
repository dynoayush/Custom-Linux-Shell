#pragma once
#include <bits/stdc++.h>
using namespace std;

vector<string> split(const string &s);
vector<vector<string>> splitPipes(const vector<string> &tokens);
bool handleRedirection(vector<string> &cmd);
char **vecToArgs(const vector<string> &v);
