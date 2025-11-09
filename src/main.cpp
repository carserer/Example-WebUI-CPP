#include "webui.hpp"
#include "webui_oop.hpp"
#include "vfs.h"
#include <string>
#include <iostream>

class App
{
public:
	App()
	{
		window_.set_file_handler(vfs);

		// Binding methods
		webui_oop::bind(window_, "increment_counter", this, &App::increment_counter);
		webui_oop::bind(window_, "bind_switch", this, &App::bind_switch);
		webui_oop::bind(window_, "Exit", this, &App::on_exit);
	}

	void run()
	{
		// window_.show_browser("index.html", Firefox);
		window_.show("index.html");
		webui::wait();
	}

private:
	webui::window window_;
	std::string name_ = "WebUI OOP";
	long long counter_ = 0;
	bool bind_switch_ = true;

	void increment_counter(webui::window::event *e)
	{
		// Zvýšit globální counter
		counter_++;
		std::cout << "Clicked" << std::endl;

		// Vrátit hodnotu zpět do JavaScriptu
		e->return_int(counter_);
	}

	void bind_switch(webui::window::event *e)
	{
		if (e->get_bool())
		{
			webui_oop::bind(window_, "increment_counter", this, &App::increment_counter);
		}
		else
		{
			webui_oop::unbind(window_, "increment_counter");
		}
		bind_switch_ = !bind_switch_;
		// Vrátit hodnotu zpět do JavaScriptu
		e->return_bool(bind_switch_);
	}

	void on_exit(webui::window::event *)
	{
		std::cout << "Clicked" << std::endl;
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
