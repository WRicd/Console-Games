//2351908 ÊÓ´« ÍõÑåå·
#pragma once

#include<iostream>
#include<iomanip>
#include<cstdlib>
#include<conio.h>
#include<ctime>
#include<Windows.h>
#include"cmd_console_tools.h"

void one(int(*p)[10]);
void two(int(*p)[10]);
void three(int(*p)[10]);
void four(int(*p)[10]);
void five(int(*p)[10]);
void six(int(*p)[10]);
void seven(int(*p)[10]);
void eight(int(*p)[10]);
void nine(int(*p)[10]);

void menu();
void end();
void print(int(*p)[10], int rows, int cols, int(*rout)[2]);
void check_rows_cols(int* rc);
void init(int* rows, int* cols, int(*p)[10]);
void check_balls(int(*balls)[10], int(* flag)[10], int rows, int cols);
int print_colornum(int(*p)[10], int(*flag)[10], int rows, int cols, int choice);
void down_zero(int(*p)[10], int(*flag)[10], int rows, int cols);
void refill_zero(int(*ball)[10], int(*flag)[10], int rows, int cols);
bool mark_swap(int(*ball)[10], int rows, int cols, int(*flag)[10], int x1, int y1, int x2, int y2);
bool find_swap(int(*ball)[10], int(*flag)[10], int rows, int cols);
void print_console1(int rows, int cols, int(*p)[10]);
void print_console2(const int rows, const int cols, int(*p)[10], int(*flag)[10], int n);
void remove_and_down(int(*ball)[10], int(*flag)[10], int rows, int cols);
bool refill(int(*ball)[10], int(*flag)[10], int rows, int cols);
void print_hint(int(*ball)[10], int(*flag)[10], int rows, int cols);
void mouse_begin(int rows, int cols, int(*p)[10], int(*flag)[10], int xy[2]);
int exchange_balls(int rows, int cols, int(*ball)[10], int(*flag)[10], int begin[2], int final[2]);