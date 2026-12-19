#include <windows.h>
#include <functional>

#ifndef BUTTONCLASS_H
#define BUTTONCLASS_H

#define SOLID_BTN 0
#define TEXT_BTN 1

class ButtonClass{
	private: 
		float rx1;
		float ry1;
		float rx2;
		float ry2;
		
		LPCTSTR buttonText;
		COLORREF buttonColor;
		std::function<void()> callIt; 
		
		bool hoverNow=0;
		bool isAvailable;
		int buttonStyle;
		
	public:
		////to be honest i'm literally the only guy working on this, screw it.
		int x1;
		int y1;
		int x2;
		int y2;
		//
		ButtonClass(
		float rleft, 
		float rtop,
		float rright,
		float rbottom, 
		LPCTSTR text,
		COLORREF color,
		std::function<void()>  func,
		bool avai,
		int style
	);
		//
		~ButtonClass() = default;
		void refresh();
		//bool isClick();
		void changeColor(COLORREF color);		
		bool isHover(int x,int y); 
		bool isHoverUnavai(int x,int y); 
		std::function<void()> call();
		void draw();
		
		
};

void NA();
void termination(); 
void settings();
void resChange1080P();
void resChange720P();
void resChange360P();
void putTest();

void toMainMenu();


#endif 
