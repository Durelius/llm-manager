#ifndef GUI_H
#define GUI_H

#include "reasoning_model.h"
#include "refine_model.h"
#include <gtkmm.h>
#include <string>
class ChatGUI : public Gtk::Window {
public:
  ChatGUI();

private:
  Gtk::Box m_vbox{Gtk::ORIENTATION_VERTICAL, 5};
  Gtk::Entry m_entry;                // user input
  Gtk::Button m_send_button{"Send"}; // send button
  Gtk::TextView m_text_view;         // output
  Glib::RefPtr<Gtk::TextTag> blue_tag;
  Glib::RefPtr<Gtk::TextTag> code_tag;
  void on_send_clicked();
  std::string refine_query_model(const std::string &prompt, int port);
  std::string query_model(const std::string &prompt, int port);
  RefineModelPtr refine_model;
  ReasoningModelPtr reasoning_model;
};

#endif
