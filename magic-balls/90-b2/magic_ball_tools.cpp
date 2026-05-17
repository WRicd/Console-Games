//2351908 视传 王彦宸
#include"magic_ball.h"
using namespace std;

void one(int(*p)[10])
{
	int rows, cols;
	int flag[10][10]={ 0 };
	init(&rows, &cols, p);
	print(p, rows, cols, 0);
	check_balls(p, flag, rows, cols);
	print_colornum(p, flag, rows, cols, 1);
	end();
}

void two(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	init(&rows, &cols, p);
	print(p, rows, cols, 0);
	while (1)
	{
		check_balls(p, flag, rows, cols);
		int x = print_colornum(p, flag, rows, cols, 2);
		if (x == 1)
		{
			down_zero(p, flag, rows, cols);
			refill_zero(p, flag, rows, cols);
		}
		else
			break;
	}
	end();
}

void three(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	init(&rows, &cols, p);
	print(p, rows, cols, 0);
	while (1)
	{
		check_balls(p, flag, rows, cols);
		int x = print_colornum(p, flag, rows, cols, 1);
		if (x == 1)
		{
			down_zero(p, flag, rows, cols);
			refill_zero(p, flag, rows, cols);
		}
		else
			break;
	}
	print_colornum(p, flag, rows, cols, 3);
	end();
}

