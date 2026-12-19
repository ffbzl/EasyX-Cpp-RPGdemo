#include "PauseMenuClass.h"
#include "ItemManagerClass.h"
#include "drawFuncs.h"
#include <iostream>
using std::cout;
using std::endl;



PauseMenuClass::PauseMenuClass()
{
	slots.resize(8);
}

void PauseMenuClass::slotsInit()
{
	int left = relX(0.35);
	int right = relX(0.8);
	int top = relY(0.2);
	int bottom = relY(0.8);
	int sizeY=(bottom-top)/4;
	int sizeX=(right-left)/2;
	for(int i=0; i<4; i++)
	{
		slots[i].resize(left,top+i*sizeY,left+sizeX,top+(i+1)*sizeY);
	}
	for(int i=4; i<8; i++)
	{
		slots[i].resize(left+sizeX,top+(i-4)*sizeY,left+sizeX*2,top+(i-3)*sizeY);
	}
}

void PauseMenuClass::toCancel()
{
	clearSlots();
	activeOp=CANCEL;
}

void PauseMenuClass::resume()
{
	KeysChart.reset();
	stater.change(MAINMENU);
}

void PauseMenuClass::item()
{
	activeOp=ITEM;
	for(int i=0; i<slots.size()&&i<ItemManager.playerItems.size(); ++i)
	{
		slots[i].load(&(ItemManager.playerItems[i].first),ItemManager.playerItems[i].second);
	}
}
void PauseMenuClass::save()
{
	
}
void PauseMenuClass::load()
{
	
}
void PauseMenuClass::leave()
{
	setlinecolor(RGB(250, 250, 245));
	setfillcolor(RGB(70, 130, 180));
	
	int left = relX(0.3);
	int right = relX(0.7);
	int top = relY(0.3);
	int bottom = relY(0.7);
	fillrectangle(left,top,right,bottom);
	
	int charHei= (bottom-top)/3;
	
	settextstyle(charHei,0,"Î¢ÈíÑÅºÚ");
	
	LPCTSTR outText = "°´ZÈ·ÈÏÍË³ö";
	int textWid=textwidth(outText);
	int textHei=textheight(outText);
	
	int textX = relX(1)/2 - textWid/2 ;
	int textY = relY(1)/2 - textHei/2 ;
	
	outtextxy(textX,textY,outText);

	


	FlushBatchDraw();
	while(1)
	{
		
		int act = KeysChart.getMenuMessage();
		switch(act)
		{
			
			case 'z':
				exit(0);
				break;
			case 'x':
				return;
				break;	
		}

	}
	
	return;
}

void PauseMenuClass::doIt()
{
	
	
	switch(posNow)
	{
		case RESUME:
			resume();
			break;
		case ITEM:
			item();
			break;			
		case LOAD:
			load();
			break;	
		case SAVE:
			save();
			break;
		case LEAVE:
			 leave();
			break;		
	}
	
}

void PauseMenuClass::movePosNow(int act)
{
	switch(act)
	{
		case 'w':
			if(posNow!=0)
			{
				posNow--;
			}else
			{
				posNow=posNowMax;
			}
			
			break;
		case 's':
			if(posNow!=posNowMax)
			{
				posNow++;
			}else
			{
				posNow=0;
			}
				
			break;	
	}
}

void PauseMenuClass::moveSlot(int direction)
{
	switch(direction)
	{
		case 'w':
			if(slotPos!=0&&slotPos!=4)
			{
				slotPos-=1;
			}
			break;
		case 's':
			if(slotPos!=3&&slotPos!=7)
			{
				slotPos+=1;
			}
			break;
		case 'a':
			if(slotPos==4||slotPos==5||slotPos==6||slotPos==7)
			{
				slotPos-=4;	
			}
			break;
		case 'd':
			if(slotPos==0||slotPos==1||slotPos==2||slotPos==3)
			{
				slotPos+=4;	
			}
			break;				
	}
}

void PauseMenuClass::invasion()
{
	KeysChart.reset();
	stater.change(PAUSE);
	posNow=0; 
}

std::function<void()> PauseMenuClass::getMessage()
{
	int act=KeysChart.getMenuMessage();
	processMessage(act);		
					
	return []{};										
}

void PauseMenuClass::processMessage(int act)
{
	if(activeOp==CANCEL)
	{
		switch(act)
			{			
			case 'w':
			case 's':	
				movePosNow(act);
				break;
					
			case 'z':	
				doIt();
				break;
				
			case 'x':	
				resume();
				break;
				
			}
	}else
	
	if(activeOp==ITEM)
	{
		switch(act)
			{			
			case 'w':
			case 's':
			case 'a':
			case 'd':	
				moveSlot(act);
				break;
					
			case 'z':	
				doIt();
				break;
				
			case 'x':	
				toCancel();
				break;
				
			}
	}
	
}

void PauseMenuClass::draw()
{
	setlinecolor(RGB(250, 250, 245));
	setfillcolor(RGB(70, 130, 180)); 
	
	int left = relX(0.2);
	int right = relX(0.8);
	int top = relY(0.2);
	int bottom = relY(0.8);
	
	int buttonSizeX = relX(0.15);
	int buttonSizeY = (bottom-top)/5;
	
	fillrectangle(left,top,right,bottom);
	
	line(left+buttonSizeX, top, left+buttonSizeX , bottom);
	
	int charHei= buttonSizeY;
	
	settextstyle(charHei,0,"Î¢ÈíÑÅºÚ");
	
	int textWid=textwidth("Á©×Ö");
	int textX = left + buttonSizeX/2 - textWid/2;
	
	
	
	for(int i=1; i<=4; i++)
	{
		line(left, top+i*buttonSizeY , left+buttonSizeX, top+i*buttonSizeY);
	}
	
	outtextxy( textX, top,"¼ÌÐø");
	outtextxy( textX, top+buttonSizeY,"µÀ¾ß");
	outtextxy( textX, top+2*buttonSizeY,"¶ÁÈ¡");
	outtextxy( textX, top+3*buttonSizeY,"´æµµ");
	outtextxy( textX, top+4*buttonSizeY,"ÍË³ö");
	
	int nowHei = top+(posNow+1)*buttonSizeY-relY(0.01);
	line (left+relX(0.01), nowHei, left+buttonSizeX-relX(0.01), nowHei );
	
	switch(activeOp)
	{
		case ITEM:
			drawItems();
			break;
	}
	
}

void PauseMenuClass::drawItems()
{
//	settextstyle(relY(0.05),0,"Î¢ÈíÑÅºÚ");
	for(auto &x:slots)
	{
		x.drawNum();
	}
	int left,right,top;
	

	left = slots[slotPos].left+relX(0.01);
	right = slots[slotPos].right-relX(0.01);
	top = slots[slotPos].bottom-relY(0.01);

	line(left,top,right,top);
	if(slots[slotPos].isActive)
	{ 
		int left = relX(0.8);
		int right = relX(0.98);
		int top = relY(0.2);
		int bottom = relY(0.4);
		fillrectangle(left,top,right,bottom);
		LPCTSTR text=ItemManager.getDescribe(slots[slotPos].text);
		int Hei=relY(0.03);
		settextstyle(Hei,0,"Î¢ÈíÑÅºÚ");
		int textWid = textwidth(text);
		outTextMid(left,right,(bottom+top)/2-Hei/2,text);
	}
}

void PauseMenuClass::init()
{
	slotsInit();
}

void PauseMenuClass::clearSlots()
{
	for(auto & x:slots)
	{
		x.clear();
	}
}

void PauseMenuClass::refresh()
{
	for(auto & x:slots)
	{
		x.refresh();
	}
}












