#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspge.h>
#include <pspctrl.h>
#include <math.h>

PSP_MODULE_INFO("AL AHLI ALHAWAIT", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define W 480
#define H 272

static unsigned int __attribute__((aligned(16))) list[262144];
static unsigned short __attribute__((aligned(16))) fb[2][W * H];
static int frame = 0;

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

float playerX = 240, playerY = 136;
float ballX = 260, ballY = 136;

void rect(float x, float y, float w, float h, unsigned int color) {
    Vertex v[6] = {
        {color,x,y,0}, {color,x+w,y,0}, {color,x,y+h,0},
        {color,x+w,y,0}, {color,x+w,y+h,0}, {color,x,y+h,0}
    };
    sceGuDrawArray(GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D,
        6, 0, v);
}

void circle(float x, float y, float r, unsigned int color) {
    Vertex v[48];
    for(int i=0;i<16;i++) {
        float a = i * 6.2831853f / 16.0f;
        float b = (i+1) * 6.2831853f / 16.0f;
        v[i*3]   = (Vertex){color,x,y,0};
        v[i*3+1] = (Vertex){color,x+cosf(a)*r,y+sinf(a)*r,0};
        v[i*3+2] = (Vertex){color,x+cosf(b)*r,y+sinf(b)*r,0};
    }
    sceGuDrawArray(GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D,
        48, 0, v);
}

void initGraphics(void) {
    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_5650, fb[0], W);
    sceGuDispBuffer(W,H,(void*)0x44000000,W);
    sceGuOffset(2048-(W/2),2048-(H/2));
    sceGuViewport(2048,2048,W,H);
    sceGuScissor(0,0,W,H);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuClearColor(0xFF174D22);
    sceGuClear(GU_COLOR_BUFFER_BIT);
    sceGuFinish();
    sceGuSync(0,0);
    sceGuDisplay(GU_TRUE);
}

void drawPitch(void) {
    rect(0,0,W,H,0xFF176B32);

    for(int i=0;i<8;i++)
        if(i%2==0)
            rect(i*60,0,60,H,0xFF1D7439);

    rect(8,8,464,256,0xFFFFFFFF);
    rect(239,8,2,256,0xFFFFFFFF);
    circle(240,136,42,0xFFFFFFFF);
    circle(240,136,39,0xFF176B32);

    rect(8,86,65,100,0xFFFFFFFF);
    rect(10,88,61,96,0xFF176B32);
    rect(407,86,65,100,0xFFFFFFFF);
    rect(409,88,61,96,0xFF176B32);

    rect(0,118,9,36,0xFFFFFFFF);
    rect(471,118,9,36,0xFFFFFFFF);

    circle(240,136,3,0xFFFFFFFF);
}

void drawPlayers(void) {
    circle(240,50,9,0xFFFFD700);
    circle(175,88,9,0xFFFFD700);
    circle(305,88,9,0xFFFFD700);
    circle(140,145,9,0xFFFFD700);
    circle(340,145,9,0xFFFFD700);
    circle(190,195,9,0xFFFFD700);
    circle(290,195,9,0xFFFFD700);
    circle(240,225,9,0xFFFFD700);
    circle(215,250,8,0xFFFFD700);

    circle(240,playerY,10,0xFFFF2020);
    circle(180,45,9,0xFF20A0FF);
    circle(300,45,9,0xFF20A0FF);
    circle(110,110,9,0xFF20A0FF);
    circle(370,110,9,0xFF20A0FF);
    circle(180,180,9,0xFF20A0FF);
    circle(300,180,9,0xFF20A0FF);
    circle(240,220,9,0xFF20A0FF);
}

void drawBall(void) {
    circle(ballX,ballY,5,0xFFFFFFFF);
    circle(ballX,ballY,2,0xFF111111);
}

int main(void) {
    initGraphics();

    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    while(1) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad,1);

        if(pad.Buttons & PSP_CTRL_START)
            break;

        float speed = 2.5f;
        playerX += pad.Lx < 110 ? -speed : 0;
        playerX += pad.Lx > 145 ? speed : 0;
        playerY += pad.Ly < 110 ? -speed : 0;
        playerY += pad.Ly > 145 ? speed : 0;

        if(pad.Buttons & PSP_CTRL_LEFT) playerX -= speed;
        if(pad.Buttons & PSP_CTRL_RIGHT) playerX += speed;
        if(pad.Buttons & PSP_CTRL_UP) playerY -= speed;
        if(pad.Buttons & PSP_CTRL_DOWN) playerY += speed;

        if(playerX<20) playerX=20;
        if(playerX>460) playerX=460;
        if(playerY<20) playerY=20;
        if(playerY>252) playerY=252;

        if(pad.Buttons & PSP_CTRL_CROSS) {
            ballX = playerX + 15;
            ballY = playerY;
        } else {
            if(ballX < playerX+10) ballX += 0.4f;
            if(ballX > playerX+10) ballX -= 0.4f;
            if(ballY < playerY) ballY += 0.4f;
            if(ballY > playerY) ballY -= 0.4f;
        }

        sceGuStart(GU_DIRECT,list);
        sceGuClearColor(0xFF176B32);
        sceGuClear(GU_COLOR_BUFFER_BIT);

        drawPitch();
        drawPlayers();
        drawBall();

        sceGuFinish();
        sceGuSync(0,0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();

        frame++;
    }

    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
