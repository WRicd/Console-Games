//2351908 视传 王彦宸
#include "hanoi.h"
#include"cmd_console_tools.h"
#include<iostream>
#include<iomanip>
#include<conio.h>
#include<Windows.h>
using namespace std;

int pegs[3] = { -1, -1, -1 }; // 记录每个柱子上的圆盘数量
int disks[3][10] = { {0},{0},{0} };     // 记录每个柱子上的圆盘编号
int step = 0, speed = 0;      // 计数变量和速度变量

void hanoi(int n, char* src, char* tmp, char* dst, int num)
{
    if (n != 1)
        hanoi(n - 1, src, dst, tmp, num);

    step++;
    output(n, src, tmp, dst, num);

    if (n != 1)
        hanoi(n - 1, tmp, src, dst, num);
}

void output(int n, char* src, char* tmp, char* dst, int num)
{
    if (num == 1)
        cout << setw(2) << right << n << "# " << *src << "-->" << *dst << endl;
    if (num == 2)
    {
        cout << setw(5) << right << step << ":";
        cout << setw(3) << right << n << "# " << *src << "-->" << *dst << endl;
    }
    if (num == 3)
    {
        output_row(n, src, tmp, dst, num);
    }
    if (num == 4)
    {
        cct_gotoxy(10, 22); // 移动光标到指定位置
        output_row(n, src, tmp, dst, num);
        output_col(); // 输出柱子状态
    }
    if (num == 6)
    {
        cct_cls();
        output_pillar(); // 输出柱子
        output_disk(n, src); // 输出圆盘
        
    }
    if (num == 7)
    {
        cct_cls();
        output_pillar(); // 输出柱子
        output_disk(n, src); // 输出圆盘
        move_disk(n, src, dst, 1, n, -1); // 移动圆盘
    }
    if (num == 8)
    {
        cct_gotoxy(10, 22);
        output_row(n, src, tmp, dst, num);
        cct_gotoxy(10, 23);

    }
    if (num == 9)
    {
        cct_gotoxy(10, 22);
        output_row(n, src, tmp, dst, num);
        cct_gotoxy(10, 23);
    }
}

void output_row(int n, char* src, char* tmp, char* dst, int num)
{
    cout << "第" << setw(4) << right << step << " 步(" << setw(2) << right << n << "): " << *src << "-->" << *dst;
    if (*src == 'A') // 判断起始柱为A
    {
        if (*dst == 'B') // 判断目标柱为B
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[0][pegs[0]], pegs[0], pegs[1]);
            }
            pegs[1]++; // 目标柱指针加1
            disks[1][pegs[1]] = disks[0][pegs[0]]; // 目标柱放入当前柱
            disks[0][pegs[0]] = 0; // 当前柱清空
            pegs[0]--; // 起始柱指针减1
        }
        else if (*dst == 'C')
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[0][pegs[0]], pegs[0], pegs[2]);
            }
            pegs[2]++;
            disks[2][pegs[2]] = disks[0][pegs[0]];
            disks[0][pegs[0]] = 0;
            pegs[0]--;
        }
    }

    else if (*src == 'B')
    {
        if (*dst == 'A')
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[1][pegs[1]], pegs[1], pegs[0]);
            }
            pegs[0]++;
            disks[0][pegs[0]] = disks[1][pegs[1]];
            disks[1][pegs[1]] = 0;
            pegs[1]--;
        }
        else if (*dst == 'C')
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[1][pegs[1]], pegs[1], pegs[2]);
            }
            pegs[2]++;
            disks[2][pegs[2]] = disks[1][pegs[1]];
            disks[1][pegs[1]] = 0;
            pegs[1]--;
        }
    }

    else if (*src == 'C')
    {
        if (*dst == 'A')
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[2][pegs[2]], pegs[2], pegs[0]);
            }
            pegs[0]++;
            disks[0][pegs[0]] = disks[2][pegs[2]];
            disks[2][pegs[2]] = 0;
            pegs[2]--;
        }
        else if (*dst == 'B')
        {
            if (num == 8)
            {
                move_disk(n, src, dst, disks[2][pegs[2]], pegs[2], pegs[1]);
            }
            pegs[1]++;
            disks[1][pegs[1]] = disks[2][pegs[2]];
            disks[2][pegs[2]] = 0;
            pegs[2]--;
        }
    }
    
    if(num == 3 || num == 4)
    {
        int spacea = 0, spaceb = 0; // 记录A、B柱空位数
        cout << " A:";
        for (int i = 0; i < 10; i++) // 输出A柱盘子数量和编号
        {
            if (disks[0][i] > 0) // 非空盘子
            {
                cout << setw(2) << disks[0][i]; // 输出编号
                spacea++; // 空位数加1
            }
        }
        for (int i = 1; i < 2 * (10 - spacea) + 1; i++) // 输出A柱空位对齐
            cout << " ";

        cout << " B:";
        for (int i = 0; i < 10; i++)
        {
            if (disks[1][i] > 0)
            {
                cout << setw(2) << disks[1][i];
                spaceb++;
            }
        }
        for (int i = 1; i < 2 * (10 - spaceb) + 1; i++)
            cout << " ";

        cout << " C:";
        for (int i = 0; i < 10; i++)
        {
            if (disks[2][i] > 0)
            {
                cout << setw(2) << disks[2][i];

            }
        }
        cout << endl;
    }
}

