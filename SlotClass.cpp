#include "SlotClass.h"
#include "drawFuncs.h"
#include <iostream>
#include <easyx.h>
using std::cout;
using std::endl;

SlotClass::SlotClass(int Left, int Top, int Right, int Bottom, LPCTSTR Text, COLORREF Color)
: 	left(Left),
	top(Top),
	right(Right),
	bottom(Bottom),
	text(Text),
	color(Color)
{
//	Rleft=1.0*Left/1280;
//	Rright=1.0*Right/1280;
//	Rtop=1.0*Top/720;
//	Rbottom=1.0*Bottom/720;
//	cout<<"!"<<Rleft<<"L R"<<Rright<<endl;
}

void SlotClass::changeText(LPCTSTR Text)
{
	text=Text;
}



void SlotClass::draw()
{
	rectangle(left,top,right,bottom);

	if(!isActive)
	{
		return;
	}
	
	int textHei=(bottom-top)/4*3;
	settextstyle(textHei,0,"Î¢ÈíÑÅºÚ");
	int gapX=textHei;
	outtextxy(left+gapX,top+(bottom-top)/8,text);

}

void SlotClass::drawNum()
{	
	rectangle(left,top,right,bottom);

	if(!isActive)
	{
		return;
	}
	std::string str;
	str+=std::to_string(num);
	str+="X ";
	str+=text;
	LPCTSTR Text=str.c_str();
	
	
	int textHei=(bottom-top)/2;
	settextstyle(textHei,0,"Î¢ÈíÑÅºÚ");
	int textWid=textwidth(Text);
	int textX=(right+left)/2-textWid/2;
	outtextxy(textX,top+(bottom-top)/4,Text);
	
}

void SlotClass::load(SkillClass* input)
{
	target=*input;
	text=target.name;
	isActive=true;
}

void SlotClass::load(SkillClass* input,int quantity)
{
	target=*input;
	text=target.name;
	num=quantity;
	isActive=true;
}

void SlotClass::clear()
{
	isActive=false;
}

void SlotClass::resize(int Left, int Top, int Right, int Bottom)
{
	left=Left;
	top=Top;
	right=Right;
	bottom=Bottom;
}

void SlotClass::refresh()
{
//	left=relX(Rleft);
//	right=relX(Rright);
//	top=relY(Rtop);
//	bottom=relY(Rbottom);
}















