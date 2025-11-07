#include "webui.hpp"
#include "webui_oop.hpp"
#include "vfs.h"
#include <string>

class App
{
public:
	App()
	{
		window_.set_file_handler(vfs);

		// Member method
		webui_oop::bind_method(window_, "Exit", this, &App::on_exit);

		// Lambda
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
	std::string name_ = "WebUI OOP";

	void on_exit(webui::window::event *)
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
