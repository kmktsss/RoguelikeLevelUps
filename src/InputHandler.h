#pragma once
#include "SettingsLoader.h"
#include "./ui_backend/UIHandler.h"

class InputHandler : public RE::BSTEventSink<RE::InputEvent*> {
public:
    static InputHandler* GetSingleton() {
        static InputHandler instance;
        return &instance;
    }
    
    static void Register() {
        auto* manager = RE::BSInputDeviceManager::GetSingleton();
        if (manager) {
            manager->AddEventSink(GetSingleton());
            logger::info("InputHandler registered");
        }
        
    }

    RE::BSEventNotifyControl ProcessEvent(RE::InputEvent* const* a_event,
                                          RE::BSTEventSource<RE::InputEvent*>*) override {
        if (!a_event) return RE::BSEventNotifyControl::kContinue;

        for (auto* event = *a_event; event; event = event->next) {
            if (event->GetEventType() != RE::INPUT_EVENT_TYPE::kButton) continue;

            auto* btn = static_cast<RE::ButtonEvent*>(event);

            // Only click
            if (!btn->IsDown()) continue;

            const auto key = btn->GetIDCode();
            const auto device = btn->GetDevice();

            OnKeyDown(key, device);
        }

        return RE::BSEventNotifyControl::kContinue;
    }

private:
    InputHandler() = default;

    void OnKeyDown(uint32_t key, RE::INPUT_DEVICE device) {
        // Keyboard
        if (device == RE::INPUT_DEVICE::kKeyboard) {

            if (key == SettingsLoader::GetKeyOpenCloseMenu()) {
                UIHandler::OnKeyDown();
            }
        }

        // Gamepad
        if (device == RE::INPUT_DEVICE::kGamepad) {
            // Gamepad buttons are not supported
        }
    }

};