#include <libpad.h>

#include <dmaKit.h>
#include <gsToolkit.h>

typedef struct {
    char displayname[64];
    int  dircheck;
    char filename[256];
} entries;

typedef struct {
    int offset_x;
    int offset_y;
    int display;
    u8 emulation;
    u8 interlace;
    u8 filter;
    int aspect_ratio;
    u8 sound;
    char elfpath[1024];
    char savepath[1024];
    char skinpath[1024];
    char homepath[1024];
    u16 PlayerInput[4][15];
    u8 input_4p_adaptor;
    int autofire_pattern;
    int current_palette;
    u8 vibration;
} vars;

typedef struct {
    u64 frame;
    u64 textcolor;
    u64 highlight;
    u64 bgColor1;
    u64 bgColor2;
    u64 bgColor3;
    u64 bgColor4;
    char bgTexture[1024];
    char bgMenu[1024];
} skin;

// Experimental "240p Pixel" display mode (value of Settings.display).
// NTSC 240p for both the menus and the game. The menus use a 640 wide picture
// and the game a 256 wide one (one NES pixel = one screen pixel). Only the
// pixel width changes between them; the video signal stays the same.
#define DISPLAY_240P 3
#define IS_240P (Settings.display == DISPLAY_240P)
// Menus are laid out on 480 lines and drawn at half height in 240p
#define UI_HEIGHT (IS_240P ? 480 : gsGlobal->Height)
#define UI_Y(y) (IS_240P ? (float)(y) * 0.5f : (float)(y))
#define MENU_MAGH 3 // 2560 / 640 - 1
#define GAME_MAGH 9 // 2560 / 256 - 1

// 240p: set while the in-game menu is open, so the game picture behind it
// is drawn for the 640 wide menu picture
extern u8 game_wide;

// Initialization prototypes
void SetupGSKit();
void InitPS2();
void init_custom_screen();
void setupPS2Pad();

void SetDisplayOffset();
void SetPixelWidth(int magh);
void DrawScreen(GSGLOBAL *gsGlobal);

// Text related prototypes
int loadFont(char *path_arg);
void drawChar(unsigned int c, int x, int y, int z, u64 colour);
int printXY(const char *s, int x, int y, int z, u64 colour, int draw, int space);

// GUI related prototypes
void RunLoaderElf(char *filename, char *party);
char* Browser(int files_too, int menu_id);
void menu_background(float x1, float y1, float x2, float y2, int z);
void menu_primitive(char *title, GSTEXTURE *gsTexture, float x1, float y1, float x2, float y2);
void browser_primitive(char *title1, char *title2, GSTEXTURE *gsTexture, float x1, float y1, float x2, float y2);

// CNF handling prototypes
  // Global
void Load_Global_CNF(char *CNF_path_p);
void Save_Global_CNF(char *CNF_path_p);
void Default_Global_CNF();
  // Skin
void Load_Skin_CNF(char *CNF_path_p);
void Save_Skin_CNF(char *CNF_path_p);
void Default_Skin_CNF();
