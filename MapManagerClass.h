#ifndef MAPMANAGERCLASS_H
#define MAPMANAGERCLASS_H

#include <map>
#include <vector>
#include <easyx.h>
#include <string>
#include "MapClass.h"
#include "PlayerClass.h"

#define HOMEMAP 0
#define PLAZAMAP 1
#define HALLMAP 2 

class MapManagerClass
{
	friend class MapClass;
	private:
		std::vector< MapClass > maps;
		
		std::map < std::string , int > chart;
				
		void readMap(MapClass& target, LPCTSTR path);
		void emplaceMap(std::string inputStr, MapClass inputMap);	
	public:		
		MapClass* getMap(std::string inputStr);
							
		void mapInit();
		void mapRefresh();
		
		void changeMap(int former, int target);	
};

extern MapManagerClass MapManager;

#endif
