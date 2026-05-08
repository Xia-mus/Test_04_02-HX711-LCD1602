#include <REGX52.H>
#include <INTRINS.H>

sbit LCD1602_RS  =  P2^6;
sbit LCD1602_RW  =  P2^5;
sbit LCD1602_EN  =  P2^7;

#define LCD_Data P0

void LCD_Delay()
{
	unsigned char data i,j;
	_nop_();
	_nop_();
	_nop_();
	i  =  11;
	j  =  190;
	do
	{
		while (--j);
	} while (--i);
}

void LCD_WriteCommand(unsigned char Command)
{
	LCD1602_RS = 0;
	LCD1602_RW = 0;
	LCD_Data = Command;
	LCD1602_EN = 1;
	LCD_Delay();
	LCD1602_EN = 0;
	LCD_Delay();
}

void LCD_WriteData(unsigned char Data)
{
	LCD1602_RS = 1;
	LCD1602_RW = 0;
	LCD_Data = Data;
	LCD1602_EN = 1;
	LCD_Delay();
	LCD1602_EN = 0;
	LCD_Delay();
}

void LCD_SetCursor(unsigned char Line,unsigned char Column)
{
	if(Line == 1)
	{
		LCD_WriteCommand(0x80|(Column-1));
	}
	else if(Line == 2)
	{
		LCD_WriteCommand(0x80|(Column-1+0x40));
	}
}

void LCD_Init()
{
	LCD_WriteCommand(0x38);
	LCD_WriteCommand(0x0c);
	LCD_WriteCommand(0x06);
	LCD_WriteCommand(0x01);
}

int LCD_Pow(int X,int Y)
{
	unsigned char i;
	int Result = 1;
	for(i = 0;i < Y;i++)
	{
		Result *= X;
	}
	return Result;
}

void LCD_ShowString(unsigned char Line,unsigned char Column,char *String)
{
	unsigned char i;
	LCD_SetCursor(Line,Column);
	for(i = 0;String[i] != '\0';i++)
	{
		LCD_WriteData(String[i]);
	}
}

void LCD_ShowNum(unsigned char Line,unsigned char Column,unsigned int Number,unsigned char Length)
{
	unsigned char i;
	LCD_SetCursor(Line,Column);
	for(i = Length;i > 0;i--)
	{
		LCD_WriteData(Number / LCD_Pow(10,i - 1) % 10 + '0');
	}
}