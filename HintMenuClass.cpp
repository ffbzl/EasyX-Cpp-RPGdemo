#include <easyx.h>
#include "HintMenuClass.h"
#include "StateMach.h"
#include "PicManagerClass.h"
#include "drawFuncs.h"
#include "msgFuncs.h"

HintMenuClass::HintMenuClass(bool type, float rx, float ry, u64 existTimeT)
: ExtraMenuClass(rx,ry), hintType(type), existTime(existTimeT)
{
	
}

bool HintMenuClass::shallWeClose()
{
	u64 timeNow ;
	switch(hintType)
	{
		case EXIST:
			timeNow = GetTickCount();
			if( (timeNow - startTime) >= existTime*1000)
			{
				return true;
			}else
			{
				return false;
			}
			break;
			
		case CONDITIONAL:
			return judgeFunc();
			break;
	}
	
	return false;
}


void HintMenuClass::draw()
{
	if(didWeShowed)
	{
		return;
	}
	
	if(startTime==0)
	{
		startTime=GetTickCount();
	}
	
	static IMAGE* img = PicManager.getMenuImage("Hint"); 
	static IMAGE* imgM = PicManager.getMenuMaskImage("Hint"); 
	drawTransIMG( x, y, img, imgM);
	
	static float wordR = 0.03;
	int wordSize= relX(wordR);
	settextstyle(wordSize,0,"微软雅黑");
	
	for(int i=rowNow; i<rowNow+rowsPerPage&&i<text[pageNow].size(); i++)
	{
		LPCTSTR textNow =text[pageNow][i];
		
		int wordY = 0 + (i-rowNow)*(wordSize+relY(0.002) )+relY(0.02) ;
		int wordX = relX(0.01);
		
		outtextxy(wordX,wordY,textNow);
		
		
	}
	
	
}

std::function<void()> HintMenuClass::jamMessage()
{
	if(didWeShowed || shallWeClose())
	{
		didWeShowed=true;
		stater.addMenu(nullptr);
	}
	
	return mainMenuMessage();
}


void HintMenuClass::addJudgeFunc(std::function<bool()> input)
{
	judgeFunc=input;
}

void HintMenuClass::reset()
{
	startTime = 0;
}

//void testHint()
//{
//	testMenu.addText("这是第一行一二");
//	testMenu.addText("这是第二行");	
//	testMenu.addText("这是第3行");	
//	testMenu.addText("这是第二4行");	
//	testMenu.addText("这是第二5行");	
//	testMenu.addText("这是第二6行");	
//}

