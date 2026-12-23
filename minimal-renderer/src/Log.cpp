//
// Created by benjoe on 18/12/2026.
//
#include "Log.h"
#include <deque>

#include <iostream>
#include <ctime>
#include <fstream>

#include "vendor/imgui/imgui.h"

namespace {


    constexpr std::size_t k_max_entries = 500;
    std::deque<Log::Entry> entries;
    std::ofstream log_file(SAVED_DIR "/logs/renderer.log");
}

namespace Log {

    void Add(const Entry& entry) {
        if (entry.level < log_level) return;

        // get time
        std::time_t now = std::time(nullptr);
        tm *time_info = std::localtime(&now);
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", time_info);

        const std::string line = std::format("[{}] [{}] [{}] {}\n", timestamp,ToString(entry.level), entry.group.group_name, entry.message);
        auto &out = entry.level >= Level::WARNING ? std::cerr : std::cout;
        out << line;
        log_file << line << std::flush; // flushed so the last lines survive a crash

        entries.push_back(entry);
        if (entries.size() > k_max_entries) { entries.pop_front(); }
    }

    void Clear() { entries.clear(); }

    void Draw() {
        //TODO
        ImGui::Begin("Log");
        if (ImGui::Button("Clear")) {
            Clear();
        }
        ImGui::BeginChild("entries");
        for (auto &entry : entries) {
            std::string line = std::format("[{}] [{}]: {}", ToString(entry.level), entry.group.group_name, entry.message);

            if (entry.level == Level::WARNING) {
                ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.2f, 1.0f), "%s", line.c_str());
            }
            else if (entry.level == Level::ERROR || entry.level == Level::CRITICAL) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "%s", line.c_str());
            }
            else {
                ImGui::Text("%s", line.c_str());
            }
        }
        // auto scroll log
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
            ImGui::SetScrollHereY(1.0f);
        }
        ImGui::EndChild();
        ImGui::End();

    }
}
