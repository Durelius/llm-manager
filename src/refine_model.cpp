#include "refine_model.h"
#include <iostream>
string RefineModel::query(string prompt) {

  if (prompt.length() < 150)
    return prompt;

  CURL *curl = curl_easy_init();
  std::string readBuffer;

  if (curl) {
    std::string url =
        "http://127.0.0.1:" + get_port_str() + "/v1/chat/completions";
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);

    Json::Value root;
    root["model"] = "local";
    root["max_tokens"] = 32;
    root["temperature"] = 0.0;
    Json::Value messages(Json::arrayValue);

    Json::Value sys;
    sys["role"] = "system";
    sys["content"] =
        "You are a smart LLM prompt rewriter. Convert the user's short input "
        "into a single, clear question suitable for a local LLM. Do not "
        "answer the question. Output exactly one line, plain text only, no "
        "explanations or extra formatting.";

    messages.append(sys);

    Json::Value usr;
    usr["role"] = "user";
    usr["content"] = prompt;
    for (size_t i = 0; i < history.size(); i++) {
    }
    messages.append(usr);

    root["messages"] = messages;

    Json::StreamWriterBuilder writer;
    std::string json_data = Json::writeString(writer, root);

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_data.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK)
      std::cerr << "CURL error: " << curl_easy_strerror(res) << "\n";

    curl_easy_cleanup(curl);
  }

  Json::CharReaderBuilder reader;
  Json::Value json_root;
  std::string errs;
  std::istringstream s(readBuffer);

  if (!Json::parseFromStream(reader, s, &json_root, &errs)) {
    std::cerr << "error parsing json: " << errs << std::endl;
    return "Error parsing JSON: " + errs;
  }

  std::cout << "small model json: " << json_root << std::endl;
  prompt = json_root["choices"][0]["message"]["content"].asString() + " (" +
           prompt + ")";
  history.push_back(prompt);
  return prompt;
}
RefineModelPtr RefineModel::Make(const char *model, int port, long long memMax,
                                 string server_bin_path) {
  return RefineModelPtr(new RefineModel(model, port, memMax, server_bin_path));
}
