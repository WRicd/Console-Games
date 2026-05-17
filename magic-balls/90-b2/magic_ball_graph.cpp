//2351908 视传 王彦宸
#include"magic_ball.h"
using namespace std;

void print_console1(const int rows, const int cols, int(*p)[10])
{
	cct_setconsoleborder(80, 20, 80, 20);
	cct_setfontsize("新宋体", 30);
	cout << "屏幕：" << rows + 6 << "行" << 35 << "列" << endl;
	cct_setcursor(CURSOR_VISIBLE_FULL);
	for (int i = 0; i < cols + 2; i++)
	{
		if (i == 0)
			cct_showstr(2 * i, 1, "╔", COLOR_HWHITE, COLOR_BLACK);
		else if (i == cols + 1)
			cct_showstr(2 * i, 1, "╗", COLOR_HWHITE, COLOR_BLACK);
		else
			cct_showstr(2 * i, 1, "═", COLOR_HWHITE, COLOR_BLACK);
	}
	for (int i = 0; i < cols + 2; i++)
	{
		if (i == 0)
			cct_showstr(2 * i, rows + 2, "╚", COLOR_HWHITE, COLOR_BLACK);
		else if (i == cols + 1)
			cct_showstr(2 * i, rows + 2, "╝", COLOR_HWHITE, COLOR_BLACK);
		else
			cct_showstr(2 * i, rows + 2, "═", COLOR_HWHITE, COLOR_BLACK);
	}

	for (int j = 0; j < rows; j++)
	{
		cct_showstr(0, 2 + j, "║", COLOR_HWHITE, COLOR_BLACK);
		cct_showstr(2 * (cols + 1), 2 + j, "║", COLOR_HWHITE, COLOR_BLACK);
	}
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
		{
		    cct_showstr(2 * (j + 1), i + 2, "〇", p[i][j] + 1, COLOR_BLACK);
			Sleep(20);
		}
	cout << endl << endl;
	cct_setcolor();
}


void print_console2(const int rows, const int cols, int(*p)[10], int (*flag)[10], int n)
{
	int r = rows * 2 + 5;
	int c = cols * 2 + 21;
	int bf_c, bf_r;
	cct_getconsoleborder(c, r, bf_c, bf_r);
	int x, y=0;
	cct_setconsoleborder(c, r, c);
	cct_setfontsize("新宋体", 20);
	cout << "屏幕：" << r << "行" << c << "列" << endl;
	cct_setcursor(CURSOR_VISIBLE_FULL);
	for (int i = 0; i < 2 * rows + 1; i++)
		for (int j = 0; j < 2 * cols + 1; j++)
		{
			if (i == 0)
			{
				if (j == 0)
					cct_showstr(0, 1, "╔", COLOR_HWHITE, COLOR_BLACK);
				else if (j == 2 * cols)
					cct_showstr(j * 2, 1, "╗", COLOR_HWHITE, COLOR_BLACK);
				else if (j == 2 * cols - 1)
					cct_showstr(j * 2, 1, "═", COLOR_HWHITE, COLOR_BLACK);
				else
				{
					if (j % 2 == 1)
						cct_showstr(2 * j, 1, "═", COLOR_HWHITE, COLOR_BLACK);
					else
						cct_showstr(2 * j, 1, "╦", COLOR_HWHITE, COLOR_BLACK);
				}
			}
			else if (i == 2 * rows)
			{
				if (j == 0)
					cct_showstr(0, i + 1, "╚", COLOR_HWHITE, COLOR_BLACK);
				else if (j == 2 * cols)
					cct_showstr(j * 2, i + 1, "╝", COLOR_HWHITE, COLOR_BLACK);
				else if (j == 2 * cols - 1)
					cct_showstr(j * 2, i + 1, "═", COLOR_HWHITE, COLOR_BLACK);
				else
				{
					if (j % 2 == 1)
						cct_showstr(2 * j, i + 1, "═", COLOR_HWHITE, COLOR_BLACK);
					else
						cct_showstr(2 * j, i + 1, "╩", COLOR_HWHITE, COLOR_BLACK);
				}
			}
			else
			{
				if (j == 0)
					if (i % 2 == 1)
						cct_showstr(2 * j, i + 1, "║", COLOR_HWHITE, COLOR_BLACK);
					else
						cct_showstr(2 * j, i + 1, "╠", COLOR_HWHITE, COLOR_BLACK);
				else if (j == cols * 2)
					if (i % 2 == 1)
						cct_showstr(2 * j, i + 1, "║", COLOR_HWHITE, COLOR_BLACK);
					else
						cct_showstr(2 * j, i + 1, "╣", COLOR_HWHITE, COLOR_BLACK);
				else
					if (i % 2 == 1)
					{
						if (j % 2 == 1)
							cct_showstr(2 * j, i + 1, "  ", COLOR_HWHITE, COLOR_BLACK);
						else
							cct_showstr(2 * j, i + 1, "║", COLOR_HWHITE, COLOR_BLACK);
					}
					else
					{
						if (j % 2 == 1)
							cct_showstr(2 * j, i + 1, "═", COLOR_HWHITE, COLOR_BLACK);
						else if (j != 0 && j != cols * 2)
							cct_showstr(2 * j, i + 1, "╬", COLOR_HWHITE, COLOR_BLACK);
					}
			}
			cct_getxy(x, y);
		}
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (p[i][j] != 0)
			{
				if (flag[i][j] == 0)
					cct_showstr(2 + j * 4, (i + 1) * 2, "○", p[i][j] + 1, COLOR_BLACK);
				else if (flag[i][j] == 1)
					cct_showstr(2 + j * 4, (i + 1) * 2, "●", p[i][j] + 1, COLOR_BLACK);
				else
					cct_showstr(2 + j * 4, (i + 1) * 2, "◎", p[i][j] + 1, COLOR_BLACK);
				if (n == 5 || n == 6)
					Sleep(20);
			}
		}
	}
	cct_gotoxy(0, y + 1);
	cct_setcolor();
}

