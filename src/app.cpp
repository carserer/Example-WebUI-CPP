#include "app.hpp"
#include "vfs.h" // generated VFS header
#include <iostream>
#include <sstream>
#include <cmath>
#include <chrono>
#include <nlohmann/json.hpp>

App::App()
{
    // MIDDLEWARE VFS HANDLER
    window_.set_file_handler([](const char *filename, int *length) -> const void *
                             {
                                 if (strcmp(filename, "/") == 0)
                                 {
                                     filename = "/index.html";
                                 }

                                 return vfs(filename, length); });

    webui_oop::bind(window_, "buttonTestB", this, &App::buttonTestB);
    webui_oop::bind(window_, "checkboxTestB", this, &App::checkboxTestB);
    webui_oop::bind(window_, "sliderTestB", this, &App::sliderTestB);
    webui_oop::bind(window_, "sliderDoubleTestB", this, &App::sliderDoubleTestB);
    webui_oop::bind(window_, "buttonSaveCsvB", this, &App::buttonSaveCsvB);
}

void App::run(bool serverMode)
{
    webui::set_config(use_cookies, false);

    if (serverMode)
    {
        webui::set_config(multi_client, true);
        window_.set_port(8080);

        auto get_id = [&]() -> size_t
        {
            return *reinterpret_cast<size_t *>(&window_);
        };
        size_t id = get_id();
        const char *url = webui_start_server(id, "index.html");

        std::cout << "Server běží na: " << url << std::endl;
        std::cout << "Přístup přes IP: http://<tvoje-ip-adresa>:8080" << std::endl;
    }
    else
    {
        window_.show_browser("index.html", Chromium);
        // window_.show("index.html");
    }

    std::jthread worker(&App::sendDataLoop, this);
    webui::wait();
}

void App::buttonTestB(webui_oop::Event &e)
{
    std::cout << "buttonTestId was clicked." << std::endl;
    e.return_bool(true);
}

void App::checkboxTestB(webui_oop::Event &e)
{
    int value = e.get_bool();
    std::cout << "checkboxTestId: " << value << std::endl;
    e.return_bool(value);
}

void App::sliderTestB(webui_oop::Event &e)
{
    int value = e.get_int();
    std::cout << "sliderTestId: " << value << std::endl;
    e.return_int(value);
}

void App::sliderDoubleTestB(webui_oop::Event &e)
{
    int min = e.get_int(0);
    int max = e.get_int(1);
    std::cout << "sliderDoubleTestId: " << min << " - " << max << std::endl;
    std::string value = std::to_string(min) + ";" + std::to_string(max);
    e.return_string(value);
}

void App::sendDataLoop(std::stop_token stopToken)
{
    int x = 0;

    // Unlike in Python, you must stop every loop!
    while (!stopToken.stop_requested())
    {

        double y = std::sin(x * 0.1);

        Xvalues_.push_back(x);
        Yvalues_.push_back(y);
        x++;

        size_t start =
            (Xvalues_.size() > 1000) ? (Xvalues_.size() - 1000) : 0;

        nlohmann::json data;
        data["Xvalues"] = std::vector<int>(Xvalues_.begin() + start, Xvalues_.end());
        data["Yvalues"] = std::vector<double>(Yvalues_.begin() + start, Yvalues_.end());

        // dump() = JSON serialize
        std::string raw = data.dump();

        if (window_.is_shown())
        {
            window_.send_raw("chartTestUpdate", raw.data(), raw.size());
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void App::buttonSaveCsvB(webui_oop::Event &e)
{
    std::ostringstream output;

    output << "Xvalues,Yvalues\n";

    size_t count = std::min(Xvalues_.size(), Yvalues_.size());
    for (size_t i = 0; i < count; i++)
    {
        output << Xvalues_[i] << "," << Yvalues_[i] << "\n";
    }

    std::string csv = output.str();
    e.return_string(csv);
    std::cout << "buttonSaveCsvB was clicked. Data were saved to CSV." << std::endl;
}