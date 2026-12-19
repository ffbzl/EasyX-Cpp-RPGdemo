#include <easyx.h>
#include "DiaMenuClass.h"
#include "PicManagerClass.h"
#include "drawFuncs.h"
#include "keysTrackClass.h"
#include "StateMach.h"

DiaMenuClass::DiaMenuClass(float rx, float ry)
: ExtraMenuClass(rx, ry)
{
	
}

void DiaMenuClass::reset()
{
	pageNow=0;
}

void DiaMenuClass::changePage()
{
	int pageMax=text.size()-1;
	if(pageNow<pageMax)
	{
		pageNow++;
	}else
	{
		isActive=0;
		stater.addMenu(nullptr);
		reset();
	}
	audioManager.play("sounds/page.wav");
	
}

void DiaMenuClass::draw()
{
	isActive=true;
	//0.15 0.65
	//0.7,0.3
	static float rSizeX=0.7, rSizeY=0.3;
	

	drawDiaMenu(x,y,rSizeX,rSizeY);
	
	static float wordR = 0.03;
	int wordSize= relX(wordR);
	settextstyle(wordSize,0,"微软雅黑");
	
	for(int i=rowNow; i<rowNow+rowsPerPage&&i<text[pageNow].size(); i++)
	{
		LPCTSTR textNow =text[pageNow][i];
		
		int wordY = relY(0.65)+ (i-rowNow)*(wordSize+relY(0.002) )+relY(0.002) ;
		int wordX = relX(0.15) + wordSize;
		
		outtextxy(wordX,wordY,textNow);
		
		
	}
	
	if(!ifOption)
	{
		if(ifHave.find(pageNow)!=ifHave.end())
		{
			preOptionFuncs[pageNow](this);
			ifOption=true;
		}
	}else
	{
		int sum = options.size();
		int opSizeX=relX(0.65);
		int opSizeY=relY(0.4/sum);
		int gapY=relY(0.1/(sum-1));
		
		int opStartX = (relX(1)-opSizeX)/2;
		int opEndX   = opStartX+opSizeX;
		
		if(smallText)
		{
			settextstyle(opSizeY/3,0,"微软雅黑");
		}else
		{
			settextstyle(opSizeY/2,0,"微软雅黑");
		}
		for(int i=0; i<sum; i++)
		{
			int top=gapY*(i+1)+opSizeY*i;
			fillrectangle(opStartX,top,opEndX,top+opSizeY);
			int textWid=textwidth(options[i]);
			int textX = relX(1)/2-textWid/2;
			top+=opSizeY/4;
			outtextxy(textX,top,options[i]);
		}
		int i=optionNow;
		setlinecolor(RGB(70,130,180));
		line(opStartX+relX(0.01),gapY*(i+1)+opSizeY*(i+1)-relY(0.01),opEndX-relX(0.01),gapY*(i+1)+opSizeY*(i+1)-relY(0.01));
		
	} 
	
}

std::function<void()> DiaMenuClass::jamMessage()
{
		if(ifOption)
		{
			return jamMessageOp();
		}
	
		KeysChart.getMessage();
		int act = KeysChart.getAct();

		
		switch(act)
		{
			case 'z':
				changePage();
				break;	
		}				
	
	return []{}; 
}

std::function<void()> DiaMenuClass::jamMessageOp()
{
	int act = KeysChart.getMenuMessage();

		
		switch(act)
		{
			case 'w':
				moveOpNow(VK_UP);
				break;
			case 's':
				moveOpNow(VK_DOWN);
				break;
			case 'z':
				changePage();
				stater.addMenu(nullptr);
				optionFuncs[optionNow]();
				optionClear();
				isActive=0;
				reset();
				break;	
		}				
	
	return []{}; 
}

void DiaMenuClass::moveOpNow(int act)
{
	switch(act)
	{
		case VK_UP:
			if(optionNow>0)
			{
				optionNow--;
				audioManager.play("sounds/move.wav");
			}
			break;
		case VK_DOWN:
			if(optionNow+1<options.size())
			{
				optionNow++;
				audioManager.play("sounds/move.wav");
			}
			break;	
	}
}

void DiaMenuClass::optionClear()
{
	ifOption = false;
	optionNow = 0;
	options.clear();
	optionFuncs.clear();
	
}

void DiaMenuClass::addOption(std::function<void(DiaMenuClass*)> inputFunc)
{
	int pos=text.size()-1;
	ifHave.emplace(pos);
	preOptionFuncs[pos]=inputFunc;
		
}



//---

void drawDiaMenu(int x, int y,float rSizeX, float rSizeY)
{
	int sizeX=relX(rSizeX), sizeY=relY(rSizeY);
	
	int left =  x;
	int right = x+sizeX;
	int top = y;
	int bottom = y+sizeY;
	
	setlinecolor(BLACK);
	setfillcolor(RGB(245, 235, 205));
	fillrectangle(left, top, right, bottom);
	
	
	
}



//void testDia()
//{
//	testMenu.addText("一二三四五一二三四五一二三四五一二三四五一二三四五一二三四五");
//	testMenu.addText("第一2行");
//	testMenu.addText("第一3行");
//	testMenu.addText("第一行4");
//	testMenu.addText("第一行5");
//}








