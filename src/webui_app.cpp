#include "webui_app.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

WebUIApp::WebUIApp()
    : window_{}, index_{0}
{

    x_values_.reserve(1024);
    y_values_.reserve(1024);

    // Bind HTML element IDs to callbacks.
    // C++ wrapper: void window::bind(std::string_view, event::handler::callback_t)
    // where callback_t is void (*)(webui::window::event*). :contentReference[oaicite:2]{index=2}
    window_.bind("id_button", &WebUIApp::on_button);
    window_.bind("checkbox", &WebUIApp::on_checkbox);
    window_.bind("slider", &WebUIApp::on_slider);
    window_.bind("range_slider", &WebUIApp::on_range_slider);
    window_.bind("saveCsv", &WebUIApp::on_save_csv);

    // Předáme ukazatel na instanci do callbacků přes kontext.
    // C++ wrapper má: event::get_context() / window::set_context(...). :contentReference[oaicite:3]{index=3}
    window_.set_context("id_button", this);
    window_.set_context("checkbox", this);
    window_.set_context("slider", this);
    window_.set_context("range_slider", this);
    window_.set_context("saveCsv", this);
}

WebUIApp::~WebUIApp()
{
    running_ = false;
    if (sender_thread_.joinable())
    {
        sender_thread_.join();
    }
}

void WebUIApp::run()
{
    // Python:
    //   html_folder = os.path.join(os.path.dirname(__file__), "web")
    //   self.window.set_root_folder(html_folder)
    //
    // Tady použiju relativní "web" – pokud spouštíš binárku jinde,
    // stačí změnit na absolutní cestu.
    //
    // C++ wrapper: bool window::set_root_folder(std::string_view path) :contentReference[oaicite:4]{index=4}
    window_.set_root_folder("web");

    // Show "index.html" from the root folder
    // C++ wrapper: bool window::show(std::string_view content) – může být HTML string nebo cesta k souboru. :contentReference[oaicite:5]{index=5}
    window_.show("index.html");

    // Start background sender (equivalent to threading.Thread(..., daemon=True))
    running_ = true;
    sender_thread_ = std::thread(&WebUIApp::send_data, this);

    // Block until all windows are closed
    // C++ wrapper: webui::wait() :contentReference[oaicite:6]{index=6}
    webui::wait();

    // Graceful shutdown
    running_ = false;
    if (sender_thread_.joinable())
    {
        sender_thread_.join();
    }

    // Optional: free WebUI resources at the end.
    // C++ wrapper: webui::clean() – "Free all memory resources. Should be called only at the end." :contentReference[oaicite:7]{index=7}
    webui::clean();
}

void WebUIApp::send_data()
{
    using namespace std::chrono_literals;

    while (running_)
    {
        std::string json_payload;

        {
            std::lock_guard<std::mutex> lock(data_mutex_);

            long long x = index_;
            double y = std::sin(static_cast<double>(x) * 0.1);

            x_values_.push_back(x);
            y_values_.push_back(y);

            ++index_;

            const std::size_t max_points = 1000;
            if (x_values_.size() > max_points)
            {
                std::size_t extra = x_values_.size() - max_points;
                x_values_.erase(x_values_.begin(), x_values_.begin() + extra);
                y_values_.erase(y_values_.begin(), y_values_.begin() + extra);
            }

            // Build JSON equivalent to Python:
            // data = {'Xvalues': self.Xvalues[-1000:], 'Yvalues': self.Yvalues[-1000:]}
            std::ostringstream oss;
            oss << "{\"Xvalues\":[";
            for (std::size_t i = 0; i < x_values_.size(); ++i)
            {
                if (i > 0)
                {
                    oss << ",";
                }
                oss << x_values_[i];
            }
            oss << "],\"Yvalues\":[";
            for (std::size_t i = 0; i < y_values_.size(); ++i)
            {
                if (i > 0)
                {
                    oss << ",";
                }
                oss << y_values_[i];
            }
            oss << "]}";

            json_payload = oss.str();
        }

        // C++ wrapper window::send_raw(function, raw, size) :contentReference[oaicite:8]{index=8}
        if (!json_payload.empty())
        {
            window_.send_raw("updateData",
                             json_payload.data(),
                             json_payload.size());
        }

        std::this_thread::sleep_for(100ms);
    }
}

// --- Static callbacks (C++ wrapper: void callback(webui::window::event* e)) ---

void WebUIApp::on_button(webui::window::event *e)
{
    // Nemusíme sahat na instanci, Python verze jen loguje.
    std::cout << "Button was clicked\n";
    (void)e;
}

void WebUIApp::on_checkbox(webui::window::event *e)
{
    // e->get_bool() / e->return_bool(...) jsou přímo v webui::window::event. :contentReference[oaicite:9]{index=9}
    bool value = e->get_bool();
    std::cout << "Checkbox state: " << std::boolalpha << value << "\n";
    e->return_bool(value);
}

void WebUIApp::on_slider(webui::window::event *e)
{
    long long value = e->get_int();
    std::cout << "Slider value: " << value << "\n";
    e->return_int(value);
}

void WebUIApp::on_range_slider(webui::window::event *e)
{
    std::string raw = e->get_string();

    long long min_val = 0;
    long long max_val = 0;

    try
    {
        auto pos = raw.find(',');
        if (pos == std::string::npos)
        {
            throw std::runtime_error("Invalid format");
        }

        std::string a = raw.substr(0, pos);
        std::string b = raw.substr(pos + 1);

        min_val = std::stoll(a);
        max_val = std::stoll(b);
    }
    catch (const std::exception &ex)
    {
        std::cerr << "Failed to parse input: " << raw << " -> " << ex.what() << "\n";
        e->return_string("0,0");
        return;
    }

    if (min_val > max_val)
    {
        std::swap(min_val, max_val);
    }

    std::cout << "Double slider: " << min_val << " - " << max_val << "\n";

    std::ostringstream oss;
    oss << min_val << "," << max_val;
    e->return_string(oss.str());
}

void WebUIApp::on_save_csv(webui::window::event *e)
{
    // Najdeme instanci, se kterou tenhle event souvisí, přes kontext.
    auto *app = static_cast<WebUIApp *>(e->get_context());
    if (app == nullptr)
    {
        e->return_string("Xvalues,Yvalues\nNo data,\n");
        return;
    }

    std::ostringstream oss;
    oss << "Xvalues,Yvalues\n";

    {
        std::lock_guard<std::mutex> lock(app->data_mutex_);

        if (!app->x_values_.empty() &&
            app->x_values_.size() == app->y_values_.size())
        {

            for (std::size_t i = 0; i < app->x_values_.size(); ++i)
            {
                oss << app->x_values_[i] << "," << app->y_values_[i] << "\n";
            }
        }
        else
        {
            oss << "No data,\n";
        }
    }

    e->return_string(oss.str());
    std::cout << "Data saved to CSV\n";
}
