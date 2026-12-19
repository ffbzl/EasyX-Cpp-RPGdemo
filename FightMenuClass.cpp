#include "FightMenuClass.h"
#include "PlayerClass.h"
#include "ExMenuManagerClass.h"
#include "keysTrackClass.h"
#include "StateMach.h"
#include "BuffClass.h"
#include "ItemManagerClass.h"
#include "roamer.h"
#include <easyx.h>
#include <iostream>
using std::cout;
using std::endl;
	


FightMenuClass::FightMenuClass(
)  
{	

}

void FightMenuClass::slotsInit()
{
	int menuTop=relY(0.6);
	int menuBottom=relY(1);
	
	int opSizeX = relX(0.25);
	int opSizeY = (menuBottom-menuTop)/3;
	
	int slotSizeX = (relX(1)-opSizeX)/2;
	int slotSizeY = (menuBottom-menuTop)/4;
	
	slots.reserve(8);	
	for(int i=0; i<4; i++)
	{
		slots[i].resize(opSizeX,menuTop+i*slotSizeY,opSizeX+slotSizeX,menuTop+(i+1)*slotSizeY);
	}
	for(int i=0; i<4; i++)
	{
		slots[i+4].resize(opSizeX+slotSizeX,menuTop+i*slotSizeY,opSizeX+slotSizeX*2,menuTop+(i+1)*slotSizeY);
	}
	
}

void FightMenuClass::EnemySlotsInit()
{// 0.2 0.35//0.4 0.55// 0.6 0.75 
	enemySlots[0].resize(relX(0.1),relY(0.1));
	enemySlots[1].resize(relX(0.4),relY(0.1));
	enemySlots[2].resize(relX(0.7),relY(0.1));
}

void FightMenuClass::EnemySlotsRefresh()
{
	
}

void FightMenuClass::moveEnemySlot(int direction)
{

	switch(direction)
	{
		case 'a':
			if(enemySlotPos==0)
			{
				return;
			}
			for(int i=enemySlotPos-1; i>=0; i--)
			{
				if(enemySlots[i].isAlive)
				{
					enemySlotPos=i;
					return;
				} 
			}
			break;
		case 'd':
			if(enemySlotPos==2)
			{
				return;
			}
			for(int i=enemySlotPos+1; i<=2; i++)
			{
				if(enemySlots[i].isAlive)
				{
					enemySlotPos=i;
					return;
				}
			}
			break;				
	}
}

void FightMenuClass::moveSlot(int direction)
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

void FightMenuClass::useSkill(SkillClass* target)
{
	if(target->forPlayer)
	{
		target->doWithSound(nullptr);
		endRound();
		return;
	}
	skillNow = target; 	   		
	takeAim();	   	   
}

void FightMenuClass::useItem(SkillClass* target)
{
	target->doIt(nullptr);
	endRound();
}

void FightMenuClass::takeAim()
{
	activeOp = TAKEAIM;
	if(!enemySlots[enemySlotPos].isAlive)
	{
		moveEnemySlot('a');
		moveEnemySlot('d');
	}
	
}

