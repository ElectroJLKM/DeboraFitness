#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

//Los JereColores
#define CFONDO (Color){33, 31, 32, 255}
#define CGRIS2 (Color){56, 56, 56, 255}
#define CGRIS3 (Color){96, 96, 94, 255}
#define CGRIS4 0x77F327FF

//Los JereComandos
#define StyleReload() GuiLoadStyle(Style)

//Valores globales
const char* Style = "DeboraGUI.rgs";

int main(void){
    ///
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "Debora Fitness");
    SetWindowMinSize(1152, 648);
    SetTargetFPS(60);
    StyleReload();

    bool FullScreen = false;
    
    float Margen = 10.0f;
    float Grueso = 2.0f;    
    
    enum Menu{
        GuiNONE,
        GuiMenu,
        GuiConfig,
        GuiRecipes,
        GuiIngredients,
    };Menu MenuON = GuiMenu;
    
    ///
    while(!WindowShouldClose()){
        ///
        GuiSetStyle(DEFAULT, TEXT_SIZE, 20);

        float w = GetScreenWidth();
        float h = GetScreenHeight();
        
        if(IsKeyPressed(KEY_R)){MenuON = GuiMenu;}

        ///
        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
        ///

        //MENU
        if (MenuON == GuiMenu)
        {
            Rectangle ButtonMenu = {0,0,200,200};

            if (GuiButton({w / 2 - ButtonMenu.width / 2 - 220, h / 2 - ButtonMenu.height / 2, ButtonMenu.width, ButtonMenu.height}, "Configuracion")){
                MenuON = GuiConfig;}

            if (GuiButton({w / 2 - ButtonMenu.width / 2, h/2 - ButtonMenu.height / 2, ButtonMenu.width, ButtonMenu.height}, "Recetas")){
                MenuON = GuiRecipes;}
            
            if (GuiButton({w / 2 - ButtonMenu.width / 2 + 220, h / 2 - ButtonMenu.height / 2, ButtonMenu.width, ButtonMenu.height}, "Ingredientes")){
                MenuON = GuiIngredients;}
        }
        
        if (MenuON == GuiIngredients)
        {
            //Ventanas de divicion
            Rectangle RecIngredientsLeft = {Margen, Margen, (((w - Margen * 3) / 16) * 12) - Margen, h - Margen * 2};
            Rectangle RecIngredientsRight = {Margen + (((w - Margen * 3) / 16) * 12), Margen, ((w - Margen * 3) / 16) * 4 + Margen, h - Margen * 2};

            DrawRectangleLinesEx(RecIngredientsLeft, Grueso, GetColor(GuiGetStyle(DEFAULT, LINE_COLOR)));
            DrawRectangleLinesEx(RecIngredientsRight, Grueso, GetColor(GuiGetStyle(DEFAULT, LINE_COLOR)));

            {//3 Botones pedorros

            //Whith como constante
            const float ButtonIngredientsWidth = (RecIngredientsRight.width - Margen * 4) / 3.0f;

            GuiSetStyle(BUTTON,TEXT_COLOR_NORMAL,0xDEDEDEFF);
            GuiSetStyle(BUTTON,BASE_COLOR_NORMAL,0xFF3535FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_FOCUSED,0xCAFFC4FF);
            GuiSetStyle(BUTTON,BASE_COLOR_FOCUSED,0xFF3535FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_PRESSED,0xF70000FF);
            GuiSetStyle(BUTTON,BASE_COLOR_PRESSED,0xFF1717FF);
            GuiSetStyle(BUTTON,TEXT_COLOR_PRESSED,0xDEDEDEFF);
            GuiButton({RecIngredientsRight.x + Margen,h - Margen * 2 - 50,ButtonIngredientsWidth,50},"Eliminar");

            GuiSetStyle(BUTTON,TEXT_COLOR_NORMAL,0x393737FF);
            GuiSetStyle(BUTTON,BASE_COLOR_NORMAL,0x61E753FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_FOCUSED,0xCAFFC4FF);
            GuiSetStyle(BUTTON,BASE_COLOR_FOCUSED,0x59CF46FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_PRESSED,0x16C016FF);
            GuiSetStyle(BUTTON,BASE_COLOR_PRESSED,0x20FF20FF);
            GuiSetStyle(BUTTON,TEXT_COLOR_PRESSED,0x423E3EFF);
            GuiButton({RecIngredientsRight.x + Margen * 2 + ButtonIngredientsWidth,h - Margen * 2 - 50,ButtonIngredientsWidth,50},"Añadir");

            GuiSetStyle(BUTTON,BASE_COLOR_NORMAL,0x2E3132FF); //Original 0x181B1EFF
            GuiSetStyle(BUTTON,TEXT_COLOR_NORMAL,0xC2C8D0FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_FOCUSED,0xD3DBDFFF);
            GuiSetStyle(BUTTON,BASE_COLOR_FOCUSED,0xA7AFB0FF);
            GuiSetStyle(BUTTON,BORDER_COLOR_PRESSED,0x181B1EFF);
            GuiSetStyle(BUTTON,BASE_COLOR_PRESSED,0x8C8989FF); //Original 0xCE5E28FF
            GuiSetStyle(BUTTON,TEXT_COLOR_PRESSED,0xDEDEDEFF);
            GuiButton({RecIngredientsRight.x + Margen * 3 + ButtonIngredientsWidth * 2,h - Margen * 2 - 50,ButtonIngredientsWidth,50},"Editar");

            //Setea los colores por defecto
            StyleReload();
            }

            //Marco de visualizacion de ingrediente
            DrawRectangleLinesEx({RecIngredientsRight.x + Margen*2, Margen*3, RecIngredientsRight.width - Margen*4, 250}, Grueso, GetColor(GuiGetStyle(DEFAULT, LINE_COLOR)));

        }

        if (MenuON == GuiConfig)
        {
            //Boton FullScreen
            Rectangle CheckBox = {300, 100, 15, 15};

            if (GuiCheckBox(CheckBox, "FullScreen", &FullScreen)){

                if (FullScreen == true){
                    SetWindowSize(GetMonitorWidth(GetCurrentMonitor()), GetMonitorHeight(GetCurrentMonitor()));
                    ToggleFullscreen();
                }
                if (FullScreen == false){
                    ToggleFullscreen();
                    SetWindowSize(1280, 720);
                }
            }

            //
        }

        ///
        EndDrawing();
    }
    CloseWindow();
    return 0;
}