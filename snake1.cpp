#include<iostream>
#include<windows.h>
#include<conio.h>
#include<time.h>
using namespace std;
void gotoxy(int x , int y){
    COORD c;
    c.X=x;
    c.Y=y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),c);
}
void hidecursor(){
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize=100;
    cci.bVisible=false;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&cci);
}
bool gameover;
int score;
bool atefood;
int const screenwidth=30;
int const screenheight=20;
int map[screenheight][screenwidth];

class snake{
    public:
    int x,y;
    int xtail[50],ytail[50];
    int ntail;
    char dir;
    int delay;
    int count_delay;
    void draw(){
        map[y][x]=1;
    }
    void drawtail(){
        for(int i=0;i<ntail;i++){
            map[ytail[i]][xtail[i]]=2;
        }
    }
    void move(){
        if(count_delay==delay){
            moveTails();
            if(dir=='u'&& !collision(x,y-1)){
                y--;
            }
            else if(dir=='d'&& !collision(x,y+1)){
                y++;
            }
            else if(dir=='l'&& !collision(x-1,y)){
                x--;
            }
            else if(dir=='r'&& !collision(x+1,y)){
                x++;
            }
            count_delay=0;
        }count_delay++;
    }
    void moveTails(){
        int xP2,yP2;
        int xP=xtail[0];
        int yP=ytail[0];
        xtail[0]=x;
        ytail[0]=y;
        for(int i=1;i<ntail;i++){
            xP2=xtail[i];
            yP2=ytail[i];
            xtail[i]=xP;
            ytail[i]=yP;
            xP=xP2;
            yP=yP2;
        }   
    }
    bool collision(int fx,int fy){
      if(map[fy][fx]==9||map[fy][fx]==2){
          gameover=true;
      }
      if(map[fy][fx]==3){
          atefood=true;
          score++;
          ntail++;
      }
    }
};
class food{
    public:
    int x,y;
    void draw(){
        map[y][x]=3;
    }
    void move(){
        do{
            x=(rand()%(screenwidth-2))+1;
            y=(rand()%(screenheight-2))+1;
        } while(map[y][x]!=0);  
        atefood=false;     
    }
};
snake s;
food f;
void setup(){
    srand(time(NULL));
    gameover=false;
    score=0;
    s.x=screenwidth/2;
    s.y=screenheight/2;
    s.dir='u';
    s.delay=3;
    for(int i=0;i<3;i++){
        s.xtail[i]=screenwidth/2;
        s.ytail[i]=(screenheight/2)+i+1;

    }
   s.ntail=3;
   f.x=(rand()%(screenwidth-2))+1;
   f.y=(rand()%(screenheight-2))+1;
}
void layout(){
    for(int i=0;i<screenheight;i++){
        for(int j=0;j<screenwidth;j++){
            if(i==0||i==screenheight-1||j==0||j==screenwidth-1){
                map[i][j]=9;
            }
            else{
                map[i][j]=0;
            }
        }
    }
}
void display(){
   gotoxy(2,1); 
   cout<<"Score: "<<score;
   layout();
    s.draw();
    s.drawtail();
    f.draw();
    for(int i=0;i<screenheight;i++){
        for(int j=0;j<screenwidth;j++){
            gotoxy(j+2,i+3);
            if(map[i][j]==9){
                cout<< char(219);
            }
             if(map[i][j]==1){
                cout<< char(79);
            }
             if(map[i][j]==2){
                cout<< char(111);
            }
             if(map[i][j]==3){
                cout<< char(232);
            }
            if(map[i][j]==0){
                cout<<char(32);
            }
        }
    }
}
void input(){
    if(kbhit()){
        switch(getch()){
            case 72:
               if(s.dir!='d'){
                   s.dir='u';
                break;
        }
            case 80:
                if(s.dir!='u'){
                   s.dir='d';
                break;
                }
            case 75:
                if(s.dir!='r'){
                   s.dir='l';
                break;
                }
            case 77 :
                if(s.dir!='l'){
                   s.dir='r';
                break;
        }
    }
}
}  
     void movement(){
        s.move();
        if(atefood){
            f.move();
        }
     }
     int main(){
        HWND console=GetConsoleWindow();
        MoveWindow(console,300,100, 480,620, TRUE);
        hidecursor();
        setup();
        while(!gameover){
            display();
            input();
            movement();
        }
     }