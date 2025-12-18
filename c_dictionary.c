#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void m_tap_cmd( int x,int y )
{
    char s_cmd[80];
    sprintf( s_cmd,"adb shell input tap %d %d",x,y );
    system( s_cmd );
}
void m_swipe_cmd( int x,int y,int xs,int ys )
{
    char s_cmd[80];
    sprintf( s_cmd,"adb shell input swipe %d %d %d %d",x,y,xs,ys );
    system( s_cmd );
}
void m_get10key( int n,int *dx,int *dy )
{
    if ( n==1 || n==4 || n==7 )             *dx = 1;
    else if ( n==2 || n==5 || n==8 || n==0 )*dx = 2;
    else if ( n==3 || n==6 || n==9 )        *dx = 3;
    
    if ( n==1 || n==2 || n==3 )             *dy = 0;
    else if ( n==4 || n==5 || n==6 )        *dy = 1;
    else if ( n==7 || n==8 || n==9 )        *dy = 2;
    else if ( n==0 )                        *dy = 3;
}

int main( int argc,char *argv[] ){
    printf("Test start arvc=%d\n",argc );
   if ( argc != 2 )
    {
        printf("Usage:c_test pixel8a_p/pixel8a_l/pixel8_p/pixel8_l/small_p/small_l\n");        
    }
    printf("Display=%s\n",argv[1]);
    
    static int s_P[][5] = {
        //      portrate                landscape
        // X1  Y1   X2  Y2   S       X1  Y1  X2  Y2  S
        { 100,1700,320,1850,120 },{ 210,550,680,665,120 },   // pixel8a
        { 130,2130,410,2330,120 },{ 260,670,840,820,120 },   // pixel8
        { 70 ,800 ,215,900 ,120 },{ 110,390,377,455,120 }    // small
    };
    static int s_D[][6] = {
        //      portrate                landscape
        // MX   MY   RX RY  AX  AY      MX   MY   RX RY  AX  AY
        { 1025,146,160,400,860 ,710 },{ 2220,140,750,400,1460,710 },   // pixel8a
        { 1280,240,160,520,1080,860 },{ 2770,150,920,450,1830,810 },   // pixel8
        { 675 ,100,100,290,550 ,530 },{ 1230,100,380,290,840 ,530 }    // small
    };
    int nX,nY,nW,nH; //,nS;
    int p=0;
    int nMX,nMY,nRX,nRY,nAX,nAY;
    
    if (      strcmp(argv[1],"pixel8a_p" ) == 0 )   p=0;
    else if ( strcmp(argv[1],"pixel8a_l" ) == 0 )   p=1;
    else if ( strcmp(argv[1],"pixel8_p" ) == 0 )    p=2;
    else if ( strcmp(argv[1],"pixel8_l" ) == 0 )    p=3;
    else if ( strcmp(argv[1],"small_p" ) == 0 )     p=4;
    else if ( strcmp(argv[1],"small_l" ) == 0 )     p=5;
    else
    {
        printf("Usage:c_test pixel8a_p/pixel8a_l/pixel8_p/pixel8_l/small_p/small_l\n");   
    }
    
    nX=s_P[p][0];
    nY=s_P[p][1];
    nW=s_P[p][2]-s_P[p][0];
    nH=s_P[p][3]-s_P[p][1];
    // nS=s_P[p][4];
    
    nMX=s_D[p][0];
    nMY=s_D[p][1];
    nRX=s_D[p][2];
    nRY=s_D[p][3];
    nAX=s_D[p][4];
    nAY=s_D[p][5];
    
    int n1,n2,n3;
    int dx1,dx2,dx3;
    int dy1,dy2,dy3;
    for ( int i=0;i<5;i++ )
    {
        n1 = (i+1)/100;
        n1 = n1 % 10;
        n2 = (i+1)/10;
        n2 = n2 % 10;
        n3 = (i+1) % 10;
        
        printf( "%d,%d,%d\n",n1,n2,n3 );
        
        m_get10key( n1,&dx1,&dy1 );
        m_get10key( n2,&dx2,&dy2 );
        m_get10key( n3,&dx3,&dy3 );
        
        m_tap_cmd( nMX,nMY );
        sleep(1);
        m_tap_cmd( nMX,nMY );
        sleep(1);
        m_tap_cmd( nRX,nRY );
        sleep(1);
        m_tap_cmd( nX,nY+nH*3 );
        m_tap_cmd( nX,nY+nH*3 );
        sleep(1);
        m_tap_cmd( nX+nW*dx1,nY+nH*dy1 );
        m_tap_cmd( nX+nW*dx2,nY+nH*dy2 );
        m_tap_cmd( nX+nW*dx3,nY+nH*dy3 );
        m_tap_cmd( nX+nW*4,nY+nH*3 );
        sleep(1);
        m_tap_cmd( nX,nY+nH*3 );
        m_tap_cmd( nX,nY+nH*3 );
        sleep(1);
        m_tap_cmd( nX+nW*dx1,nY+nH*dy1 );
        m_tap_cmd( nX+nW*dx2,nY+nH*dy2 );
        m_tap_cmd( nX+nW*dx3,nY+nH*dy3 );
        m_tap_cmd( nX+nW*4,nY+nH*3 );
        sleep(1);
        m_tap_cmd( nAX,nAY );
        sleep(1);
    }
    
    return 0;
}
