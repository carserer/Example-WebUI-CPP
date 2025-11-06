#pragma once

#include <atomic>
#include <mutex>
#include <thread>
#include <vector>

// WebUI C++ wrapper
#include "webui.hpp"

// C++ translation of the Python WebUIApp class.
class WebUIApp
{
public:
    WebUIApp();
    ~WebUIApp();

    void run();

private:
    // Underlying WebUI window (C++ wrapper)
    webui::window window_;

    // Data buffers (equivalent to self.Xvalues / self.Yvalues)
    std::vector<long long> x_values_;
    std::vector<double> y_values_;

    long long index_; // equivalent to self._i
    std::atomic<bool> running_{false};
    std::thread sender_thread_;
    std::mutex data_mutex_;

    // Background data sender (equivalent to send_data)
    void send_data();

    // Static callbacks for WebUI bindings
    static void on_button(webui::window::event *e);
    static void on_checkbox(webui::window::event *e);
    static void on_slider(webui::window::event *e);
    static void on_range_slider(webui::window::event *e);
    static void on_save_csv(webui::window::event *e);
};
