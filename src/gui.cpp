#include "gui.h"
#include "gdkmm/rgba.h"
#include "llm_server.h"
#include "reasoning_model.h"
#include "refine_model.h"
#include <chrono>
#include <cstdlib>
#include <curl/curl.h>
#include <gtkmm.h>
#include <gtkmm/scrolledwindow.h>
#include <iostream>
#include <json/json.h>
#include <thread>
struct Segment {
  bool is_code;
  std::string text;
};

std::vector<Segment> split_segments(const std::string &input) {
  std::vector<Segment> segments;
  size_t pos = 0;
  bool in_code = false;

  while (true) {
    size_t next = input.find("```", pos);
    if (next == std::string::npos) {
      segments.push_back({in_code, input.substr(pos)});
      break;
    }
    segments.push_back({in_code, input.substr(pos, next - pos)});
    in_code = !in_code;
    pos = next + 3;
  }
  return segments;
}
ChatGUI::ChatGUI() {
  set_title("ChatGui");
  set_default_size(600, 400);

  // Start Prompt Refiner (smaller model) on port 8091
  refine_model = RefineModel::Make(
      "/home/durelius/models/smollm2-1.7b-instruct-q4_k_m.gguf", 8091, 3,
      "/home/durelius/code/llama.cpp/build/bin/llama-server");
  reasoning_model = ReasoningModel::Make(
      "/home/durelius/models/qwen3-14b-q4_k_m.gguf", 8092, 10,
      "/home/durelius/code/llama.cpp/build/bin/llama-server");

  add(m_vbox);
  auto scrolled_window = Gtk::make_managed<Gtk::ScrolledWindow>();
  scrolled_window->add(m_text_view);
  m_vbox.pack_start(*scrolled_window, Gtk::PACK_EXPAND_WIDGET);
  m_text_view.set_editable(false);
  // Create a new text
  // tagm_text_view.get_buffer()->get_tag_table()->add(blue_tag);m_text_view.get_buffer()->get_tag_table()->add(blue_tag);
  blue_tag = Gtk::TextTag::create();
  // blue_tag->property_foreground() = "blue";
  Gdk::RGBA light_sky_blue;
  if (!light_sky_blue.set("#87CEFA")) {
    std::cerr << "Failed to parse color\n";
  }
  blue_tag->property_foreground_rgba() = light_sky_blue;
  m_text_view.get_buffer()->get_tag_table()->add(blue_tag);
  code_tag = Gtk::TextTag::create("code");
  code_tag->property_family() = "monospace";
  code_tag->property_background() = "#1e1e1e";
  code_tag->property_foreground() = "#d4d4d4";
  code_tag->property_left_margin() = 10;
  code_tag->property_right_margin() = 10;

  m_text_view.get_buffer()->get_tag_table()->add(code_tag);
  auto hbox =
      Gtk::make_managed<Gtk::Box>(Gtk::Orientation::ORIENTATION_HORIZONTAL);
  m_entry.signal_activate().connect(
      sigc::mem_fun(*this, &ChatGUI::on_send_clicked));
  hbox->pack_start(m_entry, Gtk::PACK_EXPAND_WIDGET);
  hbox->pack_start(m_send_button, Gtk::PACK_SHRINK);
  m_vbox.pack_start(*hbox, Gtk::PACK_SHRINK);

  m_send_button.signal_clicked().connect(
      sigc::mem_fun(*this, &ChatGUI::on_send_clicked));

  show_all_children();
}

void ChatGUI::on_send_clicked() {
  std::string user_input = m_entry.get_text();
  m_entry.set_text("");
  if (user_input.empty())
    return;
  m_send_button.set_sensitive(false);
  std::thread([this, user_input]() mutable {
    std::string prompt = user_input;
    if (prompt.length() < 100) {
      prompt = refine_query_model(prompt, 8091);
      prompt += " (" + user_input + ")";
    }

    Glib::RefPtr<Gtk::TextMark> start_mark, end_mark;

    Glib::signal_idle().connect_once([this, prompt, &start_mark, &end_mark]() {
      auto buffer = m_text_view.get_buffer();

      buffer->insert_with_tag(buffer->end(), "> " + prompt + "\n", blue_tag);

      auto iter = buffer->end();
      start_mark = buffer->create_mark(iter);

      buffer->insert(iter, "loading...\n\n");
      end_mark = buffer->create_mark(buffer->end());
    });

    std::string result = query_model(prompt, 8092);

    Glib::signal_idle().connect_once([this, start_mark, end_mark, result]() {
      auto buffer = m_text_view.get_buffer();
      buffer->erase(buffer->get_iter_at_mark(start_mark),
                    buffer->get_iter_at_mark(end_mark));
      // buffer->insert_markup(buffer->get_iter_at_mark(start_mark),
      //                       result + "\n\n");
      auto segments = split_segments(result);

      for (const auto &seg : segments) {
        if (seg.is_code)
          buffer->insert_with_tag(buffer->end(), seg.text + "\n", code_tag);
        else
          buffer->insert_markup(buffer->end(), seg.text);
      }
      buffer->insert(buffer->end(), "\n\n");
      m_send_button.set_sensitive(false);
    });
  }).detach();
}
