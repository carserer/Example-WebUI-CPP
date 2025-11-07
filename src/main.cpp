#include "webui.hpp"
#include "vfs.h"

void exit_app(webui::window::event* e) {
	webui::exit();
}

int main() {

	// Create new windows
	webui::window my_window;

	// Bind HTML element IDs with a C functions
	my_window.bind("Exit", exit_app);

	// Set a custom files handler
	my_window.set_file_handler(vfs);

	// Show a new window
	// webui_show_browser(MyWindow, "index.html", Chrome);
	my_window.show("index.html");


	webui::wait();
	return 0;
}

#if defined(_MSC_VER)
int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow) { return main(); }
#endif
