#include "app.hpp"
#include "webui_oop.hpp"
#include "vfs.h" // generated VFS header
#include <iostream>

App::App()
{
    window_.set_file_handler(vfs);

    webui_oop::bind(window_, "increment_counter", this, &App::increment_counter);
    webui_oop::bind(window_, "bind_switch", this, &App::bind_switch);
    webui_oop::bind(window_, "Exit", this, &App::on_exit);
}

void App::run()
{
    // window_.show_browser("index.html", Firefox);
    window_.show("index.html");
    webui::wait();
}

void App::increment_counter(webui::window::event *e)
{
    counter_++;
    std::cout << "Clicked" << std::endl;
    e->return_int(counter_);
}

void App::bind_switch(webui::window::event *e)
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
    e->return_bool(bind_switch_);
}

void App::on_exit(webui::window::event *)
{
    std::cout << "Clicked" << std::endl;
    webui::exit();
}
