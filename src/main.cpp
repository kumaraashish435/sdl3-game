#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <vector>
#include <string> 

#include <iostream>
#include "animation/animation.h"


struct SdlState
{
    /* data */
    SDL_Window *window ;
    SDL_Renderer *renderer;
    int width , height , logW , logH;

};


void cleanup(SdlState &state);
bool initialize(SdlState &state);

//Resource loading
struct Resources
{
    const int ANIM_PLAYER_IDLE = 0;
    std::vector<Animation> playerAnims;
    std::vector<SDL_Texture*> textures;
    SDL_Texture *texIdle;
 
    SDL_Texture *loadTexture(SDL_Renderer *renderer, const std::string &filepath){
        SDL_Texture *tex = IMG_LoadTexture(renderer, filepath.c_str());
        SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
        textures.push_back(tex);
        return tex;
    }  

    void load(SdlState &state){
        playerAnims.resize(5);
        playerAnims[ANIM_PLAYER_IDLE] = Animation(8, 1.8f);

        texIdle = loadTexture(state.renderer, "src/assests/sprites/idle/_idle.png");
    }
    void free(){
        for (auto tex : textures){
            SDL_DestroyTexture(tex);
        }
    }
};




int main(){

    SdlState state;
    state.width = 900;
    state.height = 700;
    state.logW = 640;
    state.logH = 480;

    if (!initialize(state)){
        return 1;
    }
    

    //load game image
    Resources res;
    res.load(state);


    //setup game data
    const bool *keys = SDL_GetKeyboardState(nullptr);
    uint64_t PreviousTime = SDL_GetTicks();
    float playerX = 150.0f;
    const float floor = state.logH;
    bool flipHorizontal = false;

    //start game loop
    bool running = true;

    while (running){
        SDL_Event event{0};
        uint64_t nowTime = SDL_GetTicks();
        float deltaTime = (nowTime - PreviousTime) / 200.0f;
        while (SDL_PollEvent(&event)){
            switch (event.type)
            {
                case SDL_EVENT_QUIT:
                {
                    running = false;
                    break;
                }
                case SDL_EVENT_WINDOW_RESIZED:
                {
                    state.width = event.window.data1;
                    state.height = event.window.data2;
                    std::cout << "Window resized to " << state.width << "x" << state.height << std::endl;
                    break;
                }
                
            }
        }

        //handle movement
        float moveSpeed = 0;
        if (keys[SDL_SCANCODE_A]){
            moveSpeed += -20.0f;
            flipHorizontal = true;
        }
        if(keys[SDL_SCANCODE_D]){
            moveSpeed += 20.0f;
            flipHorizontal = false;
        }
        playerX += moveSpeed * deltaTime;


        //perform drawing 
        SDL_SetRenderDrawColor(state.renderer, 0, 215, 255, 255);
        SDL_RenderClear(state.renderer);

        const float spriteSize = 128;
        SDL_FRect src{
            .x = 0,
            .y = 0,
            .w = spriteSize,
            .h = spriteSize,
        };

        SDL_FRect dst{
            .x = playerX,
            .y = floor - spriteSize,
            .w = spriteSize,
            .h = spriteSize,
        };

        SDL_RenderTextureRotated(state.renderer, res.texIdle, &src, &dst, 0.0, nullptr,(flipHorizontal)?  SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);

        //swap buffers
        SDL_RenderPresent(state.renderer);
        PreviousTime = nowTime;
    }



    res.free();
    cleanup(state);
    return 0;
}



bool initialize(SdlState &state){
    bool initSuccess = true;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        initSuccess = false;
    }
    
    //create window

    state.window = SDL_CreateWindow("Hello World!", state.width, state.height, SDL_WINDOW_RESIZABLE);
    if (!state.window){
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        cleanup(state);
        initSuccess = false;
    }

    //create renderer
    state.renderer = SDL_CreateRenderer(state.window, 0);
    if (!state.renderer)
    {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        cleanup(state);
        initSuccess = false;
    }


    //configure image loading for png
    SDL_SetRenderLogicalPresentation(state.renderer, state.logW, state.logH, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    return initSuccess;
}

void cleanup(SdlState &state){
    SDL_DestroyRenderer(state.renderer);
    SDL_DestroyWindow(state.window);
    SDL_Quit();
}