//
#include <easyx.h>
#include <functional>
#include "drawFuncs.h"
#include "ButtonClass.h"
#include "btnSub.h"
#include "StateMach.h"
#include "ResClass.h"
#include "MapClass.h"
#include "PlayerClass.h"
#include "MapManagerClass.h"
#include "ExMenuManagerClass.h"
#include "AudioManagerClass.h" 
//#include <iostream>//t
	//
	ButtonClass::ButtonClass(
		float rleft, 
		float rtop,
		float rright,
		float rbottom, 
		LPCTSTR text,
		COLORREF color,
		std::function<void()>  func,
		bool avai,
		int style
	) :
		rx1(rleft),
		ry1(rtop),
		rx2(rright),
		ry2(rbottom),
		buttonText(text),
		buttonColor(color),
		callIt(func),
		isAvailable(avai),
		buttonStyle(style)
		{
			refresh();
		}
	//
	
void ButtonClass::refresh(){
	x1=relX(rx1);
	y1=relY(ry1);
	x2=relX(rx2);
	y2=relY(ry2);
}

void ButtonClass::changeColor(COLORREF color)
{
	buttonColor=color;
}
	
bool ButtonClass::isHover(int x,int y)
{
	if(isAvailable==0)
	{
		return 0;
	}
	if(x<=x2&&x>=x1&&y>=y1&&y<=y2)
	{
		hoverNow=1;
		return 1;
	}else
	{
		hoverNow=0;
		return 0;
	}
} 

bool ButtonClass::isHoverUnavai(int x,int y)
{	
	if(x<=x2&&x>=x1&&y>=y1&&y<=y2)
	{
		return 1;
	}else
	{
		return 0;
	}
} 
		
std::function<void()> ButtonClass::call()
{
	audioManager.play("sounds/click.wav");
	return callIt;
}

void ButtonClass::draw()
{
	
	COLORREF fillColor;
	int act=0;
	if(hoverNow)
	{
		fillColor=selected;
		act=1;
	}else
	{
		fillColor=buttonColor;		
	}
	switch(buttonStyle)
	{
		case SOLID_BTN: 		
			makeButton(x1,y1,x2,y2,fillColor,buttonText);
			break;
						
		case TEXT_BTN: 		
			plainTextButton(x1,y1,x2,y2,buttonText,act);
			break;
	}
		
}



	


////---
void NA(){
	return;
}
void termination(){
	exit(0);
}

void settings()
{
	stater.change(ENTERMENU_SETTING);
}

void resChange1080P()
{
	ResPara.changeResNow(R1080P);
	ResPara.resChange(1920,1080);
}

void resChange720P()
{
	ResPara.changeResNow(R720P);
	ResPara.resChange(1280,720);
}

void resChange360P()//Why did I even provided this...
{
	ResPara.changeResNow(R360P);
	ResPara.resChange(640,360);
}

void putTest()
{
	//drawTransIMG(100, 100, &PlayerFront, &PlayerFrontMask);
	//putimage(400,400,&PlayerIMG);
	//FlushBatchDraw();
	//drawTransIMG(300, 300, &Star, &StarMask);
//	putimage(0,0,&Grass);
	
}

void toMainMenu()
{
	MapClass* target =MapManager.getMap("home_Map");
	//MapClass* target =MapManager.getMap("plaza_Map");
	stater.mapNow = target;
	stater.change(MAINMENU);
	stater.addMenu(ExMenuManager.getBook("welcome"));
	Player.enterMap( 10, 10, target ,HOMEMAP);
	//Player.enterMap( 20, 10, target );
}






