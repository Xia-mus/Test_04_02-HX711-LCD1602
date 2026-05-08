#ifndef __MAIN_H__
#define __MAIN_H__


#include <reg52.h>

//IO设置

sbit KEY1 = P3^1;
sbit KEY2 = P3^0;
sbit KEY3 = P3^2;
sbit KEY4 = P3^3;  

sbit LED = P2^2;

//函数或者变量声明
extern void Get_Maopi();
extern void Get_Weight();
extern void Scan_Key();


#endif