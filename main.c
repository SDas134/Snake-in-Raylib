#include <stdlib.h>
#include <raylib.h>
#include <time.h>

#define WIDTH 900
#define HEIGHT 900
#define nROWS 100
#define nCOLS 100
#define START_SIZE 5


Rectangle* block;
short int* body;
int snakesize = START_SIZE;
int startj=START_SIZE-1;
int starti=nROWS/2;
int endj=0;
int endi=nROWS/2;
typedef enum{
    right,left,down,up} direction;
direction snakedirection=right;
//perfect
int mod(int n,int b)
{
    return (((n%b)+b)%b);
}
//only called at the start
void initsnake()
{
    int j=startj;
    for(int i=0;i<snakesize;i++)
    {
        body[starti*nROWS+j]=1;
        DrawRectangleRec(block[starti*nROWS+j], SKYBLUE);
        j--;
    }
}
//perfect
Rectangle* drawFood(Rectangle** food)
{
    if(!food) DrawRectangleRec(**food, BLACK);
    *food=&block[(nROWS*GetRandomValue(0, nROWS-1))+GetRandomValue(0, nCOLS-1)];
    //sprintf(str,"Score:%d",snakesize);
    //DrawText(str,10,10 ,20 , SKYBLUE);
    DrawRectangleRec(**food, SKYBLUE);
    return *food;
}
//finding the nearest 1 that is not the head and maintains the size of snake have to make changes to it once i implement collision with itself
void deleteEnd()
{
    //right
    if(body[mod(endi,nROWS)*nROWS+mod(endj+1,nCOLS)]==1 && (mod(endi,nROWS)*nROWS+mod(endj+1,nCOLS)) != (mod(starti,nROWS)*nROWS+mod(startj,nCOLS)))
    {
        body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=0;
        DrawRectangleRec(block[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS],BLACK);
        endj++;
        return;
    }
    //left
    else if(body[mod(endi,nROWS)*nROWS+mod(endj-1,nCOLS)]==1 && (mod(endi,nROWS)*nROWS+mod(endj-1,nCOLS)) != (mod(starti,nROWS)*nROWS+mod(startj,nCOLS)))
    {
        body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=0;
        DrawRectangleRec(block[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS],BLACK);
        endj--;
        return;
    }
    //down
    else if(body[mod(endi+1,nROWS)*nROWS+mod(endj,nCOLS)]==1 && (mod(endi+1,nROWS)*nROWS+mod(endj,nCOLS)) != (mod(starti,nROWS)*nROWS+mod(startj,nCOLS)))
    {
        body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=0;
        DrawRectangleRec(block[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS],BLACK);
        endi++;
        return;
    }
    //up
    else if(body[mod(endi-1,nROWS)*nROWS+mod(endj,nCOLS)]==1 && (mod(endi-1,nROWS)*nROWS+mod(endj,nCOLS)) != (mod(starti,nROWS)*nROWS+mod(startj,nCOLS)))
    {
        body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=0;
        DrawRectangleRec(block[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS],BLACK);
        endi--;
        return;
    }
   
}
//works but not ideal
void snakeAppend()
{
    switch(snakedirection)
    {
        case right:
                    endj--;
                    body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=1;
                    return;
        case left:
                    endj++;
                    body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=1;
                    return;
        case down:
                    endi--;
                    body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=1;
                    return;
        case up:
                    endi++;
                    body[mod(endj,nCOLS)+mod(endi,nROWS)*nROWS]=1;
                    return;

    }
}
void game(Rectangle** food)
{
    if(*food == NULL)
    {
        initsnake();
        *food=drawFood(food);
    }
    //collision with food
    if(CheckCollisionRecs(block[mod(startj,nCOLS)+mod(starti,nROWS)*nROWS], **food))
    {
        snakesize++;
        snakeAppend();
        *food=drawFood(food);
    }
    direction oldsnakedirection = snakedirection;
    switch(GetKeyPressed())
    {
        case 262://right-arrow key
                if(oldsnakedirection==right || oldsnakedirection==left) goto default_label;
                snakedirection=right;
                DrawRectangleRec(block[mod(++startj,nCOLS)+mod(starti,nROWS)*nROWS], SKYBLUE);
                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                deleteEnd();
                return;
        case 263://left-arrow key
                if(oldsnakedirection==left || oldsnakedirection==right) goto default_label;
                snakedirection=left;
                DrawRectangleRec(block[mod(--startj,nCOLS)+mod(starti,nROWS)*nROWS], SKYBLUE);
                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                deleteEnd();
                return;
        case 264://down-arrow key
                if(oldsnakedirection==down || oldsnakedirection==up) goto default_label;
                snakedirection=down;
                DrawRectangleRec(block[mod(startj,nCOLS)+mod(++starti,nROWS)*nROWS], SKYBLUE);
                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                deleteEnd();
                return;
        case 265://up-arrow key
                if(oldsnakedirection==up|| oldsnakedirection==down) goto default_label;
                snakedirection=up;
                DrawRectangleRec(block[mod(startj,nCOLS)+mod(--starti,nROWS)*nROWS], SKYBLUE);
                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                deleteEnd();
                return;
        default_label:
        default://no key pressed
                switch (oldsnakedirection) 
                {
                    case right:
                                DrawRectangleRec(block[mod(++startj,nCOLS)+mod(starti,nROWS)*nROWS], SKYBLUE);
                                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                                deleteEnd();
                                return;
                    case left:
                                DrawRectangleRec(block[mod(--startj,nCOLS)+mod(starti,nROWS)*nROWS], SKYBLUE);
                                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                                deleteEnd();
                                return;
                    case down:
                                DrawRectangleRec(block[mod(startj,nCOLS)+(mod(++starti,nROWS)*nROWS)], SKYBLUE);
                                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                                deleteEnd();
                                return;
                    case up:
                                DrawRectangleRec(block[mod(startj,nCOLS)+(mod(--starti,nROWS)*nROWS)], SKYBLUE);
                                body[mod(starti,nROWS)*nROWS+mod(startj,nCOLS)] =1;
                                deleteEnd();
                                return;
                }
    }
    return;
}
//TODO  snake collision with itself right now it is undefined 
int main()
{
    SetRandomSeed(time(0));
    if(!(block=(Rectangle*)malloc(nCOLS*nROWS*sizeof(Rectangle)))) exit(1);
    if(!(body=(short int*)calloc(nCOLS*nROWS,sizeof(short int)))) exit(1);
    for(int i=0;i<nROWS;i++)
    {
        for(int j=0;j<nCOLS;j++)
        {
            block[i*nROWS+j]=(Rectangle){(float)(j*((float)WIDTH/nCOLS)),(float)(i*((float)HEIGHT/nROWS)),(float)((float)WIDTH/nCOLS),(float)((float)HEIGHT/nROWS)};
        }
    }
    InitWindow(WIDTH, HEIGHT, "Snake");
    Rectangle* food=NULL;
    SetTargetFPS(60);
    while(!WindowShouldClose())
    {
        BeginDrawing();
        game(&food);
        EndDrawing();
        
    }
    free(block);
    free(body);
}