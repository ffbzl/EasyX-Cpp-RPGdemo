#include <easyx.h>
#include <string>
#include <functional>
#include "BookMenuClass.h"
#include "ExtraMenuClass.h"
#include "PicManagerClass.h"
#include "drawFuncs.h"
#include "keysTrackClass.h" 
#include "StateMach.h" 



BookMenuClass::BookMenuClass(float rx, float ry)
: ExtraMenuClass(rx, ry)
{
	
}

void BookMenuClass::changePage()
{
	
;}

void BookMenuClass::changeWordsPerRow(int target)
{
	wordsPerRow=target;
}

std::function<void()> BookMenuClass::jamMessage()
{

	
		KeysChart.getMessage();
		int act = KeysChart.getAct();

		
		switch(act)
		{
			case 'z':
				changePage();
				break;
			case 'x':
				audioManager.play("sounds/page.wav");
				stater.addMenu(nullptr);
				break;
			case 'c':
				break;	
		}				
	
	return []{}; 
}

//WIN32处理长方形图片还真挺麻烦，舍弃 
//void BookMenuClass::draw()
//{	
//	static IMAGE* bookImage = PicManager.getMenuImage("Book");
//	static IMAGE* bookMaskImage = PicManager.getMenuMaskImage("Book");
//	drawTransIMG(x, y, bookImage, bookMaskImage);
//}

void BookMenuClass::draw()
{	
	static float rSizeX=0.4, rSizeY=0.7;
	drawBook(rSizeX,rSizeY);
	
	static float wordR = 0.03;
	int wordSize= relX(wordR);
	settextstyle(wordSize,0,"微软雅黑");
	
	for(int i=rowNow; i<rowNow+rowsPerPage&&i<text[pageNow].size(); i++)
	{
		LPCTSTR textNow =text[pageNow][i];
		
		int textWid = textwidth(textNow);
		
		int wordY = relY(0.5-(rSizeY/2)) + (i-rowNow)*(wordSize+0.002 )+0.002 ;
		int wordX =  relX(0.5) - textWid/2;
		
		outtextxy(wordX,wordY,textNow);
		
		
	}
	
}


void BookMenuClass::reset()
{
	rowNow=0;
}

//void testBook()
//{
//	testMenu.addText("欢迎");
//	testMenu.addText("以下为操作介绍");
//	testMenu.addText("按'W'向上移动");
//	testMenu.addText("按'A'向左移动");
//	testMenu.addText("按'S'向下移动");
//	testMenu.addText("按'D'向右移动");
//	testMenu.addText("按住'shift'来奔跑");
//	testMenu.addText("按'Z'向进行互动或确认，");
//	testMenu.addText("也可以在对话中翻页");
//	testMenu.addText("按'X'进行取消，闲置时按下会呼出菜单");
//	testMenu.addText("按'C'也可以跑，有些人喜欢这样");
//	testMenu.addText("\\ (^o^) /");
//	testMenu.addText("按'X'关闭");
//}



void drawBook(float rSizeX, float rSizeY)
{	
	int sizeX=relX(rSizeX), sizeY=relY(rSizeY);
	
	int left =  relX(0.5 - rSizeX/2);
	int right = relX(0.5 + rSizeX/2);
	int top = relY(0.5 - rSizeY/2);
	int bottom = relY(0.5 + rSizeY/2);
	
	setlinecolor(BLACK);
	setfillcolor(RGB(245, 235, 205));
	fillrectangle(left, top, right, bottom);
	
	
	
}








