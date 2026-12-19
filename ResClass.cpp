#include <easyx.h>
#include "ResClass.h"
#include "drawFuncs.h"


	ResClass::ResClass(
	int W,
	int H
	) :
	scrWid(W),
	scrHei(H),
	sizeX(rsizeX*W),
	sizeY(rsizeY*H),
	centerX(W/2-sizeX/2),
	centerY(H/2-sizeY/2)
	{
		
	}

int ResClass::getWid(){
	return scrWid;
}

int ResClass::getHei(){
	return scrHei;
}

void ResClass::resChange(int Wid,int Hei){
	scrWid=Wid;
	scrHei=Hei;
	sizeX=rsizeX*Wid;
	sizeY=rsizeY*Hei;
	centerX=Wid/2-sizeX/2;
	centerY=Hei/2-sizeY/2;
	
	closegraph();
	initgraph(Wid,Hei);
	//initgraph(Wid,Hei,EX_SHOWCONSOLE);
	devicesInitialization();
}

int ResClass::tranW(float rate){
	return scrWid*rate;
}

int ResClass::tranH(float rate){
	return scrHei*rate;
}

float ResClass::getRSizeX()
{
	return rsizeX;
}

float ResClass::getRSizeY()
{
	return rsizeY;
}

int ResClass::getResNow()
{
	return resNow;
}

void ResClass::changeResNow(int tar)
{
	resNow=tar;
}

int ResClass::getSizeX()
{
	return sizeX;
}

int ResClass::getSizeY()
{
	return sizeY;
}

int ResClass::getCenterX()
{
	return centerX;
}

int ResClass::getCenterY()
{
	return centerY;
}










