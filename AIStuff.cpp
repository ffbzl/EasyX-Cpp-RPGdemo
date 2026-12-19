
//the following part is AI generated. 
#include <Windows.h>   
#include <shellapi.h>  
#include <gdiplus.h>
#include <easyx.h>
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "gdi32.lib")   
#pragma comment(lib, "msimg32.lib") 
#pragma comment(lib, "shell32.lib")




   

void gotoMyHomepage()
{
    
    ShellExecuteA(
        NULL,                   
        "open",                 
        "https://space.bilibili.com/26232644?spm_id_from=333.1007.0.0", 
        NULL,                   
        NULL,                   
        SW_SHOWNORMAL           
    );
    
}

void toArtHomepage()
{
	ShellExecuteA(
        NULL,                   
        "open",                 
        "https://space.bilibili.com/173467934?spm_id_from=333.1007.0.0", 
        NULL,                   
        NULL,                   
        SW_SHOWNORMAL           
    );
}
