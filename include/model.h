#pragma once
#include <string>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
typedef std::string string;
class Model {

public:
  virtual ~Model();
  virtual string query(string prompt) = 0;

  int get_port() { return port; }
  string get_port_str() { return std::to_string(port); }
  string get_model() { return model; }

private:
  string model;
  string server_bin_path;
  int port;

protected:
  Model(string model, int port, long long memMax, string server_bin_path)
      : model(model), server_bin_path(server_bin_path), port(port) {

    pid_t pid = fork();
    if (pid != 0)
      return;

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

    execl(server_bin_path.c_str(), "llama-server", "--model", model.c_str(),
          "--port", portStr.c_str(), nullptr);

    _exit(1); // exec failed
  }
  static size_t write_callback(void *contents, size_t size, size_t nmemb,
                               void *userp) {
    ((std::string *)userp)->append((char *)contents, size * nmemb);
    return size * nmemb;
  }
};