void remove_and_down(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	cct_gotoxy(0, 0);
	cct_setcolor();
	cout << "请按回车以进行消除和下落除零" << endl;
	while (_getch() != '\r');
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (flag[i][j] != 0)
			{
				ball[i][j] = 0;
				cct_showstr(2 + j * 4, (i + 1) * 2, "  ", COLOR_HWHITE, COLOR_BLACK);
				Sleep(20);
			}
		}
	}
	for (int j = 0; j < cols; j++)
	{
		int empty_row = rows - 1;
		for (int i = rows - 1; i >= 0; i--)
		{
			if (ball[i][j] != 0)
			{
				ball[empty_row][j] = ball[i][j];
				if (empty_row != i)
				{
					int count = 0;
					cct_showstr(2 + j * 4, (i + 1) * 2, "  ", COLOR_HWHITE, COLOR_BLACK);
					while (flag[i + count][j] != 0)
					{
						cct_showstr(2 + j * 4, (empty_row + count) * 2, "○", ball[i][j] + 1, COLOR_BLACK);
						Sleep(50);
						cct_showstr(2 + j * 4, (empty_row + count) * 2, "  ", COLOR_HWHITE, COLOR_BLACK);
						Sleep(50);
						count++;
					}
					cct_showstr(2 + j * 4, (empty_row + count + 1) * 2, "○", ball[i][j] + 1, COLOR_BLACK);
					Sleep(50);
					ball[i][j] = 0;
				}
				empty_row--;
			}
		}
	}
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			if (flag[i][j] != 0)
				flag[i][j] = 0;
	cct_gotoxy(0, 20);
	cct_setcolor();
}

bool refill(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	cct_gotoxy(0, 0);
	cct_setcolor();
	cout << "请按回车以进行新值填充      " << endl;
	while (_getch() != '\r');

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (ball[i][j] == 0)
			{
				ball[i][j] = rand() % 7 + 1;
				cct_showstr(2 + j * 4, (i + 1) * 2, "○", ball[i][j] + 1, COLOR_BLACK);
				Sleep(20);
				cct_setcolor();
				cct_gotoxy(0, rows * 4 + 5);
			}
		}
	}
	bool remove_flag = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols - 2; j++)
		{
			if (ball[i][j] == ball[i][j + 1] && ball[i][j] == ball[i][j + 2])
			{
				flag[i][j] = flag[i][j + 1] = flag[i][j + 2] = 1;
				remove_flag = true;
			}
		}
	}
	for (int j = 0; j < cols; j++)
	{
		for (int i = 0; i < rows - 2; i++)
		{
			if (ball[i][j] == ball[i + 1][j] && ball[i][j] == ball[i + 2][j])
			{
				flag[i][j] = flag[i + 1][j] = flag[i + 2][j] = 1;
				remove_flag = true;
			}
		}
	}
	cct_gotoxy(0, 20);
	cct_setcolor();
	return remove_flag;
}

void print_hint(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	find_swap(ball, flag, rows, cols);
	cct_gotoxy(0, 0);
	cct_setcolor();
	cout << "请按回车以显示可能的消除提示" << endl;
	while (_getch() != '\r');
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (flag[i][j] == 2)
			{
				cct_showstr(2 + j * 4, (i + 1) * 2, "◎", ball[i][j] + 1, COLOR_BLACK);
				Sleep(20);
			}
		}
	}
	cct_gotoxy(0, rows * 4 + 5);
	cct_setcolor();
}