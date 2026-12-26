#include <stdio.h>
#include <Windows.h>

// Progress settings
#define PROGRESS_BAR_X 100
#define PROGRESS_BAR_Y 40
#define PROGRESS_BAR_WIDTH 800
#define PROGRESS_BAR_HEIGHT 60

#define PROGRESS_BAR_FRAME_COLOR RGB(150, 150, 150)
#define PROGRESS_BAR_COLOR RGB(21, 218, 21)

#define PROGRESS_REVERSE FALSE
#define PROGRESS_DIAGONAL TRUE

// Functions
void Init();
void StartProgressBar();

int main(void)
{
	Init();
	StartProgressBar();
	
	_getch();
	
	return 0;
}

void Init()
{
	// Full screen
	SendMessage(GetConsoleWindow(), WM_SYSKEYDOWN, VK_RETURN, 0x20000000);
	
	// Setup console
	system("title Smooth Progress Bar");
	
	// Hide cursor
	CONSOLE_CURSOR_INFO consoleCursorInfo;
	
	consoleCursorInfo.bVisible = 0;
	consoleCursorInfo.dwSize = 1;
	
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleCursorInfo);
}

void StartProgressBar()
{
	system("cls");
	printf("Loading...");
	Sleep(400);
	system("cls");
	Sleep(100);
	
	HWND console = GetConsoleWindow();
	HDC hdc = GetDC(console);
	
	unsigned int x;
	unsigned int xOffset;
	unsigned int y;
	unsigned int waitTime = 1000 / PROGRESS_BAR_WIDTH;
	
	if (PROGRESS_DIAGONAL)
	{
		for (x = (PROGRESS_REVERSE ? PROGRESS_BAR_X + PROGRESS_BAR_WIDTH : 0); PROGRESS_REVERSE ? x >= PROGRESS_BAR_X : x < PROGRESS_BAR_WIDTH; PROGRESS_REVERSE ? x-- : x++)
		{
			for (y = 0; y < PROGRESS_BAR_HEIGHT; y++)
			{
				for (xOffset = 0; xOffset < PROGRESS_BAR_HEIGHT; xOffset++, y++)
				{
					SetPixel(hdc, PROGRESS_REVERSE ? x + xOffset : PROGRESS_BAR_X + x - xOffset, PROGRESS_BAR_Y + y, PROGRESS_BAR_FRAME_COLOR);
				}
			}
		}
	}
	else
	{
		HPEN pen = CreatePen(PS_SOLID, 1, PROGRESS_BAR_FRAME_COLOR);
		HPEN oldPen = (HPEN)SelectObject(hdc, pen);
		HBRUSH brush = CreateSolidBrush(PROGRESS_BAR_FRAME_COLOR);
		HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
	
		Rectangle(hdc, PROGRESS_BAR_X, PROGRESS_BAR_Y, PROGRESS_BAR_X + PROGRESS_BAR_WIDTH, PROGRESS_BAR_Y + PROGRESS_BAR_HEIGHT);
		SelectObject(hdc, oldPen);
		SelectObject(hdc, oldBrush);
		DeleteObject(pen);
		DeleteObject(brush);
	}
	
	for (x = (PROGRESS_REVERSE ? PROGRESS_BAR_X + PROGRESS_BAR_WIDTH : 0); PROGRESS_REVERSE ? x >= PROGRESS_BAR_X : x < PROGRESS_BAR_WIDTH; PROGRESS_REVERSE ? x-- : x++)
	{
		for (y = 0; y < PROGRESS_BAR_HEIGHT; y++)
		{
			if (PROGRESS_DIAGONAL)
			{
				for (xOffset = 0; xOffset < PROGRESS_BAR_HEIGHT; xOffset++, y++)
				{
					SetPixel(hdc, PROGRESS_REVERSE ? x + xOffset : PROGRESS_BAR_X + x - xOffset, PROGRESS_BAR_Y + y, PROGRESS_BAR_COLOR);
				}
				
				continue;
			}
			
			SetPixel(hdc, PROGRESS_REVERSE ? x : PROGRESS_BAR_X + x, PROGRESS_BAR_Y + y, PROGRESS_BAR_COLOR);
		}
		
		Sleep(waitTime);
	}
	
	ReleaseDC(console, hdc);
	printf("Done!");
}
