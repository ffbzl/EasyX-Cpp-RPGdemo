#ifndef ITEMMANAGERCLASS_H
#define ITEMMANAGERCLASS_H

#include <map>
#include <utility>
#include <vector>
#include <stack> 
#include "PlayerClass.h"
#include "SkillClass.h"
using std::map;
using std::string;
using std::pair;
using std::vector;
using std::stack;
using u64=unsigned long long;

class ItemManagerClass
{
	
	private:
		map<string,SkillClass> itemList;
		map<string,string> itemDescribe;
		
		
		vector< u64 > newItemsTime;
		vector< pair<SkillClass,int> > newItems;
		
		void newCheck();
		
		
	
	public:
		vector< pair<SkillClass,int> > playerItems;
		
		void Init();
		SkillClass* getItem(string input);
		LPCTSTR getDescribe(string input);
		
		bool isSame(LPCTSTR input1, LPCTSTR input2);
		void selfCheck();
		
		
		void give(SkillClass* item, int quantity);
		void addItem(SkillClass* item, int quantity);
		void newDraw();
	
};

extern ItemManagerClass ItemManager;

#endif
