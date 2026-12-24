#pragma once
#include <windows.h>

class Input
{
public:
    static void Update();

    static bool IsHold(int vKey);

    static bool IsTrigger(int vKey);

    static bool IsRelease(int vKey);

private:
    static constexpr int KEY_STATE_COUNT = 256;

    static bool s_currKeyStates[KEY_STATE_COUNT];
    static bool s_prevKeyStates[KEY_STATE_COUNT];
};