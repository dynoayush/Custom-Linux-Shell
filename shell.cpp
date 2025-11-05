#include "shell.hpp"
#include "jobs.hpp"

void executePipeline(vector<vector<string>> cmds) {
    int n = cmds.size();
    int pipes[2 * (n - 1)];
    for (int i = 0; i < n - 1; i++) pipe(pipes + 2 * i);

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            if (i > 0) dup2(pipes[(i - 1) * 2], STDIN_FILENO);
            if (i < n - 1) dup2(pipes[i * 2 + 1], STDOUT_FILENO);
            for (int j = 0; j < 2 * (n - 1); j++) close(pipes[j]);
            if (!handleRedirection(cmds[i])) exit(1);
            char **args = vecToArgs(cmds[i]);
            execvp(args[0], args);
            perror("execvp");
            exit(1);
        }
    }
    for (int i = 0; i < 2 * (n - 1); i++) close(pipes[i]);
    for (int i = 0; i < n; i++) wait(nullptr);
}

bool executeCommand(vector<string> tokens) {
    if (tokens.empty()) return true;
    bool background = (tokens.back() == "&");
    if (background) tokens.pop_back();

    string cmd = tokens[0];
    if (cmd == "exit") return false;
    if (cmd == "cd") {
        if (tokens.size() < 2) cerr << "cd: missing argument\n";
        else if (chdir(tokens[1].c_str()) != 0) perror("cd");
        return true;
    }
    if (cmd == "jobs") { listJobs(); return true; }
    if (cmd == "fg") { fg(tokens.size() > 1 ? stoi(tokens[1]) : 1); return true; }
    if (cmd == "bg") { bg(tokens.size() > 1 ? stoi(tokens[1]) : 1); return true; }
    if (cmd == "kill") {
        if (tokens.size() < 2) cerr << "kill: missing job id\n";
        else {
            pid_t pid = findJobById(stoi(tokens[1]));
            if (pid > 0) { kill(pid, SIGTERM); jobs.erase(pid); }
        }
        return true;
    }

    auto cmds = splitPipes(tokens);
    if (cmds.size() > 1) {
        pid_t pid = fork();
        if (pid == 0) { executePipeline(cmds); exit(0); }
        if (background) jobs[pid] = {pid, cmd, false, nextJobId++};
        else waitpid(pid, nullptr, 0);
        return true;
    }

    pid_t pid = fork();
    if (pid == 0) {
        if (!handleRedirection(cmds[0])) exit(1);
        char **args = vecToArgs(cmds[0]);
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        if (background) jobs[pid] = {pid, cmd, false, nextJobId++};
        else {
            foregroundPid = pid;
            int status;
            waitpid(pid, &status, WUNTRACED);
            foregroundPid = -1;
            if (WIFSTOPPED(status))
                jobs[pid] = {pid, cmd, true, nextJobId++};
        }
    }
    return true;
}
