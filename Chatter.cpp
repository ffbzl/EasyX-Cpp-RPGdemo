#include "Chatter.h"
#include "StateMach.h"
#include "PlayerClass.h"
#include "ExMenuManagerClass.h"

Chatter::Chatter(int Row, int Col)
:row(Row),column(Col)
{
	
}

void Chatter::draw()
{
	if(dia->isActive)
	{
		drawWithDirection();
		return;
	}
	int x= Player.mapNow->nowX + column*Player.mapNow->sizeX;
	int y= Player.mapNow->nowY + row*Player.mapNow->sizeY;
	
	drawTransIMG(x,y, pic[DOWN], picM[DOWN]);
	
}

void Chatter::drawWithDirection()
{
	int picNow =Player.picNow;
	switch(picNow)
	{
		case UP:
			picNow=DOWN;
			break;
		case DOWN:
			picNow=UP;
			break;
		case LEFT:
			picNow=RIGHT;
			break;
		case RIGHT:
			picNow=LEFT;
			break;			
	}
	
	
	int x= Player.mapNow->nowX + column*Player.mapNow->sizeX;
	int y= Player.mapNow->nowY + row*Player.mapNow->sizeY;
	
	drawTransIMG(x,y, pic[picNow], picM[picNow]);
	
}

void Chatter::active()
{
	stater.addMenu(dia);
} 

bool Chatter::find(myPair input)
{
	int i=input.i;
	int j=input.j;
	if(row==i&&column==j)
	{
		return true;
	}
	return false;
}

Chatter getHomeChatter(int i, int j)
{
	Chatter ret(i,j);
	ret.pic[UP]=PicManager.getMenuImage("MaruB");
	ret.picM[UP]=PicManager.getMenuMaskImage("MaruB");
	ret.pic[DOWN]=PicManager.getMenuImage("MaruF");
	ret.picM[DOWN]=PicManager.getMenuMaskImage("MaruF");
	ret.pic[LEFT]=PicManager.getMenuImage("MaruL");
	ret.picM[LEFT]=PicManager.getMenuMaskImage("MaruL");
	ret.pic[RIGHT]=PicManager.getMenuImage("MaruR");
	ret.picM[RIGHT]=PicManager.getMenuMaskImage("MaruR");
	
	ret.dia=ExMenuManager.getDia("homeChat1");
	
	return ret;
}

Chatter getGuider(int i, int j)
{
	Chatter ret(i,j);
	ret.pic[UP]=PicManager.getMenuImage("GuideB");
	ret.picM[UP]=PicManager.getMenuMaskImage("GuideB");
	ret.pic[DOWN]=PicManager.getMenuImage("GuideF");
	ret.picM[DOWN]=PicManager.getMenuMaskImage("GuideF");
	ret.pic[LEFT]=PicManager.getMenuImage("GuideL");
	ret.picM[LEFT]=PicManager.getMenuMaskImage("GuideL");
	ret.pic[RIGHT]=PicManager.getMenuImage("GuideR");
	ret.picM[RIGHT]=PicManager.getMenuMaskImage("GuideR");
	
	ret.dia=ExMenuManager.getDia("guideChat");
	
	return ret;
}