void output_col()
{
    if (speed == 0)
    {
        while (_getch() != '\r') // 回车继续
            continue;
    }
    else
    {
        int time = 1000 / speed; // 计算时间间隔
        Sleep(time); // 等待时间间隔
    }

    cct_gotoxy(10, 19);
    cout << "---------------------------------------" << endl;
    cct_gotoxy(10, 20);
    cout << "      A            B            C";
    cct_gotoxy(10, 21);
    cout << "---------------------------------------" << endl;
    int x[3] = { 15, 28, 41 };
    int y[3] = { 18, 18, 18 };

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 10; ++j)
        {
            cct_gotoxy(x[i], y[i] - j);
            cout << setw(2) << "  ";
        }

    for (int i = 0; i < 10; ++i)
    {
        if (disks[0][i] > 0)
        {
            cct_gotoxy(x[0], y[0] - i);
            cout << setw(2) << disks[0][i];
        }
    }
    for (int i = 0; i < 10; ++i)
    {
        if (disks[1][i] > 0)
        {
            cct_gotoxy(x[1], y[1] - i);
            cout << setw(2) << disks[1][i];
        }
    }
    for (int i = 0; i < 10; ++i)
    {
        if (disks[2][i] > 0)
        {
            cct_gotoxy(x[2], y[2] - i);
            cout << setw(2) << disks[2][i];
        }
    }

    if (speed == 0)
    {
        while (_getch() != '\r') // 回车继续
            continue;
    }
    else
    {
        int time = 1000 / speed; // 计算时间间隔
        Sleep(time); // 等待时间间隔
    }
}

void output_pillar()
{
    cct_setcolor(15, 15); // 设置颜色
    cct_gotoxy(0, 20); // 移动光标到指定位置
    for (int i = 0; i < 82; ++i)
        cout << " ";

    int x[3] = { 15, 40, 65 };
    int y[3] = { 19, 19, 19 };

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 10; ++j)
        {
            cct_gotoxy(x[i], y[i] - j);
            cout << setw(2) << "  ";
            Sleep(50); // 等待时间间隔
        }
    }

    cct_gotoxy(10, 21);
    cct_setcolor(0, 7);
}

