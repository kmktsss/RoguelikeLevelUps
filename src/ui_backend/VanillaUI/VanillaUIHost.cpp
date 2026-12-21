#include "VanillaUIHost.h"

#include <algorithm>
#include <format>
#include <utility>
#include <vector>

#include "PerksHandler.h"
#include "SettingsLoader.h"
#include "TranslationManager.h"

namespace {
    RE::IMessageBoxCallback* g_openCallback = nullptr;

    constexpr std::size_t kMaxPerks = 4;

    bool IsOurBoxOnTop() {
        const auto* data = RE::MessageBoxMenu::GetCurrentMessageBoxData();
        return g_openCallback && data && data->callback.get() == g_openCallback;
    }

    void NotifyMinimized() {
        const auto notification_m = TranslationManager::Translate("VanillaUIHostNotification");
        const auto key = SettingsLoader::GetKeyNameOpenCloseMenu();

        const auto message = std::vformat(notification_m, std::make_format_args(key));

        RE::SendHUDMessage::ShowHUDMessage(message.c_str());
    }

    class PerkSelectionCallback : public RE::IMessageBoxCallback {
    public:
        void operator()(std::uint8_t buttonIndex) override {
            g_openCallback = nullptr;

            const auto index = static_cast<std::size_t>(buttonIndex);

            if (index >= VanillaUIHost::g_pendingPerks.size()) {
                VanillaUIHost::ClosePerkSelectionMenu();
                NotifyMinimized();
                return;
            }

            VanillaUIHost::ApplySelectedPerk(static_cast<int>(index));
        }
    };
    std::string TruncateDescription(const std::string& text, std::size_t maxLength = 100) {
        if (text.length() <= maxLength) {
            return text;
        }

        auto pos = text.rfind(' ', maxLength - 3);

        if (pos == std::string::npos) {
            pos = maxLength - 3;
        }

        return text.substr(0, pos) + "...";
    }
}

std::vector<RE::BGSPerk*> VanillaUIHost::g_pendingPerks;

void VanillaUIHost::Init() {}

void VanillaUIHost::OpenPerkSelectionMenu(std::vector<RE::BGSPerk*> chosenPerks) {
    if (chosenPerks.empty()) {
        return;
    }

    if (chosenPerks.size() > kMaxPerks) {
        chosenPerks.resize(kMaxPerks);
    }

    g_pendingPerks = std::move(chosenPerks);

    auto schools = PerksHandler::GetAVFullNames();
    auto perkSelectionTitle = TranslationManager::Translate("perkSelectionTitle");
    auto availablePoints = TranslationManager::Translate("availablePoints");
    std::string message =
        std::format("{}\n{}: {}\n\n", perkSelectionTitle, availablePoints, static_cast<int>(PerksHandler::GetPlayerPerkCount()));

    for (std::size_t i = 0; i < g_pendingPerks.size(); ++i) {
        const auto perkData = PerksHandler::GetPerkData(g_pendingPerks[i]);

        const auto rank =
            perkData.maxRank > 1 ? std::format(" ({}/{})", perkData.thisRank, perkData.maxRank) : std::string{};

        message += std::format("{}. {}{} - {} [{}] - {}\n\n", i + 1, perkData.name, rank, schools[perkData.actorValue],
                               perkData.cost, TruncateDescription(perkData.description,100));
    }

    auto* data = RE::UIMessageDataFactory::Create<RE::MessageBoxData>();
    if (!data) {
        logger::error("Failed to create MessageBoxData");
        return;
    }

    data->bodyText = message;

    for (std::size_t i = 0; i < g_pendingPerks.size(); ++i) {
        const auto buttonText = std::to_string(i + 1);
        data->buttonText.push_back(RE::BSString(buttonText.c_str()));
    }
    const auto hide_text = TranslationManager::Translate("VanillaUIHostHide");
    data->buttonText.push_back(RE::BSString(hide_text));

    data->buttonPressOffset = 0;
    data->isCancellable = false;
    data->cancelButtonIndex = static_cast<std::int32_t>(g_pendingPerks.size());

    // Callback
    data->callback = RE::BSTSmartPointer<RE::IMessageBoxCallback>(new PerkSelectionCallback());
    g_openCallback = data->callback.get();

    // Show MessageBox
    RE::MessageBoxMenu::QueueMessage(data);
}

void VanillaUIHost::OnKeyDown() {
    if (IsOurBoxOnTop()) {
        RE::MessageBoxMenu::SelectOption(static_cast<std::int32_t>(g_pendingPerks.size()));
        return;
    }

    auto* ui = RE::UI::GetSingleton();
    if (!ui || ui->GameIsPaused()) {
        return;
    }

    if (PerksHandler::GetPlayerPerkCount() > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection());
    }
}

void VanillaUIHost::OnRevert() { ClosePerkSelectionMenu(); }

void VanillaUIHost::OnLoad() {
    if (PerksHandler::GetPlayerPerkCount() > 0 && !PerksHandler::GeneratePRandomPerkSelection().empty()) {
        NotifyMinimized();
    }
}

void VanillaUIHost::OnStatsMenuClosed() {
    const auto perkCount = PerksHandler::GetPlayerPerkCount();

    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection());
    }
}

void VanillaUIHost::ClosePerkSelectionMenu() {
    g_openCallback = nullptr;
    g_pendingPerks.clear();
}

void VanillaUIHost::CheckAndOpenNextSelectionMenu() {
    const auto perkCount = PerksHandler::GetPlayerPerkCount();

    if (perkCount > 0) {
        OpenPerkSelectionMenu(PerksHandler::GeneratePRandomPerkSelection());
    } else {
        ClosePerkSelectionMenu();
    }
}

void VanillaUIHost::ApplySelectedPerk(int perkIndex) {
    if (perkIndex < 0 || perkIndex >= static_cast<int>(g_pendingPerks.size())) {
        logger::error("Invalid perk index: {}", perkIndex);

        ClosePerkSelectionMenu();
        return;
    }

    auto* selectedPerk = g_pendingPerks[perkIndex];

    g_pendingPerks.clear();

    PerksHandler::PlayerLearnPerk(selectedPerk);

    CheckAndOpenNextSelectionMenu();
}