void FightMenuClass::draw()
{
	setfillcolor(RGB(80, 60, 40));
	setlinecolor(RGB(100, 80, 60));
	
	int textWid;
	int textHei;
	int textX;
	
	int menuTop=relY(0.6);
	int menuBottom=relY(1);
	
	int opSizeX = relX(0.25);
	int opSizeY = (menuBottom-menuTop)/3;
	
	fillrectangle(0,menuTop,relX(1),menuBottom);
	fillrectangle(0,0,relX(0.09),menuTop);
	line(opSizeX,menuTop,opSizeX,menuBottom);
	
	textHei=opSizeY/2;
	settextstyle(textHei,0,"微软雅黑");
	textWid=textwidth("俩字");
	textX=opSizeX/2-textWid/2;
	
	outtextxy(textX,menuTop+textHei/2,"行动");
	outtextxy(textX,menuTop+opSizeY+textHei/2,"物品");
	outtextxy(textX,menuTop+opSizeY*2+textHei/2,"撤离");

	int i = actPos;
	line(textX,menuTop+opSizeY*(i+1)-relY(0.02),textX+textWid,menuTop+opSizeY*(i+1)-relY(0.02));
	
	drawPlayerBuffs();
	drawPlayerStatus();
	
	for(auto &x : enemySlots)
	{
		x.draw();
	}
	
	if(activeOp==CANCEL)
	{
		outNotices();		
	}else

	if(activeOp==ACTION)
	{
		drawActions();
	}else
	
	if(activeOp==ITEM)
	{
		drawItems();
	}else
	
	if(activeOp==TAKEAIM)
	{
		drawAim();
	}else
	
	if(activeOp==RETREAT)
	{
		
	}
	
}
void FightMenuClass::drawPlayerStatus()
{//x 0-0.09 y 0-0.6
	int top=0,left=0;
	int bottom=relY(0.6);
	int right=relX(0.09);
	
	int textHei=relY(0.05);
	settextstyle(textHei,0,"微软雅黑");
	LPCTSTR strHP="HP";
	outTextMid(left,right, top+relY(0.02), strHP);
	
	int L=left+relX(0.03),R=right-relX(0.03);
	int T=top+relY(0.1),B=bottom-relY(0.1);
	
	int hp=Player.belongings.status.hp;
	float maxhp=Player.belongings.status.maxhp;
	float rate=hp/maxhp;
	
	setlinecolor(BLACK);
	rectangle(L,T,R,B);
	setfillcolor(GREEN);
	int TempT= B-(B-T)*rate;
	solidrectangle(L,TempT,R,B);
	
	textHei=relY(0.04);
	std::string hpS;
	hpS+=std::to_string(hp);
	outTextMid(left,right, bottom-relY(0.06), hpS.c_str());
	
	
}

void FightMenuClass::outNotices()
{
	if(activeOp==CANCEL)
	{
		if(notices.empty())
		{
			say(getRandomNotice());
		}
	}
	int top=relY(0.6);
	int left = relX(0.28);
	int textHei=relY(0.05);
	settextstyle(textHei,0,"微软雅黑");
	for(int i=0; i<notices.size(); i++)
	{
		outtextxy(left,top+i*textHei,notices[i]);
	}
	
}

void FightMenuClass::drawAim()
{
	notices.clear();
	say("选择目标");
	enemySlots[enemySlotPos].highLight();	
}

void FightMenuClass::drawActions()
{
	for(auto & slot:slots)
	{
		slot.draw();
	}
	int left,right,top;
	

	left = slots[slotPos].left+relX(0.01);
	right = slots[slotPos].right-relX(0.01);
	top = slots[slotPos].bottom-relY(0.01);

	line(left,top,right,top);
	
	
}

void FightMenuClass::drawItems()
{
	for(auto & slot:slots)
	{
		slot.drawNum();
	}
	int left,right,top;
	

	left = slots[slotPos].left+relX(0.01);
	right = slots[slotPos].right-relX(0.01);
	top = slots[slotPos].bottom-relY(0.01);

	line(left,top,right,top);
}

void FightMenuClass::changeActPos(int direction)
{
	switch(direction)
	{
		case VK_UP:
			if(actPos>0)
			{
				--actPos;
			}
			
			break;
		case VK_DOWN:
			if(actPos<actPosMax)
			{
				++actPos;
			}		
			break;
	}
}


std::function<void()> FightMenuClass::getMessage()
{
	using u64= unsigned long long;
	
	int act=KeysChart.getMenuMessage();
	if(activeOp==ENDROUND)
	{
		static u64 lastTime=0;
		static u64 timeGap=300;
		if(lastTime==0)
		{ 
			lastTime=GetTickCount();
			return []{};
		}
		u64 timeNow = GetTickCount();
		if(timeNow-lastTime>=timeGap)
		{
			lastTime=timeNow;
			enemyMove();
		}
		
		return[]{};
	}
	
	int ret = processMessage(act);
	
	switch(ret)
	{
		case 0:
			return []{};
			break;
	}
	
	return []{};
}

