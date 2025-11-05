#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
using namespace std;
using Clock = chrono::steady_clock;

int ROWS=15, COLS=37;
vector<string> base = {
"#####################################",
"#@...........##.........##.........E#",
"#.#####.#####.#####.#####.#####.#####",
"#.#   #.#   #.#   #.#   #.#   #.#   #",
"#.#####.#####.#####.#####.#####.#####",
"#................G..................#",
"#.#####.###############.#############",
"#.#   #.#           #.#.#         #.#",
"#.#####.# ######### #.#.#####.#####.#",
"#.......#   #   #   #.......#.......#",
"#.#####.###.#.#.###.#####.###.#####.#",
"#.#   #.....#.#.....#.....#.....#...#",
"#.#.#.###############.#####.#####.#.#",
"#...#.................#.........#...#",
"#####################################"
};
vector<string> M;
int px=1,py=1,gx=20,gy=5,score=0,lives=3,level=1;
bool power=false,gameOver=false;
int powerT=0,chx=-1,chy=-1;
int idleTimeout=60, warnBefore=10; Clock::time_point lastInput;
void setC(int c){ SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
void cls(){ system("cls"); }
void resetMap(){
    M=base; px=1;py=1; gx=20;gy=5; chx=chy=-1;
}
pair<int,int> bfsNext(){
    vector<vector<int>> vis(ROWS, vector<int>(COLS,0));
    vector<vector<pair<int,int>>> par(ROWS, vector<pair<int,int>>(COLS,{-1,-1}));
    queue<pair<int,int>> q; q.push({gy,gx}); vis[gy][gx]=1;
    int dx[4]={1,-1,0,0}, dy[4]={0,0,1,-1};
    bool found=false;
    while(!q.empty()){
        auto [y,x]=q.front(); q.pop();
        if(x==px && y==py){ found=true; break;}
        for(int i=0;i<4;i++){
            int nx=x+dx[i], ny=y+dy[i];
            if(ny>=0 && ny<ROWS && nx>=0 && nx<COLS && !vis[ny][nx] && M[ny][nx]!='#'){
                vis[ny][nx]=1; par[ny][nx]={y,x}; q.push({ny,nx});
            }
        }
    }
    if(!par[py][px].first!=-1){
        int ty=py, tx=px;
        while(par[ty][tx] != make_pair(gy,gx) && par[ty][tx].first!=-1){
            auto p=par[ty][tx]; ty=p.first; tx=p.second;
        }
        return {tx,ty};
    }
    // fallback: move towards player heuristically
    int dxh = (px>gx)?1:((px<gx)?-1:0);
    int dyh = (py>gy)?1:((py<gy)?-1:0);
    if(!dxh && !dyh) return {gx,gy};
    if(dxh && gx+dxh>=0 && gx+dxh<COLS && M[gy][gx+dxh] != '#') return {gx+dxh,gy};
    if(dyh && gy+dyh>=0 && gy+dyh<ROWS && M[gy+dyh][gx] != '#') return {gx,gy+dyh};
    // random
    vector<pair<int,int>> cand;
    int dx2[4]={1,-1,0,0}, dy2[4]={0,0,1,-1};
    for(int i=0;i<4;i++){ int nx=gx+dx2[i], ny=gy+dy2[i]; if(nx>=0&&nx<COLS&&ny>=0&&ny<ROWS&&M[ny][nx]!='#') cand.push_back({nx,ny}); }
    if(!cand.empty()) return cand[rand()%cand.size()];
    return {gx,gy};
}
void draw(){
    cls();
    setC(14); cout<<"===== PACLABIRIN COMPACT ++ =====\n"; setC(7);
    cout<<"Level:"<<level<<" Score:"<<score<<" Lives:"<<lives<<(power?" [POWER]":"")<<"\n";
    cout<<"WASD move | X exit\n===================================\n";
    for(int y=0;y<ROWS;y++){
        for(int x=0;x<COLS;x++){
            if(x==px && y==py){ setC(14); cout<<'P'; }
            else if(x==gx && y==gy){ setC(power?11:12); cout<<'G'; }
            else if(M[y][x]=='#'){ setC(8); cout<<char(219); }
            else if(M[y][x]=='.'){ setC(7); cout<<'.'; }
            else if(M[y][x]=='E'){ setC(10); cout<<'E'; }
            else if(x==chx && y==chy){ setC(13); cout<<'#'; }
            else { setC(7); cout<<' '; }
        }
        cout<<"\n";
    }
    setC(7);
}
void spawnCherry(){ if(chx!=-1) return; if(rand()%100<3){ int x,y; do{ x=rand()%COLS; y=rand()%ROWS; }while(M[y][x]!='.'); chx=x; chy=y; } }
void movePlayer(int dx,int dy){
    int nx=px+dx, ny=py+dy;
    if(nx<0||nx>=COLS||ny<0||ny>=ROWS) return;
    if(M[ny][nx]=='#') return;
    if(M[ny][nx]=='.'){ score+=10; M[ny][nx]=' '; Beep(800,30); }
    if(nx==chx && ny==chy){ score+=200; power=true; powerT= (10+level*5); chx=chy=-1; Beep(1200,80); }
    if(M[ny][nx]=='E'){ level++; score+=500; Beep(1000,150); resetMap(); lastInput=Clock::now(); return; }
    px=nx; py=ny;
}
void moveGhost(){
    if(power) return;
    int dist=abs(px-gx)+abs(py-gy);
    if(dist<10){
        auto p=bfsNext(); gx=p.first; gy=p.second;
    }else{
        int d=rand()%4; int nx=gx, ny=gy;
        if(d==0) nx++; if(d==1) nx--; if(d==2) ny++; if(d==3) ny--;
        if(nx>=0 && nx<COLS && ny>=0 && ny<ROWS && M[ny][nx]!='#'){ gx=nx; gy=ny; }
    }
}
void checkCollision(){
    if(px==gx && py==gy){
        if(power){ score+=150; Beep(600,80); gx=20; gy=5; }
        else{ lives--; Beep(300,200); if(lives<=0){ setC(12); cout<<"\nGame Over!\n"; gameOver=true; } else { px=1;py=1;gx=20;gy=5; } }
    }
}
int main(){
    srand((unsigned)time(0));
    system("mode 120,40");
    resetMap();
    lastInput = Clock::now();
    while(!gameOver){
        draw();
        if(_kbhit()){
            char c=_getch(); if(c=='x'||c=='X'){ gameOver=true; break; }
            if(c=='w'||c=='W') movePlayer(0,-1);
            if(c=='s'||c=='S') movePlayer(0,1);
            if(c=='a'||c=='A') movePlayer(-1,0);
            if(c=='d'||c=='D') movePlayer(1,0);
            lastInput=Clock::now();
        }
        moveGhost();
        checkCollision();
        spawnCherry();
        if(power){ powerT--; if(powerT<=0) power=false; }
        // inactivity
        int idle = (int)chrono::duration_cast<chrono::seconds>(Clock::now()-lastInput).count();
        if(idle>=idleTimeout-warnBefore && idle<idleTimeout){
            setC(14); cout<<"\nNo input. Auto close in "<<(idleTimeout-idle)<<"s. Press any key...\n"; setC(7);
        }
        if(idle>=idleTimeout){ setC(12); cout<<"\nAuto-closed due to inactivity.\n"; break; }
        Sleep(max(80 - level*5,25));
    }
    setC(7);
    cout<<"\nFinal Score: "<<score<<" Level: "<<level<<"\nThanks for playing!\n";
    return 0;
}
