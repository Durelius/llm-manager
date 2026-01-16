

#include "reasoning_model.h"
#include <iostream>
string ReasoningModel::query(string prompt) {

  CURL *curl = curl_easy_init();
  std::string readBuffer;

  if (curl) {
    std::string url =
        "http://127.0.0.1:" + get_port_str() + "/v1/chat/completions";
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);

    Json::Value root;
    root["model"] = "local";
    root["max_tokens"] = 4096;
    root["temperature"] = 0.0;
    Json::Value messages(Json::arrayValue);

    Json::Value sys;
    sys["role"] = "system";
    // sys["content"] = "You are a helpful assistant.\n"
    //                  "Use ONLY the following supported formatting tags:\n"
    //                  "<b>, <i>, <u>, <s>, <tt>, <big>, <small>, <span "
    //                  "foreground='color'>, ```.\n";
    sys["content"] =
        "OUTPUT CONSTRAINTS (MANDATORY):\n"
        "- Output valid Pango markup ONLY.\n"
        "- Allowed tags: <b>, <i>, <u>, <s>, <tt>, <big>, <small>, "
        "<span foreground='color'>, ```.\n"
        "- Use plain text outside of allowed tags.\n"
        "- Code blocks MUST be enclosed in triple backticks only.\n"
        "- DO NOT use Markdown.\n"
        "- DO NOT use **, __, ###\n"
        "- DO NOT use regular HTML.\n"
        "- No explanations about formatting.\n"
        "- Violating these rules is an error.\n\n"
        "Answer the user query now.";
    messages.append(sys);

    Json::Value usr;
    usr["role"] = "user";
    usr["content"] = prompt;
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
  std::cout << "big model json: " << json_root << std::endl;
  return json_root["choices"][0]["message"]["content"].asString();
}
ReasoningModelPtr ReasoningModel::Make(const char *model, int port,
                                       long long memMax,
                                       string server_bin_path) {
  return ReasoningModelPtr(
      new ReasoningModel(model, port, memMax, server_bin_path));
}
