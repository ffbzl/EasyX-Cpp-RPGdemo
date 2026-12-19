#ifndef PAIRCLASS_H
#define PAIRCLASS_H

class myPair 
{
	public:
		int i;
		int j;
		
		myPair(int ti, int tj) : i(ti) , j(tj) 
		{ }
		bool operator<(const myPair& T) const 
    	{
        
        	if (i == T.i) 
            	{ return j < T.j; }
        	else 
            	{ return i < T.i; }
            
    	}
    	bool operator>(const myPair& T) const
    	{
    		if (i == T.i) 
            	{ return j > T.j; }
        	else 
            	{ return i > T.i; }
    		
		}
    	bool operator==(const myPair& T) const
    	{   		
    			return ( i==T.i && j==T.j ) ; 		
		}
		

};

#endif
