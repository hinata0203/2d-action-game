#include "Input.h"


bool Input::s_currKeyStates[KEY_STATE_COUNT] = { false };
bool Input::s_prevKeyStates[KEY_STATE_COUNT] = { false };

void Input::Update()
{
	for (int i = 0; i < KEY_STATE_COUNT; i++)
	{
		s_prevKeyStates[i] = s_currKeyStates[i];
	}

	BYTE tempKeys[KEY_STATE_COUNT];
	if (::GetKeyboardState(tempKeys))
	{
		for (int i = 0; i < KEY_STATE_COUNT; i++)
		{
			s_currKeyStates[i] = (tempKeys[i] & 0x80) != 0;
		}
	}
}

bool Input::IsHold(int vKey)
{
	if (vKey < 0 || vKey >= KEY_STATE_COUNT) return false;
	return s_currKeyStates[vKey];
}

bool Input::IsTrigger(int vKey)
{
	if (vKey < 0 || vKey >= KEY_STATE_COUNT) return false;
	return s_currKeyStates[vKey] && !s_prevKeyStates[vKey];
}

bool Input::IsRelease(int vKey)
{
	if (vKey < 0 || vKey >= KEY_STATE_COUNT) return false;
	return !s_currKeyStates[vKey] && s_prevKeyStates[vKey];
}