int FightMenuClass::processMessage(int act)
{
	if(activeOp==CANCEL)
	{
		switch(act)
		{
			case 'w':
				changeActPos(VK_UP);
				break;
			case 's':
				changeActPos(VK_DOWN);
				break;
			case 'z':
				chooseAct();
				return 0;
				break;
			case 'x':
				
				break;					
		}
		
		
	}else
	
	if(activeOp==ACTION)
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
				if(slots[slotPos].isActive)
				{
				useSkill(&(slots[slotPos].target));					
				}
				return 0;
				break;
			case 'x':
				resetToCancel();
				return 0;
				break;					
		}
	}else
	
	if(activeOp==TAKEAIM)
	{
		switch(act)
		{
			case 'a':
			case 'd':
				moveEnemySlot(act);
				break;		
			case 'z':
				aimNow=enemySlots[enemySlotPos].enemy->getStatus();
				skillNow->doWithSound(aimNow);
				Sleep(100); 
				endRound();
				return 0;
				break;
			case 'x':
				notices.clear();
				toAction();
				return 0;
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
				if(slots[slotPos].isActive)
				{
					--ItemManager.playerItems[slotPos].second;
					ItemManager.selfCheck();
					useItem(&(slots[slotPos].target));					
				}
				return 0;
				break;
			case 'x':
				resetToCancel();
				return 0;
				break;					
		}
	}
	
	
	return 0;
}

void FightMenuClass::enemyMove()
{ 
	
	if(enemySlots[enemyTurn].isAlive==false)
	{
		enemyTurn++;
		if(enemyTurn==3)
		{
			startRound();
		}else
		{
			enemyMove();
		}
		return;
	}else
	{		
		enemySlots[enemyTurn].enemy->action();
		enemyTurn++;
		if(Player.belongings.status.hp<=0)
		{
			endGameDeath();
		}	
		if(enemyTurn==3)
		{
			startRound();
		}
	} 
}

void FightMenuClass::statusCheck()
{
	int bodyCount=0;
	for(auto& x:enemySlots)
	{
		if(!x.isAlive)
		{
			bodyCount++;
			continue;
		}
		if(x.enemy->status.hp<=0)
		{
			x.isAlive=false;
			bodyCount++;
		}
	}
	if(bodyCount==3)
	{
		isEnd=1;
	}
	
}

void FightMenuClass::resetToCancel()
{	
	activeOp=CANCEL;
	enemyTurn=0;
	actPos=ACTION;
	slotPos=0;
	enemySlotPos=0;
	++rounds;
	for(auto& x:slots)
	{
		x.clear();
	}
	if(Player.belongings.status.hp<=0)
	{
		endGameDeath();
	}	
	statusCheck();
}

void FightMenuClass::toItem()
{
	activeOp=ITEM;
	for(int i=0; i<ItemManager.playerItems.size(); i++)
	{
		slots[i].load(&(ItemManager.playerItems[i].first),ItemManager.playerItems[i].second);				
	}
	
}

void FightMenuClass::toAction()
{
	activeOp=ACTION;
	for(int i=0; i<Player.belongings.skills.size(); i++)
	{
		slots[i].load(&(Player.belongings.skills[i]));				
	}
}

void FightMenuClass::chooseAct()
{
	switch(actPos)
	{
		case ACTION:
			toAction();
			break;
		case ITEM:
			toItem();
			break;
		case RETREAT:
			tryRetreat();
			break;	
	}
	
	
}

void FightMenuClass::tryRetreat()
{
	activeOp=CANCEL;
	if(!canRetreat)
	{
		notices.clear();
		say("已无路可退.");
		return;
	}
	int luck = Randomer.getRandom(1,10);
	if(luck>4)
	{
		wipeAll();
		HintMenuClass* menu=ExMenuManager.getHint("retreatHint");
		menu->reset();
		stater.addMenu(menu);
		KeysChart.lockZ();
		roamerNow->lose();
	}else
	{
		notices.clear();
		say("没能逃走...");
		draw();
		FlushBatchDraw();
		Sleep(1000);
		endRound();
	}
	
}



void FightMenuClass::say(LPCTSTR input)
{
	notices.push_back(input);
	cout<<input<<endl;
}

LPCTSTR FightMenuClass::getRandomNotice()
{
	static LPCTSTR note[4]=
	{
		"准备迎战.","好天气呢.","和风吹拂.","快些了结吧.",
	};
	return note[Randomer.getRandom(0,3)]; 
}

