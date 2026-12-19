#include "ItemManagerClass.h"
#include "PlayerClass.h"
#include <easyx.h>
#include <iostream>
using std::cout;
using std::endl;

void ItemManagerClass::Init()
{
	newItems.reserve(20);
	newItemsTime.reserve(20);
	
	itemList["HealPotion"]=
	SkillClass("治疗药水",
		[](FightStatus* target)
		{
			Player.belongings.status.heal(100);
		}
	,true);
	itemDescribe["治疗药水"]="恢复100点HP.";
	
	itemList["ArmorPotion"]=
	SkillClass("硬皮药水",
		[](FightStatus* target)
		{
			Player.belongings.status.addBuff(getArmor30(3));
		}
	,true);
	itemDescribe["硬皮药水"]="增加30点防御,持续3回合.";
	
	itemList["StrengthPotion"]=
	SkillClass("力量药水",
		[](FightStatus* target)
		{
			Player.belongings.status.addBuff(getStrength15(3));
		}
	,true);
	itemDescribe["力量药水"]="增加15点攻击力,持续3回合.";
	
	itemList["RabbitMeat"]=
	SkillClass("烤兔子肉",
		[](FightStatus* target)
		{
			Player.belongings.status.heal(80);
		}
	,true);
	itemDescribe["烤兔子肉"]="不好吃，但是恢复80点HP";
	
	itemList["MaxHPPotion"]=
	SkillClass("老姐的珍藏",
		[](FightStatus* target)
		{
			Player.belongings.status.maxhp+=100;
			Player.belongings.status.hp+=100;
		}
	,true);
	itemDescribe["老姐的珍藏"]="增加100点最大HP";
	
	
	Player.belongingsInit();
}

SkillClass* ItemManagerClass::getItem(string input)
{
	return &itemList[input];
}

LPCTSTR ItemManagerClass::getDescribe(string input)
{
	return itemDescribe[input].c_str();
}

void ItemManagerClass::give(SkillClass* item, int quantity)
{

	newItems.push_back({*item,quantity});
	newItemsTime.push_back(GetTickCount());
	for(auto & x:playerItems)
	{
		if(lstrcmp(x.first.name,item->name)==0)
		{
			x.second+=quantity;
			return;
		}
	}
	playerItems.push_back({*item,quantity});
	
}

void ItemManagerClass::addItem(SkillClass* item, int quantity)
{

	for(auto & x:playerItems)
	{
		if(lstrcmp(x.first.name,item->name)==0)
		{
			x.second+=quantity;
			return;
		}
	}
	playerItems.push_back({*item,quantity});
	
}

void ItemManagerClass::newCheck()
{
	static int timeGap=3000;
	
	u64 timeNow=GetTickCount();
	int eraseCount=0;
	for(int i=0; i<newItems.size(); ++i)
	{
		if(timeNow-newItemsTime[i]>=timeGap)
		{
			++eraseCount;
		}
	}
	
	while(eraseCount)
	{
		auto it1=newItemsTime.begin();
		auto it2=newItems.begin();
		newItemsTime.erase(it1);
		newItems.erase(it2);
		
		eraseCount--;
	}
	
}

void ItemManagerClass::newDraw()
{
	if(newItems.size()==0)
	{
		return;
	}

	newCheck();
	
	int Hei=relX(0.05);
	settextstyle(Hei,0,"微软雅黑");
	settextcolor(WHITE);
	for(int i=0; i<newItems.size(); ++i)
	{
		pair<SkillClass,int>& x =newItems[i];

		string str;
		str+="你获得了 ";
		str+=std::to_string(x.second);str+="X ";

		str+=x.first.name;
	
		outtextxy(0,i*Hei,str.c_str());
	}
	settextcolor(BLACK);
	
}

void ItemManagerClass::selfCheck()
{
	for(auto it = playerItems.begin(); it!=playerItems.end(); )
	{
		if((*it).second==0)
		{
			it=playerItems.erase(it);
		}else
		{
			++it;
		}
	}
	
}










































