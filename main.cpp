#include <iostream>
#include <random>
#include "raylib.h"
#include <cstdlib>

struct Giftdata{
    Image Ims;
    Texture2D texture;
    int currentAnime;
    int frameCount;
    int frameCounter;
    int frameDelay;
    bool loaded;

};

bool Loadgif(Giftdata& data, const char* path){
    int frameCount = 0;
    data.Ims = LoadImageAnim(path, &frameCount);
    if(data.Ims.data == nullptr){
        return false;
    }
    if(frameCount <= 0){
        UnloadImage(data.Ims);
        return false;
    }

    data.texture = LoadTextureFromImage(data.Ims);
    data.currentAnime = 0;
    data.frameCount = frameCount;
    data.frameCounter = 0;
    data.frameDelay = 8;
    data.loaded = true;

    return true;
}

void Updategif(Giftdata& data){
    if(!data.loaded) return;

    data.frameCounter++;
    if(data.frameCounter >= data.frameDelay){
        data.currentAnime++;

        if(data.currentAnime >= data.frameCount){
            data.currentAnime = 0;
        }
        size_t nextFrame = (size_t)data.Ims.width*data.Ims.height * 4* data.currentAnime;
        UpdateTexture(data.texture, (unsigned char*)data.Ims.data + nextFrame);

        data.frameCounter = 0;
    }
}

//void PlayGif(int& animFrames, Image& imScarfyAnim, Texture2D& texScarfyAnim){
      //if(frameCounter >= frameCount){

            //currentAnime++;
            //if(currentAnime >= animFrames){

                //currentAnime = 0;
            //}
            
 
               //size_t nextFrame = (size_t)imScarfyAnim.width*imScarfyAnim.height *4*currentAnime;
                 //UpdateTexture(texScarfyAnim, ((unsigned char *)imScarfyAnim.data) + nextFrame);
                //frameCounter =0 ;
        //}

//}

float Random(){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0.5f, 2.0f);
    return dis(gen);
}

bool CheckColl(Vector2& position, Image& imScarfyAnims){
    if((position.x + imScarfyAnims.width) >= GetScreenWidth() && position.x <= 0){
        position.x *= -1;
        return true;
    }
    return false;
}

void DragGift(Giftdata* pathGift, Vector2& offset, Vector2& movement, Vector2& mouse, bool& dragg){
    mouse = GetMousePosition();
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, {movement.x, movement.y, (float)pathGift->Ims.width * 0.9f, (float)pathGift->Ims.height * 0.9f})){
        dragg = true;
        offset.x = mouse.x - movement.x;
        offset.y =  mouse.y - movement.y;
    }

    if(dragg){
            movement.x = mouse.x - offset.x;
            movement.y = mouse.y - offset.y;
            if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
                dragg = false;
            }
    }
}



int main(void){
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT);
    const int WIDTH = 1020;
    const int HEIGTH = 800;


    InitWindow(WIDTH, HEIGTH, "gif character");
    SetTargetFPS(60);
    int animFrames = 0;
    Giftdata gift = {};
    Giftdata pathGift[100] = {0};
  //  Image imScarfyAnim = LoadImageAnim("GIF/camel.gif", &animFrames);
    //if(imScarfyAnim.data == nullptr){
        //std::cout<<"cannot load GIF \n";
        //return 1;
    //}
    if(!Loadgif(gift, "GIF/camel.gif")){
        std::cerr << "Cannot load GIF: GIF/camel.gif\n";
        CloseWindow();
        return 1;
    }
    Vector2 movement = {0, 0};
    Vector2 offset = {0};
    Vector2 mouse = {0};
    bool dragg = false;
    int gifSpeed = 3;
    bool isMoved = false;
    int giftCount = 0;
    char *filePaths[4096] = {0};
    Texture2D texPaths[4096] ={0};
    for(int i = 0; i < 4096; i++){
        filePaths[i] = (char*)RL_CALLOC(2048, 1);
    }

    
    //Texture2D texScarfyAnim = LoadTextureFromImage(imScarfyAnim);
    while(!WindowShouldClose()){
        if(IsFileDropped()){
            FilePathList droppedFiles = LoadDroppedFiles();
             for(int i = 0, offset = giftCount; i < (int)droppedFiles.count; i++){
                if(giftCount >= 100){
                    break;
                }
                const char* path = droppedFiles.paths[i];
                if(IsFileExtension(path, ".gif")){
                    if(Loadgif(pathGift[giftCount], path)){
                        giftCount++;
                    }
                }
             }
             UnloadDroppedFiles(droppedFiles);
        }
        //frameCounter++;
        Vector2 mousePos = GetMousePosition();
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
           CheckCollisionPointRec(mousePos, {movement.x, movement.y, (float)gift.Ims.width * 0.9f, (float)gift.Ims.height * 0.9f})){
            dragg = true;
            offset.x = mousePos.x - movement.x;
            offset.y = mousePos.y - movement.y;
        }
        if(dragg){
            movement.x = mousePos.x - offset.x;
            movement.y = mousePos.y - offset.y;
            if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
                dragg = false;
            }
        }
        Updategif(gift);
        if(IsKeyDown(KEY_F)){
            isMoved = true;

        }
        if(isMoved){
            movement.x += Random() * gifSpeed;
        }
        if((movement.x + gift.Ims.width) >= GetScreenWidth() || movement.x <= 0){
            gifSpeed *= -1;
        }
        DragGift(pathGift, offset, movement, mouse, dragg);
     

        BeginDrawing();
        ClearBackground(BLANK);
        if(giftCount == 0){
            DrawText("Drop your files here", 100, 40, 20, DARKGRAY);
        }else{
            DrawText("Dropping files", 100, 40, 20, DARKGRAY);
            for(int i = 0; i < giftCount; i++){
                  Updategif(pathGift[i]);

            DrawTextureEx(
                pathGift[i].texture,
                {(float)(i * 150), 100},
                0.0f,
                0.5f,
                WHITE
            );

            }
            
        }
        DrawTextureEx(gift.texture, movement, 0.9f, 0.9f, WHITE);

        EndDrawing();
    }
       for (int i = 0; i < 4096; i++)
    {
        RL_FREE(filePaths[i]); // Free allocated memory for all filepaths
    }
    UnloadTexture(gift.texture);
    UnloadImage(gift.Ims);



    CloseWindow();

    return 0;
}