void output_disk(int n, char* src)
{
    int x[3] = { 15, 40, 65 };
    int y[3] = { 19, 19, 19 };
    
    if (*src == 'A')
    {
        cct_gotoxy(x[0], y[0] - n + 1);
        for (int i = 1; i <= n; ++i)
        {
            cct_setcolor(i, i);
            for (int j = 0; j < 2 * i; ++j)
                cout << " ";
            Sleep(50);
            cct_gotoxy(x[0] - i, y[0] - n + 1 + i);
        }
    }
    else if (*src == 'B')
    {
        cct_gotoxy(x[1], y[1] - n + 1);
        for (int i = 1; i <= n; ++i)
        {
            cct_setcolor(i, i);
            for (int j = 0; j < 2 * i; ++j)
                cout << " ";
            Sleep(50);
            cct_gotoxy(x[1] - i, y[1] - n + 1 + i);
        }
    }
    else if (*src == 'C')
    {
        cct_gotoxy(x[2], y[2] - n + 1);
        for (int i = 1; i <= n; ++i)
        {
            cct_setcolor(i, i);
            for (int j = 0; j < 2 * i; ++j)
                cout << " ";
            Sleep(50);
            cct_gotoxy(x[2] - i, y[2] - n + 1 + i);
        }
    }
    
    cct_gotoxy(10, 21);
    cct_setcolor(0, 7);
}