void FightMenuClass::input(EnemyClass* first,EnemyClass* second,EnemyClass* third)
{
	if(third==nullptr)
	{
		enemySlots[2].isAlive=false;
	}else
	{
		enemySlots[2].isAlive=true;
		enemySlots[2].enemy=third;
	}
	
	if(second==nullptr)
	{
		enemySlots[1].isAlive=false;
	}else
	{
		enemySlots[1].isAlive=true;
		enemySlots[1].enemy=second;
	}
	
	enemySlots[0].isAlive=true;
	enemySlots[0].enemy=first;
}

void FightMenuClass::endRound()
{	
	activeOp=ENDROUND;
	notices.clear();
	statusCheck();
	for(auto & x:enemySlots)
	{
		if(x.isAlive)
		{
			for(auto & buff:x.enemy->status.buffs)
			{	
				buff.check(&(x.enemy->status));
			}
		}
	}
	for(auto & buff: Player.belongings.status.buffs)
	{
		buff.check(&(Player.belongings.status));
	}
	
	statusCheck();
	if(isEnd)
	{
		win();
	}
}

void FightMenuClass::startRound()
{
	resetToCancel();
	for(auto& x:enemySlots)
	{
		if(!x.isAlive)
		{		
			continue;
		}
		if(x.enemy->status.hp<=0)
		{
			x.isAlive=false;
			continue;
		}
		x.enemy->status.checkBuff();
	}
	Player.belongings.status.checkBuff();
	
	if(Player.belongings.status.hp<=50)
	{
		say("要倒在这里了吗...?");
	}
	
}

void FightMenuClass::win()
{
	wipeAll();	
	KeysChart.lockZ();
	if(roamerNow!=nullptr)
	{
		roamerNow->isAlive=0;
		roamerNow->getBonus();
	}
}

void FightMenuClass::lose()
{
	wipeAll();
	static HintMenuClass menu=getLoseHint();
	menu.reset();
	stater.addMenu(&menu);
	Player.belongings.status.hp=10;
	KeysChart.lockZ();
	roamerNow->lose();
}

void FightMenuClass::wipeAll()
{
	resetToCancel();
	
	for(auto&x:slots)
	{
		x.clear();
	}
	for(auto&x:enemySlots)
	{
		x.isAlive=false;
	}
	isEnd=0;
	slotPos=0;
	enemySlotPos=0;
	enemyTurn=0;
	rounds=0; 
	actPos=ACTION;
	activeOp = CANCEL;
	canRetreat=1;
	notices.clear();
	
	Player.belongings.status.clearBuff();
	stater.change(MAINMENU);
	KeysChart.resetMove();
}

void FightMenuClass::drawPlayerBuffs()
{
//	int menuTop=relY(0.6);
//	int menuBottom=relY(1);
	int Hei=relX(0.03);
	settextstyle(Hei,0,"微软雅黑");
	
	std::vector<BuffClass>& buffs = Player.belongings.status.buffs;
	for(int i=0; i<buffs.size(); i++)
	{
		IMAGE* img=PicManager.getBuffPic(buffs[i].codeName);
		int imgX=i*relX(0.04)+relX(0.1);
		putimage(imgX,relY(0.6)-relX(0.04),img);
		int life=buffs[i].lifeTime;
		std::string str="";
		str+=std::to_string(life);
		outTextMid(imgX,imgX+relX(0.04),relY(0.6)-relX(0.04)*2+relY(0.02),str.c_str());
	}
	
}



void FightMenuClass::showUp(Roamer* input)
{	
	roamerNow=input;
	stater.change(FIGHTMENU);	
}

void FightMenuClass::noRetreat()
{
	canRetreat=0;
}

void FightMenuClass::init()
{
	slots.resize(8);
	enemySlots.resize(3);
	notices.reserve(10);
	slotsInit();
	EnemySlotsInit();
}

void endGameWin()
{
	stater.change(CLEARALL);
	cleardevice();
	FlushBatchDraw();
	Sleep(1000);
	stater.addMenu(ExMenuManager.getDia("theEnd"));
}

void endGameDeath()
{
	setbkcolor(BLACK);
	stater.change(CLEARALL);
	cleardevice();
	FlushBatchDraw();
	Sleep(1000);
	stater.addMenu(ExMenuManager.getDia("death"));
}







