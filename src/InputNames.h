#pragma once
#include <unordered_map>
#include <string_view>

namespace InputNames
{
    inline const std::unordered_map<uint32_t, std::string_view> kInputNames = {

        // Keyboard
        {1, "Esc"},
        {2, "1"},
        {3, "2"},
        {4, "3"},
        {5, "4"},
        {6, "5"},
        {7, "6"},
        {8, "7"},
        {9, "8"},
        {10, "9"},
        {11, "0"},
        {12, "-"},
        {13, "="},
        {14, "Back"},
        {15, "Tab"},

        {16, "Q"},
        {17, "W"},
        {18, "E"},
        {19, "R"},
        {20, "T"},
        {21, "Y"},
        {22, "U"},
        {23, "I"},
        {24, "O"},
        {25, "P"},

        {28, "Enter"},
        {29, "LCtrl"},

        {30, "A"},
        {31, "S"},
        {32, "D"},
        {33, "F"},
        {34, "G"},
        {35, "H"},
        {36, "J"},
        {37, "K"},
        {38, "L"},

        {42, "LShift"},
        {44, "Z"},
        {45, "X"},
        {46, "C"},
        {47, "V"},
        {48, "B"},
        {49, "N"},
        {50, "M"},

        {54, "RShift"},
        {56, "LAlt"},
        {57, "Space"},
        {58, "Caps"},

        {59, "F1"},
        {60, "F2"},
        {61, "F3"},
        {62, "F4"},
        {63, "F5"},
        {64, "F6"},
        {65, "F7"},
        {66, "F8"},
        {67, "F9"},
        {68, "F10"},

        {69, "NumLock"},
        {70, "ScrLk"},

        {71, "Num7"},
        {72, "Num8"},
        {73, "Num9"},
        {74, "Num-"},

        {75, "Num4"},
        {76, "Num5"},
        {77, "Num6"},
        {78, "Num+"},

        {79, "Num1"},
        {80, "Num2"},
        {81, "Num3"},
        {82, "Num0"},
        {83, "Num."},

        {87, "F11"},
        {88, "F12"},

        {156, "NumEnter"},
        {157, "RCtrl"},
        {181, "Num/"},
        {183, "PrtSc"},
        {184, "RAlt"},

        {199, "Home"},
        {200, "↑"},
        {201, "PgUp"},
        {203, "←"},
        {205, "→"},
        {207, "End"},
        {208, "↓"},
        {209, "PgDn"},
        {210, "Ins"},
        {211, "Del"},

        {219, "LWin"},
        {220, "RWin"},
        {221, "Menu"},

        // Mouse
        {256, "LMB"},
        {257, "RMB"},
        {258, "MMB"},
        {259, "MB4"},
        {260, "MB5"},
        {261, "MB6"},
        {262, "MB7"},
        {263, "MB8"},

        // Gamepad
        // {266, "DPad↑"},
        // {267, "DPad↓"},
        // {268, "DPad←"},
        // {269, "DPad→"},

        // {270, "Start"},
        // {271, "Back"},

        // {272, "LStick"},
        // {273, "RStick"},

        // {274, "LB"},
        // {275, "RB"},

        // {276, "A"},
        // {277, "B"},
        // {278, "X"},
        // {279, "Y"},

        // {280, "LT"},
        // {281, "RT"},
    };

    inline  std::string_view GetInputName(uint32_t code) {
        auto it = kInputNames.find(code);
        return it != kInputNames.end() ? it->second : "Unknown";
    }
}