void move_disk(int n, char* src, char* dst, int disk, int startdisk, int leftdisk)
{
    int x[3] = { 15, 40, 65 };
    int y[3] = { 19, 19, 19 };
    leftdisk++;

    if (*src == 'A')
    {
        for (int i = 1; i < 11 - startdisk; ++i)
        {
            cct_showch(x[0] - disk + 1, y[0] - n + 2 - i, ' ', 0, 7, 2 * disk);
            cct_showch(x[0], y[0] - n + 2 - i, ' ', 15, 15, 2);
            cct_showch(x[0] - disk + 1, y[0] - n + 1 - i, ' ', disk, disk, 2 * disk);
            cct_setcolor(0, 7);
            Sleep(50);
        }
        cct_showch(x[0], 10, ' ', 15, 15, 2);
        for (int i = 0; i < 10; i++)
            cct_showch(0, i, ' ', 0, 7, 90);
        cct_setcolor(0, 7);
        if (*dst == 'B')
        {
            for (int i = 1; i <= 25; ++i)
            {
                cct_showch(x[0] - disk + i + 1, 9,' ',disk, disk, 2 * disk);
                cct_showch(x[0] - disk + i - disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[1] - disk + 1, 9 + i,' ', 0, 7, 2 * disk);
                cct_showch(x[1], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[1], 9, ' ', 0, 7, 2);
                cct_showch(x[1] - disk + 1, 10 + i,' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
        else if (*dst == 'C')
        {
            for (int i = 1; i <= 50; ++i)
            {
                cct_showch(x[0] - disk + i + 1, 9, ' ', disk, disk, 2 * disk);
                cct_showch(x[0] - disk + i - disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[2] - disk + 1, 9 + i, ' ', 0, 7, 2 * disk);
                cct_showch(x[2], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[2], 9, ' ', 0, 7, 2);
                cct_showch(x[2] - disk + 1, 10 + i, ' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
    }
    else if (*src == 'B')
    {
        for (int i = 1; i < 11 - startdisk; ++i)
        {
            cct_showch(x[1] - disk + 1, y[1] - n + 2 - i, ' ', 0, 7, 2 * disk);
            cct_showch(x[1], y[1] - n + 2 - i, ' ', 15, 15, 2);
            cct_showch(x[1] - disk + 1, y[1] - n + 1 - i, ' ', disk, disk, 2 * disk);
            cct_setcolor(0, 7);
            Sleep(50);
        }
        cct_showch(x[1], 10, ' ', 15, 15, 2);
        for (int i = 0; i < 10; i++)
            cct_showch(0, i, ' ', 0, 7, 90);
        cct_setcolor(0, 7);
        if (*dst == 'A')
        {
            for (int i = 1; i <= 25; ++i)
            {
                cct_showch(x[1] + disk - i - 1, 9, ' ', disk, disk, 2 * disk);
                cct_showch(x[1] + disk - i + disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[0] - disk + 1, 9 + i, ' ', 0, 7, 2 * disk);
                cct_showch(x[0], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[0], 9, ' ', 0, 7, 2);
                cct_showch(x[0] - disk + 1, 10 + i, ' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
        else if (*dst == 'C')
        {
            for (int i = 1; i <= 25; ++i)
            {
                cct_showch(x[1] - disk + i + 1, 9, ' ', disk, disk, 2 * disk);
                cct_showch(x[1] - disk + i - disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[2] - disk + 1, 9 + i, ' ', 0, 7, 2 * disk);
                cct_showch(x[2], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[2], 9, ' ', 0, 7, 2);
                cct_showch(x[2] - disk + 1, 10 + i, ' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
    }
    else if (*src == 'C')
    {
        for (int i = 1; i < 11 - startdisk; ++i)
        {
            cct_showch(x[2] - disk + 1, y[2] - n + 2 - i, ' ', 0, 7, 2 * disk);
            cct_showch(x[2], y[2] - n + 2 - i, ' ', 15, 15, 2);
            cct_showch(x[2] - disk + 1, y[2] - n + 1 - i, ' ', disk, disk, 2 * disk);
            cct_setcolor(0, 7);
            Sleep(50);
        }
        cct_showch(x[2], 10, ' ', 15, 15, 2);
        for (int i = 0; i < 10; i++)
            cct_showch(0, i, ' ', 0, 7, 90);
        cct_setcolor(0, 7);
        if (*dst == 'A')
        {
            for (int i = 1; i <= 50; ++i)
            {
                cct_showch(x[2] + disk - i - 1, 9, ' ', disk, disk, 2 * disk);
                cct_showch(x[2] + disk - i + disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[0] - disk + 1, 9 + i, ' ', 0, 7, 2 * disk);
                cct_showch(x[0], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[0], 9, ' ', 0, 7, 2);
                cct_showch(x[0] - disk + 1, 10 + i, ' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
        else if (*dst == 'B')
        {
            for (int i = 1; i <= 25; ++i)
            {
                cct_showch(x[2] + disk - i - 1, 9, ' ', disk, disk, 2 * disk);
                cct_showch(x[2] + disk - i + disk, 9, ' ', 0, 7, 2);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
            for (int i = 0; i < 10 - leftdisk; ++i)
            {
                cct_showch(x[1] - disk + 1, 9 + i, ' ', 0, 7, 2 * disk);
                cct_showch(x[1], 9 + i, ' ', 15, 15, 2);
                cct_showch(x[1], 9, ' ', 0, 7, 2);
                cct_showch(x[1] - disk + 1, 10 + i, ' ', disk, disk, 2 * disk);
                cct_setcolor(0, 7);
                Sleep(50);
            }
            for (int i = 0; i < 10; i++)
                cct_showch(0, i, ' ', 0, 7, 90);
        }
    }
    cct_setcolor(0, 7);
}

void input(int num)
{
    int n; // 层数
    char src, dst, tmp; // 柱子编号

    while (1)
    {
        cout << "请输入汉诺塔的层数(1-10)" << endl;
        cin >> n;

        if (n >= 1 && n <= 10) // 输入合法，开始汉诺塔
        {
            cin.clear(); // 清除输入缓存
            cin.ignore(10000, '\n');
            break; // 退出循环
        }

        cin.clear(); // 清除输入缓存
        cin.ignore(10000, '\n');

    }
    while (1)
    {
        cout << "请输入起始柱(A-C)" << endl;
        cin >> src;

        if ((int)(src) == 'A' || (int)(src) == 'B' || (int)(src) == 'C' || (int)(src) == 'a' || (int)(src) == 'b' || (int)(src) == 'c') // 输入合法，开始汉诺塔
        {
            cin.clear(); // 清除输入缓存
            cin.ignore(10000, '\n');
            break; // 退出循环
        }

        cin.clear(); // 清除输入缓存
        cin.ignore(10000, '\n');

    }
    while (1)
    {
        cout << "请输入目标柱(A-C)" << endl;
        cin >> dst;

        if ((int)(dst) == 'A' || (int)(dst) == 'B' || (int)(dst) == 'C' || (int)(dst) == 'a' || (int)(dst) == 'b' || (int)(dst) == 'c') // 输入合法，开始汉诺塔
        {
            if ((int)(dst) == (int)(src) || abs((int)(dst)-(int)(src)) == 32) // 起始和目标柱相同
            {
                int err;
                if ((int)(src) <= 'C') // 起始柱为大写
                    err = (int)(src);
                else if ((int)(dst) <= 'C') // 目标柱为大写
                    err = (int)(dst);
                else // 均为小写
                    err = (int)(src)-32;
                cout << "目标柱(" << err << ")不能与起始柱(" << err << ")相同" << endl;
            }
            else // 输入合法，开始汉诺塔
            {
                cin.clear(); // 清除输入缓存
                cin.ignore(10000, '\n');
                break; // 退出循环
            }
            cin.clear(); // 清除输入缓存
            cin.ignore(10000, '\n');
        }
    }
    if ((int)(src) >= 'a') // 转换为大写
        src = (int)(src)-32;

    if ((int)(dst) >= 'a') // 转换为大写
        dst = (int)(dst)-32;

    tmp = 'A' + 'B' + 'C' - (int)(src)-(int)(dst); // 计算中间柱

    if (num == 4 || num == 8)
    {
        while (1)
        {
            cout << "请输入移动速度(0-5: 0-按回车单步演示 1-延时最长 5-延时最短)" << endl;
            cin >> speed;
            if (speed >= 0 && speed <= 5) // 输入合法
            {
                cin.clear(); // 清除输入缓存
                cin.ignore(10000, '\n');
                break; // 退出循环
            }

            cin.clear();
            cin.ignore(10000, '\n');
        }
        cct_cls();

        cout << "从 " << src << " 移动到 " << dst << "，共 " << n << " 层，延时设置为 " << speed << endl;
    }

    if (src == 'A') // 起始柱为A
    {
        pegs[0] = n - 1; // 起始柱指针指向最右侧
        for (int i = 0; i < n; i++) // 初始状态
            disks[0][i] = n - i; // 盘子从大到小放入A柱
    }
    else if (src == 'B') // 起始柱为B
    {
        pegs[1] = n - 1;
        for (int i = 0; i < n; i++)
            disks[1][i] = n - i;
    }
    else if (src == 'C') // 起始柱为C
    {
        pegs[2] = n - 1;
        for (int i = 0; i < n; i++)
            disks[2][i] = n - i;
    }

    if (num == 3 || num == 4)
    {
        if(num ==4)
            cct_gotoxy(10, 22); // 移动光标到指定位置

        cout << "初始:               ";
        // 输出初始状态

        //下面同汉诺塔函数
        int spacea = 0, spaceb = 0, spacec = 0;
        cout << " A:";
        for (int i = 0; i < 10; i++)
        {
            if (disks[0][i] > 0)
            {
                cout << setw(2) << disks[0][i];
                spacea++;
            }
        }
        for (int i = 1; i < 2 * (10 - spacea) + 1; i++)
            cout << " ";

        cout << " B:";
        for (int i = 0; i < 10; i++)
        {
            if (disks[1][i] > 0)
            {
                cout << setw(2) << disks[1][i];
                spaceb++;
            }
        }
        for (int i = 1; i < 2 * (10 - spaceb) + 1; i++)
            cout << " ";

        cout << " C:";
        for (int i = 0; i < 10; i++)
        {
            if (disks[2][i] > 0)
            {
                cout << setw(2) << disks[2][i];
            }
        }
        cout << endl;
    }

    if (num == 4)
        output_col();

    if (num == 1 || num == 2 || num == 3 || num == 4)
        hanoi(n, &src, &tmp, &dst, num);

    if (num == 6 || num == 7)
        output(n, &src, &tmp, &dst, num);

    if (num == 4 || num == 7)
        cct_gotoxy(10, 23); // 移动光标到指定位置

    if (num == 8)
    {
        cct_cls();
        output_pillar(); // 输出柱子
        output_disk(n, &src); // 输出圆盘
        hanoi(n, &src, &tmp, &dst, num); // 汉诺塔演示
    }
    return;
}