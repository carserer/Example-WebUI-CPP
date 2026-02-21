#pragma once

#include "webui.hpp"
#include <string>
#include <vector>
#include <thread>

class App
{
public:
    App();
    void run(bool serverMode);

private:
    webui::window window_;
    bool isServerMode = false;
    std::vector<int> Xvalues_;
    std::vector<double> Yvalues_;

    void buttonTestB(webui::window::event* e);
    void checkboxTestB(webui::window::event* e);
    void sliderTestB(webui::window::event* e);
    void sliderDoubleTestB(webui::window::event* e);
    void sendDataLoop(std::stop_token stopToken);
    void buttonSaveCsvB(webui::window::event* e);
};
