#ifndef FIGHTMENUCLASS_H
#define FIGHTMENUCLASS_H

#include <easyx.h>
#include <vector>
#include <functional>
#include "EnemyClass.h"
#include "drawFuncs.h"
#include "keysTrackClass.h"
#include "RandomerClass.h"
#include "SlotClass.h"
#include "EnemySlot.h"
class Roamer;

#define CANCEL 111
#define ACTION 0
#define ITEM 1
#define RETREAT 2
#define TAKEAIM 3
#define ENDROUND 4

class FightMenuClass
{
	
	friend class EnemySlot;
	private:
		
		std::vector<SlotClass> slots;
		int slotPos=0;
		void slotsInit();
		
		std::vector<EnemySlot> enemySlots;
		int enemySlotPos=0;
		void EnemySlotsInit();
		void EnemySlotsRefresh();
		void moveEnemySlot(int direction);
		int enemyTurn=0;
		void enemyMove();
		void statusCheck();
		
		SkillClass* skillNow=nullptr;
		FightStatus* aimNow=nullptr;
		void drawAim();
		void takeAim();
		
		void moveSlot(int direction);
		void useSkill(SkillClass* target);
		void useItem(SkillClass* target);
		
		
		int rounds=0; 
		void endRound();
		void startRound();
		
		int actPos=ACTION;
		int actPosMax=2;
		void changeActPos(int direction);
		
		int activeOp = CANCEL;
		void resetToCancel();
		void toAction();
		void toItem();
	
		
		int processMessage(int act);
		void chooseAct();
		void tryRetreat();
		
		void drawActions();
		void drawItems();
		void drawPlayerStatus();
		void drawPlayerBuffs();
		
		std::vector<LPCTSTR> notices;
		LPCTSTR getRandomNotice();
		void outNotices();
		
		void win();
		void lose();
		void wipeAll();
		bool isEnd=0;
		bool canRetreat=1;
		
		
		
	public:	
		Roamer* roamerNow=nullptr;
		FightMenuClass();		
		void draw();
		void say(LPCTSTR input);
		void input(EnemyClass* first,EnemyClass* second=nullptr,EnemyClass* third=nullptr);
		void noRetreat();
		
		std::function<void()> getMessage();
		void showUp(Roamer* input = nullptr);
		
		void init();
		
		
};

void endGameWin();
void endGameDeath();

extern FightMenuClass FightMenu;

#endif
