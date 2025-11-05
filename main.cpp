#include "shell.hpp"
#include "signals.hpp"
#include "jobs.hpp"

int main() {
    setupSignals();
    cout << "Supports: pipes, redirection, jobs, fg/bg, Ctrl+C/Z\n\n";

    string input;
    while (true) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        cout << cwd << " $ ";
        if (!getline(cin, input)) break;
        if (input.empty()) continue;
        auto tokens = split(input);
        if (!executeCommand(tokens)) break;
    }

    for (auto &j : jobs) {
        kill(j.second.pid, SIGTERM);
        waitpid(j.second.pid, nullptr, 0);
    }
    cout << "Exiting shell...\n";
}
