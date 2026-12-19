
#ifndef EXMENUMANAGERCLASS_H
#define EXMENUMANAGERCLASS_H

#include <map>
#include <string>
#include "BookMenuClass.h"
#include "DiaMenuClass.h"
#include "HintMenuClass.h"
#include "PlayerClass.h"
#include "StateMach.h"
#include "MapManagerClass.h"

class ExMenuManagerClass
{
	private:
		std::map< std::string, BookMenuClass> BookMap;
		std::map< std::string, DiaMenuClass> DiaMap;
		std::map< std::string, HintMenuClass> HintMap;
		
		void emplaceBook(std::string name, BookMenuClass input);
		void emplaceDia(std::string name, DiaMenuClass input);
		void emplaceHint(std::string name, HintMenuClass input);
		
	public:
		
		BookMenuClass* getBook(std::string name);
		DiaMenuClass*  getDia(std::string name);
		HintMenuClass* getHint(std::string name);
		
		void ExMenuInit();
		void removeExMenu();
		
		
};

extern ExMenuManagerClass ExMenuManager;


DiaMenuClass getTestDia();
HintMenuClass getTestHint();

BookMenuClass getWelcomeBook();

DiaMenuClass getLeaveDia();
DiaMenuClass getHomeChat1();
DiaMenuClass getRaidDia();
DiaMenuClass getMarchDia();
DiaMenuClass getDeathDia();
DiaMenuClass getEndDia();
DiaMenuClass getGuideChat();

HintMenuClass getLoseHint();
HintMenuClass getRetreatHint();

DiaMenuClass getHomeChat1A();
DiaMenuClass getHomeChat1B();

DiaMenuClass getGuideChat1A();
DiaMenuClass getGuideChat1B();
DiaMenuClass getGuideChat1C();


void changeMap();
void removeExMenu();

void leaveDiaFunc(DiaMenuClass* target);
void raidDiaFunc(DiaMenuClass* target);
void marchDiaFunc(DiaMenuClass* target);
void deathDiaFunc(DiaMenuClass* target);

void setLeaveDia();
void toRaidDia();
void toMarchDia();
void finalBattle();





#endif
