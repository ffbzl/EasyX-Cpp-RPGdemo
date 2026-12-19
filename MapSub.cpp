#include <vector>
#include <algorithm>
#include "MapClass.h"
#include "PairClass.h"


//
//
//
//
//void mapInit()//只需执行一次 
//{
//	//
//	std::vector< std::vector<int> >&  tiles = home_Map.getTiles();
//	std::vector< std::vector<int> >&  deco = home_Map.getDeco();
//	std::vector< myPair >&  wall = home_Map.getWall();
//	for(auto& row:tiles)
//	{
//		for(auto& col:row)
//		{
//			col=GRASS;
//		}
//	} 
//	
//	for(auto& row:deco)
//	{
//		for(auto& col:row)
//		{
//			col=EMPTY;
//		}
//	} 
//	
//	for(int i=0; i<home_Map.mapWid; i++)
//	{
//		tiles[i][0]=tiles[i][home_Map.mapHei-1]=FENCEH;
//		wall.push_back( myPair(i, 0) );
//		wall.push_back( myPair(i, home_Map.mapHei-1) );
//	
//	}
//	for(int i=1; i<home_Map.mapHei-1; i++)
//	{
//		tiles[0][i]=tiles[home_Map.mapWid-1][i]=FENCEV;
//		wall.push_back( myPair(0, i) );
//		wall.push_back( myPair(home_Map.mapWid-1, i) );
//	}
//	
//	
//	for(int i=15; i<17; i++)
//	{
//		for(int j=11; j<=12; j++)
//		{
//			tiles[i][j]=FENCEH;
//			wall.push_back( myPair(i, j) );		
//		}
//	}
//	
//	//
//	
//	
//	sort(wall.begin(),wall.end());
//	
//}
//
//void mapRefresh()//res.change时调用 
//{
//	home_Map.refresh();
//}




