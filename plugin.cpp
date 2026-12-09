#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <string>
#include <vector>
#include <format>
#include <algorithm>
#include <cctype>

namespace {

    struct PluginInfo {
        std::string name;
        int id;
    };

    std::string ToLower(std::string s) {
        std::ranges::transform(s, s.begin(), 
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return s;
    }

    std::vector<std::string> BuildEntries(int mode, const std::string& str) { 
        std::vector<std::string> entries;
        auto* datahandler = RE::TESDataHandler::GetSingleton();
        if (!datahandler) {
            return entries;
        }

        std::vector<PluginInfo> plugins;
        int full_index = 0;
        int light_index = 1000;
        const std::string needle = ToLower(str);

        for (auto* file : datahandler->files) {
            const bool light = file->IsLight();
            const int mod_index = light ? light_index++ : full_index++;

            const std::string name = file->fileName;
            if (!needle.empty() && ToLower(name).find(needle) == std::string::npos) continue;

            plugins.push_back({name, mod_index});
        }

        if (mode == 1) {
            std::ranges::reverse(plugins);
        } else if (mode == 2 || mode == 3) {
            std::ranges::sort(plugins, [mode](const PluginInfo& a, const PluginInfo& b) {
                return mode == 2 ? ToLower(a.name) < ToLower(b.name)
                                 : ToLower(a.name) > ToLower(b.name);
            });
        }

        for (const auto& p : plugins) {
            entries.push_back(std::format("{};;-1;;{};;0;;0", p.name, p.id));
        }
        if (!str.empty()) {
            entries.push_back("Search all items;;-1;;999;;0;;0");
        }

        return entries;

    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);

    SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message* message) {
        if (message->type == SKSE::MessagingInterface::kDataLoaded) {
            
            auto* console = RE::ConsoleLog::GetSingleton();

            for (const auto& entry : BuildEntries(0, "")) {
                SKSE::log::info("{}", entry);
                console->Print("%s", entry.c_str());
            } 
        }
    });

    return true;
}