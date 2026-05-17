//2351908 视传 王彦宸
#include"magic_ball.h"
using namespace std;

void init(int* rows, int* cols, int(*p)[10])
{
	system("cls");
	cout << "请输入行数（5-9）";
	cin >> *rows;
	check_rows_cols(rows);

	cout << "请输入列数（5-9）";
	cin >> *cols;
	check_rows_cols(cols);

	cout << endl;
	cout << "初始数组:" << endl;

	int(*q)[10];
	int* w;
	for (q = p; q < p + *rows; q++)
		for (w = *q; w < *q + *cols; w++)
			*w = 0;

	for (int i = 0; i < (*rows) * (*cols);)
	{
		int x = rand() % *cols;
		int y = rand() % *rows;
		if (*(*(p + y) + x) == 0)
		{
			*(*(p + y) + x) = rand() % 7 + 1;
			i++;
		}
	}
}

void print(int(*p)[10], int rows, int cols, int (*rout)[2])
{
	cout << "  |";
	for (int i = 1; i <= cols; i++)
		cout << setw(3) << i;
	cout << endl;
	cout << "----";
	for (int i = 1; i <= cols; i++)
		cout << "---";
	cout << endl;
	int(*q)[10];
	int* w;
	char c = 'A';
	for (q = p; q < p + rows; q++)
	{
		cout << c << setw(2) << "|";
		for (w = *q; w < *q + cols; w++)
			cout << setw(3) << *w;
		c++;
		cout << endl;
	}
}

void check_balls(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	for (int i = 0; i < rows; i++) 
	{
		for (int j = 0; j < cols - 2; j++) 
		{
			if (ball[i][j] == ball[i][j + 1] && ball[i][j] == ball[i][j + 2]) 
			{
				flag[i][j] = flag[i][j + 1] = flag[i][j + 2] = 1;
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
			}
		}
	}
}

int print_colornum(int(*ball)[10], int(*flag)[10], int rows, int cols, int choice)
{
	cout << endl;
	if (choice == 1 || choice == 2)
		cout << "请按回车以寻找初始可消除项" << endl;
	while (_getch() != '\r');

	bool flag_color = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
			if (flag[i][j] != 0)
				flag_color = true;
	}
	if (!flag_color && choice == 1)
	{
		cout << "初始已无可消除项" << endl;
		return 0;
	}
	if (!flag_color && choice == 2)
	{
		cout << "初始已无可消除项，无法测试，请重新运行" << endl;
		return 0;
	}
	if (choice == 1 || choice == 2)
		cout << "初始可消除项（黄色标识）：" << endl;
	if (choice == 3)
	{
		if (!find_swap(ball, flag, rows, cols)) 
		{
			cout << "没有通过交换可以消除的项" << endl;
			return 0;
		}
		cout << "可选择的消除提示（黄色标识）：" << endl;
	}
	cout << "  |";
	for (int i = 1; i <= cols; i++)
		cout << setw(3) << i;
	cout << endl;
	cout << "----";
	for (int i = 1; i <= cols; i++)
		cout << "---";
	cout << endl;
	char c = 'A';
	for (int i = 0; i < rows; i++) 
	{
		cout << c << setw(2) << "|";
		for (int j = 0; j < cols; j++) 
		{
			if (flag[i][j] == 0)
				cout << setw(3) << ball[i][j];
			else 
			{
				cout << "  ";
				cct_setcolor(COLOR_HYELLOW, COLOR_BLACK);
				cout << ball[i][j];
				cct_setcolor();
			}
		}
		c++;
		cout << endl;
	}
	return 1;
}

