#pragma once

#include <string>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
class LLM_Server {
public:
  LLM_Server(const char *model, int port, long long memMax)
      : model(model), port(port) {

    pid_t pid = fork();
    if (pid == 0) {
      // Child process

      // Limit memory (e.g. 16 GB)
      rlimit mem{};
      mem.rlim_cur = mem.rlim_max = memMax * 1024 * 1024 * 1024;
      setrlimit(RLIMIT_AS, &mem);

      // Limit CPU time (seconds)
      rlimit cpu{};
      cpu.rlim_cur = cpu.rlim_max = 300;
      setrlimit(RLIMIT_CPU, &cpu);

      // Lower priority
      nice(10);

      std::string portStr = std::to_string(port);

      execl("/home/durelius/code/llama.cpp/build/bin/llama-server",
            "llama-server", "--model", model, "--port", portStr.c_str(),
            nullptr);

      _exit(1); // exec failed
    }
  }
  int get_port() { return port; }
  std::string get_model() { return model; }

private:
  std::string model;
  int port;
};
