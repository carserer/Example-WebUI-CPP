#pragma once

#include "webui.hpp"
#include "webui_oop.hpp"
#include <string>
#include <vector>
#include <thread>

class App
{
public:
    App();
    void run();

private:
    webui::window window_;
    std::vector<int> Xvalues_;
    std::vector<double> Yvalues_;

    void buttonTestB(webui_oop::Event &e);
    void checkboxTestB(webui_oop::Event &e);
    void sliderTestB(webui_oop::Event &e);
    void sliderDoubleTestB(webui_oop::Event &e);
    void sendDataLoop(std::stop_token stopToken);
    void buttonSaveCsvB(webui_oop::Event &e);
};
