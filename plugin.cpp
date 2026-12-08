#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <string>
#include <vector>
#include <format>

namespace {
    void ReportPlugins() {
        auto* console = RE::ConsoleLog::GetSingleton();
        auto* dataHandler = RE::TESDataHandler::GetSingleton();
        if (!console || !dataHandler) {
            return;
        }

        int full_index = 0;
        int light_index = 1000;
        std::string str = "";

        for (auto* file : dataHandler->files) {
            const bool light = file->IsLight();
            const int mod_index = light ? light_index++ : full_index++;
            const char* kind = light ? "light" : "full";
            //SKSE::log::info("[{}] {} (id {})", kind, file->fileName, mod_index);
            SKSE::log::info("{};;-1;;{};;0;;0", file->fileName, mod_index);
            //console->Print("[%s] %s (id %d)", kind, file->fileName, mod_index);
            console->Print("%s;;-1;;%d;;0;;0", file->fileName, mod_index);
            str += std::string(file->fileName) + ";;-1;;" + std::to_string(mod_index) + ";;0;;0";
        }
        console->Print("%s", str.c_str());

    }

    std::vector<std::string> BuildEntries() { 
        std::vector<std::string> entries;
        auto* datahandler = RE::TESDataHandler::GetSingleton();
        if (!datahandler) {
            return entries;
        }

        int full_index = 0;
        int light_index = 1000;

        for (auto* file : datahandler->files) {
            const bool light = file->IsLight();
            const int mod_index = light ? light_index++ : full_index++;
            entries.push_back(std::format("{};;-1;;{};;0;;0", file->fileName, mod_index));
        
        }
        return entries;

    }
}

SKSEPluginLoad(const SKSE::LoadInterface* skse) {
    SKSE::Init(skse);

    SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message* message) {
        if (message->type == SKSE::MessagingInterface::kDataLoaded) {
            //ReportPlugins();
            
            auto* console = RE::ConsoleLog::GetSingleton();

            for (const auto& entry : BuildEntries()) {
                SKSE::log::info("{}", entry);
                console->Print("%s", entry.c_str());
            } 
        }
    });

    return true;
}