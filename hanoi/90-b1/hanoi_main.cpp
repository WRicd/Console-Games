//2351908 视传 王彦宸
#include "hanoi.h"
#include"cmd_console_tools.h"
#include<iostream>
#include<iomanip>
#include<conio.h>
#include<Windows.h>
using namespace std;

int main()
{
	/* demo中首先执行此句，将cmd窗口设置为40行x120列（缓冲区宽度120列，行数9000行，即cmd窗口右侧带有垂直滚动杆）*/
	cct_setconsoleborder(120, 40, 120, 9000);
	while (1)
	{
		int num = menu();
		if (num == 1)
		{
			cout << endl;
			input(num);
		}
		if (num == 2)
		{
			cout << endl;
			input(num);
		}
		if (num == 3)
		{
			cout << endl;
			input(num);
		}
		if (num == 4)
		{
			cout << endl;
			input(num);
		}
		if (num == 5)
		{
			cct_cls();
			output_pillar();
		}
		if (num == 6)
		{
			cout << endl;
			input(num);
		}
		if (num == 7)
		{
			cout << endl;
			input(num);
		}
		if (num == 8)
		{
			cout << endl;
			cout << "能力有限，仍存在问题，请见谅"<<endl;
			input(num);
		}
		if (num == 9)
		{
			cout << endl;
			cout << "能力有限，尚未完成，同上一项"<<endl;
			input(num);
		}
		if (num == 0)
			return 0;
		
		system("pause");
		cct_cls();
	}
}