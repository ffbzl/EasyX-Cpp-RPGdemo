#include "BelongingsClass.h"
#include "PlayerClass.h"
#include "BuffClass.h"
#include "ItemManagerClass.h" 
#include "AudioManagerClass.h" 





BelongingsClass playerSkillsInit()
{
	BelongingsClass ret;
	FightStatus status(300,10);
	ret.status=status;

	ret.skills.push_back
	( SkillClass( "Õ¶»÷" , [](FightStatus* target)
	{
		int damage=30;
		damage+=Player.belongings.status.atk;
		target->hit(damage);
	}	 
	,0,"sounds/sword.wav") );
	
	ret.skills.push_back
	( SkillClass( "Éä»÷" , [](FightStatus* target)
	{
		int damage=60;
		damage+=Player.belongings.status.atk;
		target->hit(damage);
		Player.belongings.status.addBuff(getWeaken10(1)) ;
	} 
	,0,"sounds/bow.wav") );
	
	ret.skills.push_back
	( SkillClass( "Ëé¼×»÷" , [](FightStatus* target)
	{
		int damage=20;
		damage+=Player.belongings.status.atk;
		target->hit(damage);
		target->addBuff(getWeaken30(3));
	} 
	,0,"sounds/strike.wav") );
	
	ret.skills.push_back
	( SkillClass( "·ÅÑª" , [](FightStatus* target)
	{
		int damage=10;
		damage+=Player.belongings.status.atk;
		target->hit(damage);
		target->addBuff(getBleed20(3));
	} 
	,0,"sounds/sword.wav") );
	
	ret.skills.push_back
	( SkillClass( "·ÀÓù" , [](FightStatus* target)
	{
	Player.belongings.status.addBuff(getArmor30(1));
	} 
	,true,"sounds/armor.wav") );
	
	ItemManager.addItem(ItemManager.getItem("HealPotion"),2);
	ItemManager.addItem(ItemManager.getItem("ArmorPotion"),2);
	ItemManager.addItem(ItemManager.getItem("StrengthPotion"),2);
	
	return ret;
}

void BelongingsClass::hit(int damage)
{
	bool isKilled=status.hit(damage);
	if(isKilled)
	{
		death();
	}
}

void BelongingsClass::death()
{
	stater.change(MAINMENU);
}









