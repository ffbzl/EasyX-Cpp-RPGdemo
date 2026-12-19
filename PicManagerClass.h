#include <easyx.h>
#include <map>
#include <string>

#ifndef PICMANAGERCLASS_H
#define PICMANAGERCLASS_H


using imageMap = std::map< std::string , IMAGE > ;
	
class PicManagerClass
{
	
	
	
	private:
		imageMap playerPics; 
		imageMap playerMaskPics;
		
		imageMap tilePics;
		
		imageMap decoPics;
		imageMap decoMaskPics;
		
		imageMap menuPics;
		imageMap menuMaskPics;
		
		imageMap buffPics;
		
		imageMap enemyPics;
		imageMap enemyMaskPics;
		
		void emplacePlayerPic(std::string img, LPCTSTR path, LPCTSTR pathM);  
		void emplaceDecoPic(std::string img, LPCTSTR path,  LPCTSTR pathM);   
		void emplaceMenuPic(std::string img, LPCTSTR path,  LPCTSTR pathM, float rx, float ry);  
		void emplaceEnemyPic(std::string img, LPCTSTR path,  LPCTSTR pathM); 
		void emplaceTilePic(std::string img, LPCTSTR path);  
		void emplaceBuffPic(std::string img, LPCTSTR path); 
		
		
		void menuPicInit();
		void menuPicResize();
		
		void buffPicInit();
		void buffPicResize();
		
		void enemyPicInit();
		void enemyPicResize(); 
		
	public:		
		
		void imgInit();
		void imgResize();
		
		imageMap& getPlayerPics();
		imageMap& getPlayerMaskPics();
		
		imageMap& getTilePics();
		
		imageMap& getDecoPics();
		imageMap& getDecoMaskPics();
		
		IMAGE* getImage(int inputInt);//this is for map;
		IMAGE* getMaskImage(int inputInt);
		IMAGE* getMenuImage(std::string inputStr);
		IMAGE* getMenuMaskImage(std::string inputStr);
		
		IMAGE* getBuffPic(int input);
		
		IMAGE* getEnemyPic(std::string inputStr);
		IMAGE* getEnemyMaskPic(std::string inputStr);
};




extern PicManagerClass PicManager;
#endif