void four(int(*p)[10])
{

	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形";
	while (_getch() != '\r');
	system("cls");
	print_console1(*row_ptr, *col_ptr, p);
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void five(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形...";
	while (_getch() != '\r');
	system("cls");
	print_console2(*row_ptr, *col_ptr, p, flag, 5);
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void six(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形...";
	while (_getch() != '\r');
	system("cls");
	check_balls(p, flag, rows, cols);
	print_console2(*row_ptr, *col_ptr, p, flag, 6);
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void seven(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形...";
	while (_getch() != '\r');
	system("cls");
	check_balls(p, flag, rows, cols);
	print_console2(*row_ptr, *col_ptr, p, flag, 7);
	while (1)
	{
		remove_and_down(p, flag, rows, cols);
		if (!refill(p, flag, rows, cols))
			break;
	}
	print_hint(p, flag, rows, cols);
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void eight(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	int begin[2] = { 0 };
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形...";
	while (_getch() != '\r');
	system("cls");
	check_balls(p, flag, rows, cols);
	print_console2(*row_ptr, *col_ptr, p, flag, 7);
	while (1)
	{
		check_balls(p, flag, rows, cols);
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < cols; j++)
			{
				if (p[i][j] != 0)
				{
					if (flag[i][j] == 1)
						cct_showstr(2 + j * 4, (i + 1) * 2, "●", p[i][j] + 1, COLOR_BLACK);
				}
			}
		}
		remove_and_down(p, flag, rows, cols);
		if (!refill(p, flag, rows, cols))
			break;
	}
	print_hint(p, flag, rows, cols);
	mouse_begin(*row_ptr, *col_ptr, p, flag, begin);
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void nine(int(*p)[10])
{
	int rows, cols;
	int flag[10][10] = { 0 };
	int rout[81][2];
	int begin[2] = { 0 }, final[2] = { 0 };
	init(&rows, &cols, p);
	const int* const row_ptr = &rows;
	const int* const col_ptr = &cols;
	print(p, *row_ptr, *col_ptr, rout);
	cout << endl;
	cout << "按回车键显示图形...";
	while (_getch() != '\r');
	system("cls");
	check_balls(p, flag, rows, cols);
	print_console2(*row_ptr, *col_ptr, p, flag, 7);
	while (1)
	{
		check_balls(p, flag, rows, cols);
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < cols; j++)
			{
				if (p[i][j] != 0)
				{
					if (flag[i][j] == 1)
						cct_showstr(2 + j * 4, (i + 1) * 2, "●", p[i][j] + 1, COLOR_BLACK);
				}
			}
		}
		remove_and_down(p, flag, rows, cols);
		if (!refill(p, flag, rows, cols))
			break;
	}
	print_hint(p, flag, rows, cols);
	while (1) 
	{
		mouse_begin(*row_ptr, *col_ptr, p, flag, begin);
		mouse_begin(*row_ptr, *col_ptr, p, flag, final);
		if(!exchange_balls(*row_ptr, *col_ptr, p, flag, begin, final))
			break;
	}
	cct_gotoxy(0, rows * 4 + 5);
	end();
}

void end()
{
	int a, b;
	int& x = a, & y = b;
	cct_setcolor();
	cout << endl;
	cout << "本小题结束，请输入End继续...";
	char End[4];
	for (int i = 0; i < 3; i++)
		cin >> End[i];
	End[3] = '\0';
	if (strcmp("End", End))
	{
		cout << "输入错误，请重新输入";
		while (1)
		{
			cct_getxy(x, y);
			cct_gotoxy(28, y - 1);
			cout << "        ";
			cct_gotoxy(28, y - 1);
			for (int i = 0; i < 3; i++)
				cin >> End[i];
			End[3] = '\0';
			if (!(strcmp("End", End)))
				break;
		}
	}
	cct_setcursor(CURSOR_VISIBLE_NORMAL);
	cct_setfontsize("新宋体", 30);
	cct_cls();
}

void check_rows_cols(int* n)
{
	int a, b;
	int& x = a;
	int& y = b;
	
	while (*n < 5 || *n > 9)
	{
		cout << "输入错误，请重新输入";
		cct_getxy(x, y);
		cct_gotoxy(17, y - 1);
		cout << "  ";
		cct_gotoxy(17, y - 1);
		cin >> *n;
	}
	cout << endl;
}

void mouse_begin(int rows, int cols, int (*p)[10], int (*flag)[10], int xy[2])
{
	int loop = 1;
	cct_enable_mouse();
	int action = 0, x, y, x1, y1;
	cct_setcursor(CURSOR_INVISIBLE);
	while (loop)
	{
		cct_read_keyboard_and_mouse(x, y, action, x1, y1);
		cct_gotoxy(0, 0);
		cct_setcolor(COLOR_BLACK, COLOR_HWHITE);
		int y_i = (y - 1) / 2;
		int x_j = x / 4;
		if ((y - 1) / 2 + 1 > 0 && (y - 1) / 2 + 1 <= rows && (x / 4 + 1) > 0 && (x / 4 + 1) <= cols)
		{
			cout << "[当前坐标]" << char(y_i + 'A') << "行" << x_j + 1 << "列          ";
			switch (action)
			{
				case MOUSE_RIGHT_BUTTON_CLICK:
					cct_disable_mouse();
					cct_gotoxy(0, rows * 4 + 5);
					cct_setcolor();
					return;
				case MOUSE_LEFT_BUTTON_CLICK:
					if (flag[y_i][x_j] == 2)
					{
						cct_gotoxy(0, 0);
						cout << "当前选择" << char(y_i + 'A') << "行" << x_j + 1 << "列          ";
						Sleep(200);
						cct_disable_mouse();
						cct_gotoxy(0, rows * 4 + 5);
						cct_setcolor();
						xy[0]=x_j;
						xy[1]=y_i;
						return;
					}
					else
					{
						cct_gotoxy(0, 0);
						cout << "非法选择" << char(y_i + 'A') << "行" << x_j + 1 << "列          ";
						Sleep(200);
						break;
					}
			}
		}
		else
			cout<< "[当前坐标]" << "位置非法          ";
	}
}

int exchange_balls(int rows, int cols, int(*ball)[10], int(*flag)[10], int begin[2], int final[2])
{
	 for (int i = 0; i < rows; i++)
		 for (int j = 0; j < cols; j++)
			 if (flag[i][j] == 2)
				flag[i][j] = 0;

	 swap(ball[begin[1]][begin[0]], ball[final[1]][final[0]]);
	 check_balls(ball, flag, rows, cols);
	 for (int i = 0; i < rows; i++)
	 {
		 for (int j = 0; j < cols; j++)
		 {
			 if (ball[i][j] != 0)
			 {
				 if (flag[i][j] == 1)
					 cct_showstr(2 + j * 4, (i + 1) * 2, "●", ball[i][j] + 1, COLOR_BLACK);
			 }
		 }
	 }
	 if (flag[final[1]][final[0]] == 1)
		 cct_showstr(2 + final[0] * 4, (final[1] + 1) * 2, "●", ball[final[1]][final[0]] + 1, COLOR_BLACK);
	 else
		 cct_showstr(2 + final[0] * 4, (final[1] + 1) * 2, "○", ball[final[1]][final[0]] + 1, COLOR_BLACK);
	 if (flag[begin[1]][begin[0]] == 1)
		 cct_showstr(2 + begin[0] * 4, (begin[1] + 1) * 2, "●", ball[begin[1]][begin[0]] + 1, COLOR_BLACK);
	 else
		 cct_showstr(2 + begin[0] * 4, (begin[1] + 1) * 2, "○", ball[begin[1]][begin[0]] + 1, COLOR_BLACK);

	 while (1) 
	 {
		 cct_setcolor();
		 cct_gotoxy(0, 0);
		 remove_and_down(ball, flag, rows, cols);
		 if (!refill(ball, flag, rows, cols))
			 break;
	 }
	 if (!find_swap(ball, flag, rows, cols))
	 {
		 cct_gotoxy(0, 0);
		 cout << "没有通过交换可以消除的项，游戏结束" << endl;
		 return 0;
	 }
	 print_hint(ball, flag, rows, cols);
	 return 1;
}