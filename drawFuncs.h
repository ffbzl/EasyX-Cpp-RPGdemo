//
#include <easyx.h>
#ifndef DRAWFUNCS_H
#define DRAWFUNCS_H

void devicesInitialization();
void resRefresh();

int relX(float rate);
int relY(float rate);

void drawArrow(int x1, int y1, int x2, int y2,COLORREF color);
void drawTransIMG(int x, int y, IMAGE* img, IMAGE* imgM);

void makeButton(int x1, int y1, int x2, int y2,COLORREF color,LPCTSTR buttonText);
void plainTextButton(int x1, int y1, int x2, int y2,LPCTSTR buttonText, int act);


void drawEnterMenu();
void drawEnterMenu_Setting();
void drawMainMenu();
void outTextMid(int left,int right, int y, LPCTSTR text);
#endif

