#include "gui.h"
#include <gtkmm.h>

int main(int argc, char *argv[]) {

  auto app = Gtk::Application::create("com.example.chatgui");
  ChatGUI window;
  return app->run(window);
}
