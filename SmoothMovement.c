#include <Windows.h>

#define CHARACTER_SIZE 16
#define CHARACTER_SPEED 1
#define CHARACTER_COLOR RGB(60, 50, 120)
#define WIDTH 200
#define HEIGHT 100

// Global variables
short characterXPosition;
short characterYPosition;

// Functions
void Init();
void Update();

void MovementCharacter();
void DrawCharacter();

int main(void)
{
	Init();
	
	while (1)
	{
		Update();
	}
	
	return 0;
}

void Init()
{
	// Setup console
	system("title Smooth Movemnet");
	system("mode con cols=80 lines=40");
	
	// Hide cursor
	CONSOLE_CURSOR_INFO consoleCursorInfo;
	
	consoleCursorInfo.bVisible = 0;
	consoleCursorInfo.dwSize = 1;
	
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleCursorInfo);
	
	DrawCharacter();
}

void Update()
{
	MovementCharacter();
	Sleep(16);
}

void MovementCharacter()
{
	if (GetAsyncKeyState('W') & 0x8000)
	{
		characterYPosition -= CHARACTER_SPEED;
		
		if (characterYPosition < 0)
		{
			characterYPosition = 0;
		}
		
		DrawCharacter();
	}
	if (GetAsyncKeyState('A') & 0x8000)
	{
		characterXPosition -= CHARACTER_SPEED;
		
		if (characterXPosition < 0)
		{
			characterXPosition = 0;
		}
		
		DrawCharacter();
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		characterYPosition += CHARACTER_SPEED;
		
		if (characterYPosition + CHARACTER_SIZE > HEIGHT)
		{
			characterYPosition = HEIGHT - CHARACTER_SIZE;
		}
		
		DrawCharacter();
	}
	if (GetAsyncKeyState('D') & 0x8000)
	{
		characterXPosition += CHARACTER_SPEED;
		
		if (characterXPosition + CHARACTER_SIZE > WIDTH)
		{
			characterXPosition = WIDTH - CHARACTER_SIZE;
		}
		
		DrawCharacter();
	}
}

void DrawCharacter()
{
	HWND consoleHwnd = GetConsoleWindow();
	HDC hdc = GetDC(consoleHwnd);
	RECT rect = { characterXPosition, characterYPosition, characterXPosition + CHARACTER_SIZE, characterYPosition + CHARACTER_SIZE };
	HBRUSH brush = CreateSolidBrush(CHARACTER_COLOR);
	
	FillRect(hdc, &rect, brush);
	DeleteObject(brush);
	ReleaseDC(consoleHwnd, hdc);
}