void down_zero(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	cout<<"请按回车以开始下落除零"<<endl;
	while (_getch() != '\r');

	for (int i = 0; i < rows; i++) 
	{
		for (int j = 0; j < cols; j++) 
		{
			if (flag[i][j] != 0) 
			{
				ball[i][j] = 0;
				flag[i][j] = 0;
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
					ball[i][j] = 0;
				}
				empty_row--;
			}
		}
	}
	cout<<"下落除零后的数组（黄色标识）："<<endl;
	cout << "  |";
	for (int i = 1; i <= cols; i++)
		cout << setw(3) << i;
	cout << endl;
	cout << "----";
	for (int i = 1; i <= cols; i++)
		cout << "---";
	cout << endl;
	char c = 'A';
	for (int i = 0; i < rows; i++)
	{
		cout << c << setw(2) << "|";
		for (int j = 0; j < cols; j++)
		{
			if (ball[i][j] != 0)
				cout << setw(3) << ball[i][j];
			else
			{
				flag[i][j] = 1;
				cout << "  ";
				cct_setcolor(COLOR_HYELLOW, COLOR_BLACK);
				cout << ball[i][j];
				cct_setcolor();
			}
		}
		c++;
		cout << endl;
	}
}

void refill_zero(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	cout << "请按回车以进行新值填充" << endl;
	while (_getch() != '\r');

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (ball[i][j] == 0)
			{
				ball[i][j] = rand() % 7 + 1;
			}
		}
	}
	cout << "新值填充后的数组（黄色标识）：" << endl;
	cout << "  |";
	for (int i = 1; i <= cols; i++)
		cout << setw(3) << i;
	cout << endl;
	cout << "----";
	for (int i = 1; i <= cols; i++)
		cout << "---";
	cout << endl;
	char c = 'A';
	for (int i = 0; i < rows; i++)
	{
		cout << c << setw(2) << "|";
		for (int j = 0; j < cols; j++)
		{
			if (flag[i][j] == 0)
				cout << setw(3) << ball[i][j];
			else
			{
				flag[i][j] = 0;
				cout << "  ";
				cct_setcolor(COLOR_HYELLOW, COLOR_BLACK);
				cout << ball[i][j];
				cct_setcolor();
			}
		}
		c++;
		cout << endl;
	}
}

bool mark_swap(int(*ball)[10], int rows, int cols, int(*flag)[10], int x1, int y1, int x2, int y2)
{
	swap(ball[x1][y1], ball[x2][y2]);
	bool found_match = false;
	if (ball[x1][y1] == ball[x1][y1 + 1] && ball[x1][y1] == ball[x1][y1 + 2])
	{
		found_match = true;
	}
	if (ball[x1][y1] == ball[x1 + 1][y1] && ball[x1][y1] == ball[x1 + 2][y1])
	{
		found_match = true;
	}
	if (ball[x2][y2] == ball[x2][y2 + 1] && ball[x2][y2] == ball[x2][y2 + 2])
	{
		found_match = true;
	}
	if (ball[x2][y2] == ball[x2 + 1][y2] && ball[x2][y2] == ball[x2 + 2][y2])
	{
		found_match = true;
	}
	if (found_match) 
	{
		flag[x1][y1] = 2;
		flag[x2][y2] = 2;
	}
	swap(ball[x1][y1], ball[x2][y2]);
	return found_match;
}

bool find_swap(int(*ball)[10], int(*flag)[10], int rows, int cols)
{
	bool found_any = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			flag[i][j] = 0;
		}
	}
	for (int i = 0; i < rows; i++) 
	{
		for (int j = 0; j < cols; j++)
		{
			if (mark_swap(ball, rows, cols, flag, i, j, i + 1, j))
			{
				found_any = true;
			}
			if (mark_swap(ball, rows, cols, flag, i, j, i, j + 1))
			{
				found_any = true;
			}
			if ((ball[rows - 1][cols - 1] != ball[rows - 1][cols - 2]||ball[rows - 1][cols - 1] != ball[rows - 1][cols - 3]) 
				&& (ball[rows - 1][cols - 1] != ball[rows - 2][cols - 1]||ball[rows - 1][cols - 1] != ball[rows - 3][cols - 1])
				&& (ball[rows - 1][cols - 1] != ball[rows - 2][cols - 2]||ball[rows - 1][cols - 1] != ball[rows - 3][cols - 2])
				&& (ball[rows - 1][cols - 1] != ball[rows - 2][cols - 2]||ball[rows - 1][cols - 1] != ball[rows - 2][cols - 3]))
				flag[rows - 1][cols - 1] = 0;
		}
	}
	return found_any;
}