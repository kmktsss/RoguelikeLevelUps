class MenuHandler : public RE::BSTEventSink<RE::MenuOpenCloseEvent> {
public:
    static MenuHandler* GetSingleton() {
        static MenuHandler instance;
        return &instance;
    }

    static void Register() {
        auto* handler = GetSingleton();

        handler->menuTriggerName = SettingsLoader::GetMenuTriggerName();

        auto* ui = RE::UI::GetSingleton();
        if (ui) {
            ui->AddEventSink(handler);
            logger::info("MenuHandler registered");
        }
    }

    RE::BSEventNotifyControl ProcessEvent(
        const RE::MenuOpenCloseEvent* a_event,
        RE::BSTEventSource<RE::MenuOpenCloseEvent>*) override
    {
        if (!a_event) return RE::BSEventNotifyControl::kContinue;
            if (a_event->menuName == RE::InterfaceStrings::GetSingleton()->statsMenu) {
                if (!a_event->opening) {
                    OnStatsMenuClosed();
                }
            }
        // if (menuTriggerName == "STATSMENU") {
        //     if (a_event->menuName == RE::InterfaceStrings::GetSingleton()->statsMenu) {
        //         if (!a_event->opening) {
        //             OnStatsMenuClosed();
        //         }
        //     }
        // } else {
        //     if (a_event->menuName == RE::InterfaceStrings::GetSingleton()->levelUpMenu) {
        //         if (!a_event->opening) {
        //             OnStatsMenuClosed();
        //         }
        //     }
        // }

        return RE::BSEventNotifyControl::kContinue;
    }

private:
    MenuHandler() = default;

    std::string menuTriggerName;

    void OnStatsMenuClosed() {
        UIHandler::OnStatsMenuClosed();
    }
};