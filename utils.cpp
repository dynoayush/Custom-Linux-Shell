#include "utils.hpp"
#include <fcntl.h>
#include <unistd.h>

vector<string> split(const string &s) {
    vector<string> tokens;
    string token;
    istringstream iss(s);
    while (iss >> token) tokens.push_back(token);
    return tokens;
}

vector<vector<string>> splitPipes(const vector<string> &tokens) {
    vector<vector<string>> cmds(1);
    for (auto &t : tokens) {
        if (t == "|") cmds.push_back({});
        else cmds.back().push_back(t);
    }
    return cmds;
}

bool handleRedirection(vector<string> &cmd) {
    for (size_t i = 0; i < cmd.size();) {
        if (cmd[i] == ">" || cmd[i] == ">>" || cmd[i] == "<") {
            if (i + 1 >= cmd.size()) {
                cerr << "Syntax error near redirection\n";
                return false;
            }
            int fd;
            if (cmd[i] == ">")
                fd = open(cmd[i + 1].c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            else if (cmd[i] == ">>")
                fd = open(cmd[i + 1].c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
            else
                fd = open(cmd[i + 1].c_str(), O_RDONLY);
            if (fd < 0) { perror("open"); return false; }
            if (cmd[i] == "<") dup2(fd, STDIN_FILENO);
            else dup2(fd, STDOUT_FILENO);
            close(fd);
            cmd.erase(cmd.begin() + i, cmd.begin() + i + 2);
        } else i++;
    }
    return true;
}

char **vecToArgs(const vector<string> &v) {
    char **args = new char *[v.size() + 1];
    for (size_t i = 0; i < v.size(); i++) args[i] = strdup(v[i].c_str());
    args[v.size()] = nullptr;
    return args;
}
