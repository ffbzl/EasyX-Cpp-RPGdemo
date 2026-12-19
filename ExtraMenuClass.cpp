#include <easyx.h>
#include <string>
#include "ExtraMenuClass.h"
#include "PicManagerClass.h"
#include "drawFuncs.h"

ExtraMenuClass::ExtraMenuClass(float rx, float ry)
: rX(rx),
  rY(ry),
  text( 1 , std::vector<LPCTSTR>() )
{
	refresh();
}
void ExtraMenuClass::refresh()
{
	x= relX(rX) ;
    y= relY(rY) ;	
}





void ExtraMenuClass::addText(LPCTSTR inputStr)
{
	int pos=text.size()-1;
	text[pos].push_back(inputStr);	 			
}

void ExtraMenuClass::changeAddPage()
{
	text.push_back(std::vector<LPCTSTR>());
}












//---

//void drawBook(int x, int y)
//{
//	static IMAGE* bookImage = PicManager.getMenuImage("Book");
//	static IMAGE* bookMaskImage = PicManager.getMenuMaskImage("Book");
//	drawTransIMG(x, y, bookImage, bookMaskImage);
//}

//void drawDialogue(int x, int y)
//{
//	static IMAGE* diaImage = PicManager.getMenuImage("Dia");
//	static IMAGE* diaMaskImage = PicManager.getMenuMaskImage("Dia");
//	drawTransIMG(x, y, diaImage, diaMaskImage);
//}
//
//void drawHint(int x, int y)
//{
//	static IMAGE* hintImage = PicManager.getMenuImage("Hint");
//	static IMAGE* hintMaskImage = PicManager.getMenuMaskImage("Hint");
//	drawTransIMG(x, y, hintImage, hintMaskImage);
//}













