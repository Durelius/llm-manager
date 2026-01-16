#pragma once
#include "model.h"
#include <memory>

#include <curl/curl.h>
#include <gtkmm.h>
#include <gtkmm/scrolledwindow.h>
#include <json/json.h>
#include <vector>
class RefineModel;
typedef std::shared_ptr<RefineModel> RefineModelPtr;
class RefineModel : public Model {

public:
  static RefineModelPtr Make(const char *model, int port, long long memMax,
                             string server_bin_path);

  string query(string prompt);

private:
  std::vector<string> history;

protected:
  RefineModel(string model, int port, long long memMax, string server_bin_path)
      : Model(model, port, memMax, server_bin_path) {}
};
