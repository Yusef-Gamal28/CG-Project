#pragma once
class Input
{
	bool _keyboardKeys[255];
	bool _prevKeyboardKeys[255];

	Input();

	Input(Input const&) = delete;
	void operator=(Input const&) = delete;

public:
	static Input& GetInstance();
	void Update();

	void KeyboardKeyDown(unsigned char key);
	void KeyboardKeyUp(unsigned char key);
	bool IsKeyboardKeyDown(unsigned char key);
	bool IsKeyboardKeyPressed(unsigned char key);
};

