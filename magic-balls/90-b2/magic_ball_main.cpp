//2351908 视传 王彦宸
#include"magic_ball.h"
using namespace std;

int main()
{
	srand((int)(time(NULL)));
	cct_setcolor(COLOR_BLACK, COLOR_HWHITE);
	int magic_ball[10][10];
	char n;
	while (1)
	{
		cct_cls();
		cct_setfontsize("新宋体", 30);
		menu();
		cin >> n;
		if (n < '0' || n > '9')
		{
			cin.clear();
			cin.ignore(10000, '\n');
			continue;
		}
		if (n == '0')
		{
			return 0;
		}
		if (n == '1')
		{
			one(magic_ball);
		}
		if (n == '2')
		{
			two(magic_ball);
		}
		if (n == '3')
		{
			three(magic_ball);
		}
		if (n == '4')
		{
			four(magic_ball);
		}
		if (n == '5')
		{
			five(magic_ball);
		}
		if (n == '6')
		{
			six(magic_ball);
		}
		if (n == '7')
		{
			seven(magic_ball);
		}
		if (n == '8')
		{
			eight(magic_ball);
		}
		if (n == '9')
		{
			nine(magic_ball);
		}
		cin.clear();
		cin.ignore(10000, '\n');
	}
}