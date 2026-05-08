#include "main.h"
#include "HX711.h"
#include "Buzzer.h"
#include "LCD1602.h"

unsigned long HX711_Buffer = 0;
unsigned long Weight_Maopi = 0;
unsigned long KEEP_Weight = 0;
long Threshold = 2000; //阈值
int Error = 0;
long Weight_Shiwu = 0;
unsigned char BuzzerR = 0;

unsigned char flag = 0;
bit switch_Error = 0;
bit switch_Threshold = 0;
bit Flag_ERROR = 0;
sbit speak= P1^7;

//校准参数
//因为不同的传感器特性曲线不是很一致，因此，每一个传感器需要矫正这里这个参数才能使测量值很准确。
//当发现测试出来的重量偏大时，增加该数值。
//如果测试出来的重量偏小时，减小改数值。
//该值可以为小数
#define GapValue 400

void Delay_ms(unsigned int xms)
{
	int k;
	for(k=0;k<xms;k++)
	{
		unsigned char data i, j;
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}

//****************************************************
//获取毛皮重量
//****************************************************
void Get_Maopi()
{
	Weight_Maopi = HX711_Read();	
} 

//****************************************************
//称重
//****************************************************
void Get_Weight()
{
	Weight_Shiwu = HX711_Read();
	Weight_Shiwu = Weight_Shiwu - Weight_Maopi;		//获取净重
	if(Weight_Shiwu >= 0)			
	{	
		Weight_Shiwu = (unsigned int)((float)Weight_Shiwu/GapValue) + Error + KEEP_Weight; 	//计算实物的实际重量
																		
																		
		if(Weight_Shiwu > Threshold)		//超重报警
		{
			Flag_ERROR = 1;	
		}
		else
		{
			Flag_ERROR = 0;
		}
	}
	else
	{
		Weight_Shiwu = 0;
	}
	
}

//扫描按键
void Scan_Key()
{
	if(KEY1 == 0)//去皮
	{
		Delay_ms(5);
		if(KEY1 == 0)
		{
			while(KEY1 == 0);
			if(switch_Error == 1 && switch_Threshold == 0) Error++;
			if(switch_Threshold == 1 && switch_Error == 0) 
			{
				Threshold += 100;
				if(Threshold >= 5000)Threshold = 5000;
			}
			if(switch_Error == 0)
			{
				Get_Maopi();			
				Error = 0;
				KEEP_Weight = 0;
			}
			
		}	
	}
	if(KEY2 == 0)//累计
	{
		Delay_ms(5);
		if(KEY2 == 0)
		{
			while(KEY2 == 0);
			if(switch_Error == 1 && switch_Threshold == 0) Error--;
			if(switch_Threshold == 1 && switch_Error == 0) 
			{
				Threshold -= 100;
				if(Threshold <= 100)Threshold = 100;
			}
			if(switch_Error == 0) KEEP_Weight = Weight_Shiwu;
		}	
	}
	if(KEY3 == 0)//调整++
	{
		Delay_ms(5);
		if(KEY3 == 0)
		{
			while(KEY3 == 0);
			switch_Error = !switch_Error;
		}	
	}
	if(KEY4 == 0)//调整--
	{
		Delay_ms(5);
		if(KEY4 == 0)
		{
			while(KEY4 == 0);
			switch_Threshold = !switch_Threshold;
		}	
	}
}


//****************************************************
//主函数
//****************************************************
void main()
{
  P1=0xf0;  
	/*这里为什么要给P1.0 1.1 1.2 1.3置0,因为这个开发板的液晶驱动和数码管驱动共用了,
	NPN三极管是高电平导通的,因为单片机的IO口默认开机都是1,为了给数码管断开,
	所以需要给数码管驱动手动置0. */
	LCD_Init();
	LCD_ShowString(1,1,"Welcome to use");
	Delay_ms(1000);		 //延时,等待传感器稳定
	Get_Maopi();				//称毛皮重量
	LCD_ShowString(1,1,"Threshold:");
	LCD_ShowString(2,1,"W:");
	while(1)
	{
		Get_Weight();			//称重
		Scan_Key();
		//显示当前重量
		if( Flag_ERROR == 1)//超重报警
		{
    	LCD_ShowString(2,11,"!Error");
			LED = !LED;
			Buzzer_Time(500);
			speak=0;
		}		
		else
		{			
			speak=1;
			LCD_ShowString(2,9,"K3:");
			LCD_ShowNum(2,12,switch_Error,1);
			LCD_ShowString(2,13,"K4:");
			LCD_ShowNum(2,16,switch_Threshold,1);
			LCD_ShowNum(1,11,Threshold,4);
		}
		LCD_ShowNum(2,3,Weight_Shiwu,4);
		LCD_ShowString(2,7,"g");
	}
}




