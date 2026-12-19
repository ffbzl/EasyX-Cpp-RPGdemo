#include "EnemySlot.h"
#include "BuffClass.h"
#include "FightMenuClass.h"
#include "PlayerClass.h"
#include "PicManagerClass.h"
#include <vector>
#include <iostream>
using std::cout;
using std::endl;

EnemySlot::EnemySlot(int Left, int Top)
:left(Left),top(Top)
{
	
}

void EnemySlot::resize(int Left, int Top)
{
	left=Left;
	top=Top;
}



void EnemySlot::drawBuff()
{
	int Wid=relX(rBuffX);
	int Hei=Wid;
	std::vector<BuffClass>& buffs=enemy->status.buffs;
	settextstyle(Hei,0,"Î¢ÈíÑÅºÚ");
	for(int i=0; i<buffs.size(); i++)
	{
		IMAGE* img=PicManager.getBuffPic(buffs[i].codeName);
		putimage(left+relX(rSizeX+0.01),top+i*Hei,img);
		int life=buffs[i].lifeTime;
		std::string str="";
		str+=std::to_string(life);
		outtextxy(left+relX(rSizeX+0.01)+relX(0.04),top+i*Hei,str.c_str());
	}
	
}

void EnemySlot::drawDamage()
{
	int Hei=relX(0.03);
	settextstyle(Hei,0,"Î¢ÈíÑÅºÚ");
	std::string str;
	
	std::vector<BuffClass> buffBefore= enemy->status.buffs;
	int hpBefore=enemy->status.hp;
	
	std::vector<BuffClass> PbuffBefore = Player.belongings.status.buffs;
	int PhpBefore=Player.belongings.status.hp;
	
	FightMenu.skillNow->doIt(&(enemy->status));
	int hpNow=enemy->status.hp;
	
	
	
	
	int damage=hpNow-hpBefore;
	
	enemy->status.hp=hpBefore;
	enemy->status.buffs=buffBefore;
	
	Player.belongings.status.hp=PhpBefore;
	Player.belongings.status.buffs=PbuffBefore;
	
	str+=std::to_string(damage);
	
	outtextxy(left,top-Hei,str.c_str());
}

void EnemySlot::draw()
{
	if(isAlive)
	{
		
		drawTransIMG(left,top,enemy->pic, enemy->picM);
		float hp = enemy->status.hp; 
		float maxhp= enemy->status.maxhp;
		float rate= hp/maxhp;
		int sizeY=relY(0.06);
		int right=left+relX(rSizeX);
		int bottom =top+relX(rSizeY);	
			
		settextstyle(sizeY,0,"Î¢ÈíÑÅºÚ");
		setlinecolor(BLACK);
		rectangle(left,bottom+relY(0.02),right,bottom+relY(0.02)+sizeY);
		setfillcolor(RED);
		int tRight= left+(right-left)*rate;
		solidrectangle(left,bottom+relY(0.02),tRight,bottom+relY(0.02)+sizeY);
		
		std::string str;
		str+=std::to_string((int)hp);
		str+=" / ";
		str+=std::to_string((int)maxhp);
		outTextMid(left,right,bottom+relY(0.02)+sizeY,str.c_str());
		
		drawBuff();
	}
}

void EnemySlot::highLight()
{
	rectangle(left,top,left+relX(rSizeX),top+relX(rSizeY));
	drawDamage();
}















