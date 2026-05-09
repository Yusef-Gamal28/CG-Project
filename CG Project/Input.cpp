#include "Input.h"
#include <cctype>

Input::Input()
{
	for (int i = 0; i < 255; i++)
	{
		_keyboardKeys[i] = false;
		_prevKeyboardKeys[i] = false;
	}
}

Input& Input::GetInstance()
{
	static Input instance;
	return instance;
}

void Input::Update()
{
	for (int i = 0; i < 255; i++)
	{
		_prevKeyboardKeys[tolower(i)] = _keyboardKeys[tolower(i)];
	}
}

void Input::KeyboardKeyDown(unsigned char key)
{
	_keyboardKeys[tolower(key)] = true;
}

void Input::KeyboardKeyUp(unsigned char key)
{
	_keyboardKeys[tolower(key)] = false;
}

bool Input::IsKeyboardKeyDown(unsigned char key)
{
	return _keyboardKeys[tolower(key)];
}

bool Input::IsKeyboardKeyPressed(unsigned char key)
{
	return _keyboardKeys[tolower(key)] && !_prevKeyboardKeys[tolower(key)];
}