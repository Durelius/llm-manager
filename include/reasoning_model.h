
#pragma once
#include "model.h"
#include <memory>

#include <curl/curl.h>
#include <gtkmm.h>
#include <gtkmm/scrolledwindow.h>
#include <json/json.h>
class ReasoningModel;
typedef std::shared_ptr<ReasoningModel> ReasoningModelPtr;
class ReasoningModel : public Model {

public:
  static ReasoningModelPtr Make(const char *model, int port, long long memMax,
                                string server_bin_path);

  string query(string prompt);

protected:
  ReasoningModel(string model, int port, long long memMax,
                 string server_bin_path)
      : Model(model, port, memMax, server_bin_path) {}
};
