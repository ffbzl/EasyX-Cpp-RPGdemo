#include <stdio.h>
#include <functional>
#include "MapManagerClass.h"
#include "PicManagerClass.h"
#include "PairClass.h"
#include "mapFuncs.h"
#include "EnemySet.h"
#include "Chatter.h"
#include "Roamer.h"
#include "ItemManagerClass.h"
#include <iostream>
using std::cout;
using std::endl;

MapManagerClass	MapManager;
		
void MapManagerClass::readMap(MapClass& target, LPCTSTR path)
{
	FILE* mapFile = fopen(path , "r" );
	if(mapFile==NULL)
	{ exit(-1); }
	
	std::vector< std::vector<int> >& deco = target.getDeco();
	std::vector< std::vector<int> >& tiles = target.getTiles();
	std::vector< myPair >& wall = target.getWall();
	std::vector< myPair >& entities = target.getEntities();
	std::vector< myPair >& events = target.getEvents();
	
	std::set< myPair >& funcPos = target.getFuncPos();	
	
	std::map< myPair , std::function<void()> >& funcs = target.getFuncs();
	
	std::set< myPair >& telePos = target.getTelePos();
	std::map< myPair , int >& teleTar =target.getTeleTar();
	
	int hei=target.mapHei;
	int wid=target.mapWid;	
	
	for(int i=0; i<hei; i++)
	{
		for(int j=0; j<wid; j++)
		{
			int inputChar = fgetc(mapFile);
			
			// 0 : GRASS 1 : FENCEH  2 : STAR 3:Entity 4:Event 5:tele 6: chatter 7:chest
			switch(inputChar)
			{
				
				case '\n':
				case ',': 
					j--;
					continue;
					
				case '0':
					tiles[i][j]=0;
					deco[i][j]=0;
					continue;
					
				case '1':
					tiles[i][j]=1;
					wall.push_back({i,j});
					continue;
				case '2':
					deco[i][j]=2;
					continue;	
				case '3':
					deco[i][j]=2;
					wall.push_back({i,j});
					funcs[{i,j}]=[]{};
					funcPos.emplace(myPair(i,j));
					continue;
				case '4':
					deco[i][j]=2;
					wall.push_back({i,j});
					funcs[{i,j}]=[]{};
					funcPos.emplace(myPair(i,j));
					continue;
				case '5':
					tiles[i][j]=5;
					wall.push_back({i,j});
					telePos.emplace(i,j);		
					teleTar[{i,j}];			
					continue;
				case '6':
					tiles[i][j]=0;
					wall.push_back({i,j});
					target.chatters.push_back(Chatter(i,j));
					continue;
				case '7':
					tiles[i][j]=0;
					deco[i][j]=7;
					wall.push_back({i,j});		
					funcs[{i,j}]=[]{};
					funcPos.emplace(myPair(i,j));			
					continue;			
			}

			
			
		}
	}
	
	
	fclose(mapFile);
}

void MapManagerClass::emplaceMap(std::string inputStr, MapClass inputMap)
{
	int pos = maps.size();
	chart[inputStr]=pos;
	maps.push_back(inputMap);
	
}

MapClass* MapManagerClass::getMap(std::string inputStr)
{
	int pos=chart[inputStr];
	return &maps[pos];
	
}


void intoFight()
{
	stater.change(FIGHTMENU);
	EnemySets.testSet();

}

void MapManagerClass::mapInit()
{
	using std::cout; using std::endl;
	cout<<"!1"<<endl;
	maps.reserve(5);
	MapClass home_Map(22,25);
	readMap(home_Map,"maps/home_Map.csv");		
	
	auto it1=home_Map.funcs.begin();
	(*it1).second=[it1]
	{		
			static bool didIt=0;
			if(!didIt)
			{
				didIt=1;
				ItemManager.give(ItemManager.getItem("MaxHPPotion"),1);
				myPair p = (*it1).first;
				MapClass* map=MapManager.getMap("home_Map");
				map->removeDeco(p);
			}	
	};

	std::map< myPair , int >& teleTar =home_Map.getTeleTar();
	
	cout<<"!2"<<endl;
	auto it2 = teleTar.begin();
	(*it2).second = HALLMAP;
	++it2;
	(*it2).second = HALLMAP;
	++it2;
	(*it2).second = PLAZAMAP;
	++it2;
	(*it2).second = PLAZAMAP;
	cout<<"!3"<<endl;
	auto it3=home_Map.chatters.begin();
	(*it3)=getHomeChatter((*it3).row,(*it3).column);
	++it3;
	(*it3)=getGuider((*it3).row,(*it3).column);
	 
	
	emplaceMap("home_Map",home_Map) ;
	
	
	
	

	cout<<"!4"<<endl;
	MapClass plaza_Map(20,20);
	readMap(plaza_Map,"maps/plaza_Map.csv");
	auto itx1=plaza_Map.teleTar.begin();
	(*itx1).second=HOMEMAP;
	++itx1;
	(*itx1).second=HOMEMAP;
	emplaceMap("plaza_Map",plaza_Map) ;
	getMap("plaza_Map")->roamers.push_back(getNormalRabbit(getMap("plaza_Map"),5,10));
	getMap("plaza_Map")->roamers.push_back(getNormalRabbit(getMap("plaza_Map"),2,2));
	getMap("plaza_Map")->roamers.push_back(getNormalRabbit(getMap("plaza_Map"),10,14));
	
	MapClass hall_Map(20,20);
	readMap(hall_Map,"maps/hall_Map.csv");
	auto itx2=hall_Map.teleTar.begin();
	(*itx2).second=HOMEMAP;
	++itx2;
	(*itx2).second=HOMEMAP;
	auto itFunc= hall_Map.funcPos.begin();
	hall_Map.funcs[(*itFunc)]=[]
	{
		toRaidDia();
	};
	emplaceMap("hall_Map",hall_Map) ;
	
}

void MapManagerClass::mapRefresh()
{
	for(auto& x: maps)
	{
		x.refresh();
	}
	
}


void MapManagerClass::changeMap(int former, int target)
{
	if(target==PLAZAMAP)
	{
		MapClass* tar = getMap("plaza_Map");
		for(auto& x: tar->roamers)
		{
			x.respawn();
		}
	}
	int tarPos;
	if(former==HOMEMAP)
	{
		
		switch(target)
		{
			case PLAZAMAP:
				tarPos=chart["plaza_Map"];
				Player.enterMap( 19, 10,&maps[tarPos],PLAZAMAP);
				break;
			case HALLMAP:
				tarPos=chart["hall_Map"];
				Player.enterMap( 10, 19,&maps[tarPos],HALLMAP);
				break;					
		}
		
	}
	
	if(former==PLAZAMAP)
	{
		switch(target)
		{
			case HOMEMAP:
				tarPos=chart["home_Map"];
				Player.enterMap( 2, 10,&maps[tarPos],HOMEMAP);
				break;
				
		}
	}

	if(former==HALLMAP)
	{
		switch(target)
		{
			case HOMEMAP:
				tarPos=chart["home_Map"];
				Player.enterMap( 12, 2,&maps[tarPos],HOMEMAP);
				break;
				
		}
	}
		
}





















