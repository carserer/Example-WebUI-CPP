#pragma once

#include "webui.hpp"
#include <string>

class App
{
public:
    App();
    void run();

private:
    webui::window window_;
    std::string name_ = "WebUI OOP";
    long long counter_ = 0;
    bool bind_switch_ = true;

    void increment_counter(webui::window::event *e);
    void bind_switch(webui::window::event *e);
    void on_exit(webui::window::event *e);
};
