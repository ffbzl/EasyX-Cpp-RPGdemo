#include <easyx.h>
#include "drawFuncs.h"
#include "ResClass.h"
#include "btnSub.h"
#include "PlayerClass.h"
#include "StateMach.h"
#include "PicManagerClass.h"
#include "MapManagerClass.h"
#include "ExMenuManagerClass.h"
#include "PauseMenuClass.h"
#include "SkillClass.h"
#include "ItemManagerClass.h"
#include <iostream>
using std::cout;
using std::endl;

void devicesInitialization()
{
	COLORREF bkcolor=   RGB(225, 235, 245)   ;
	setbkcolor(  bkcolor  );
	cleardevice();cout<<"#0"<<endl;

	PicManager.imgResize();cout<<"#1"<<endl;
	PicManager.imgInit();

	ExMenuManager.ExMenuInit();

	LOGFONT tempStyle;
	gettextstyle(&tempStyle);  
	tempStyle.lfQuality = ANTIALIASED_QUALITY;   cout<<"#3"<<endl; 
    settextstyle(&tempStyle);
    
	setlinestyle(PS_SOLID,3);
	setlinecolor(BLACK); 
	settextcolor(BLACK);
	setbkmode(TRANSPARENT);cout<<"#4"<<endl;
	for(int i=0; i<enterMenuSum; i++)
	{
		enterMenuBTN[i].refresh();
	}
	for(int i=0; i<enterMenuSettSum; i++)
	{
		enterMenuSettBTN[i].refresh();
	}
	Player.refresh();

	MapManager.mapRefresh();
	
	BeginBatchDraw();
	PauseMenu.init();
	FightMenu.init();
}

void resRefresh()
{
	for(int i=0; i<enterMenuSum; i++)
	{
		enterMenuBTN[i].refresh();
	}
	for(int i=0; i<enterMenuSettSum; i++)
	{
		enterMenuSettBTN[i].refresh();
	}
}

int relX(float rate)
{
	return ResPara.tranW(rate);
}

int relY(float rate)
{
	return ResPara.tranH(rate);
}//I'm just lazy about these...

void drawArrow(int x1, int y1, int x2, int y2,COLORREF color)
{
	//middle left:(x1+(x2+x1)/20   ,  (y1+y2)/2  )
	setlinecolor(color);
	int oriX=x1+(x2+x1)/80,oriY=(y1+y2)/2;
	//int oriX=x1,oriY=(y1+y2)/2;
	line(oriX, oriY, (x1+x2)/2, y1+(y2+y1)/80);
	line(oriX, oriY, x2-(x2+x1)/80, oriY);
	line(oriX, oriY, (x1+x2)/2, y2-(y2+y1)/80);
}//I hate managing IMAGE objects , so i did this instead of loading an arrow image LOL.

void drawTransIMG(int x, int y, IMAGE* img, IMAGE* imgM)
{
	putimage(x, y, imgM, SRCAND);
	putimage(x, y, img, SRCPAINT);
}

void makeButton(int x1, int y1, int x2, int y2,COLORREF color,LPCTSTR buttonText)
{
	setlinecolor(BLACK);
	setfillcolor(color);
	fillrectangle(x1,y1,x2,y2);
	
	
	int charHei=(y2-y1)*0.5;
	settextstyle(charHei,0,"Î¢ÈíÑÅºÚ");
	
	int textWid=textwidth(buttonText);
	int textX=(x1+x2)/2-textWid/2;
	int textY=y1+(y2-y1)*0.25;
	outtextxy(textX,textY,buttonText);
	
}


void plainTextButton(int x1, int y1, int x2, int y2,LPCTSTR buttonText,int act)
{
	setlinecolor(BLACK);
	int charHei=(y2-y1)*0.5;
	settextstyle(charHei,0,"Î¢ÈíÑÅºÚ");
	
	int textWid=textwidth(buttonText);
	int textX=(x1+x2)/2-textWid/2;
	int textY=y1+(y2-y1)*0.25;
	outtextxy(textX,textY,buttonText);
	
	if(act)
	{
		line(x1,y2,x2,y2);
	}
	
	
	
}




void drawEnterMenu()
{
	for(int i=0; i<enterMenuSum; i++)
	{		
		enterMenuBTN[i].draw();
	}	

	
}
void drawEnterMenu_Setting(){
	drawEnterMenu();
	for(int i=0; i<enterMenuSettSum; i++)
	{
		enterMenuSettBTN[i].draw();
	}
	int xEnd = enterMenuSettBTN[0].x2;
	ButtonClass* target = &enterMenuSettBTN[ResPara.getResNow()];
	drawArrow(target->x2,target->y1,xEnd,target->y2,BLACK);
}

void drawMainMenu()
{

	Player.mapNow->draw();

	Player.draw();

	ItemManager.newDraw();
} 

void outTextMid(int left,int right, int y, LPCTSTR text)
{
	int textWid=textwidth(text);
	int mid=(left+right)/2;
	outtextxy(mid-textWid/2,y,text);
}







