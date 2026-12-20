#pragma once
#include "./ui_backend/UIHandler.h"

class MenuHandler : public RE::BSTEventSink<RE::MenuOpenCloseEvent> {
public:
    static MenuHandler* GetSingleton() {
        static MenuHandler instance;
        return &instance;
    }

    static void Register() {
        auto* ui = RE::UI::GetSingleton();
        if (ui) {
            ui->AddEventSink(GetSingleton());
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

        return RE::BSEventNotifyControl::kContinue;
    }

private:
    MenuHandler() = default;
   
    void OnStatsMenuClosed() {
        UIHandler::OnStatsMenuClosed();
    }
};