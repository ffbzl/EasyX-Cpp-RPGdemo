
#ifndef RESCLASS_H
#define RESCLASS_H

#define R1080P 1
#define R720P 2
#define R360P 3

#define RSIZEX ResPara.getRSizeX()
#define RSIZEY ResPara.getRSizeY()

class ResClass{
	private:
		
		int scrWid;
		int scrHei;
		float rsizeX = 1.0/16;		
		float rsizeY = 1.0/9;
		int resNow=R720P;
		int sizeX,sizeY;
		int centerX,centerY;
		
		
	public:		
		ResClass(int W,int H);
		~ResClass() = default;
		int getWid();
		int getHei();	
		void resChange(int Wid,int Hei);
		int tranW(float rate);
		int tranH(float rate);
		float getRSizeX();
		float getRSizeY();
		int getResNow();
		void changeResNow(int tar);
		int getSizeX();
		int getSizeY();
		int getCenterX();
		int getCenterY();
};


extern ResClass ResPara;

#endif
