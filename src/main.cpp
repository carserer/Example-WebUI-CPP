#include "webui.hpp"
#include "webui_oop.hpp"
#include "vfs.h"
#include <string>

class App
{
public:
	App()
		: name_("WebUI-OOP")
	{

		// VFS handler
		window_.set_file_handler(vfs);

		// Exit tlačítko -> metoda instance
		webui_oop::bind_method(window_, "Exit", this, &App::on_exit);

		// Např. tlačítko SayHello -> lambda s this
		webui_oop::bind_lambda(window_, "SayHello",
							   [this](webui::window::event *e)
							   {
								   e->return_string("Hi, I'm " + name_ + "!");
							   });
	}

	void run()
	{
		window_.show("index.html");
		webui::wait();
	}

private:
	webui::window window_;
	std::string name_;

	void on_exit(webui::window::event * /*e*/)
	{
		webui::exit();
	}
};

int main()
{
	App app;
	app.run();
	return 0;
}

#if defined(_MSC_VER)
int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow) { return main(); }
#endif
