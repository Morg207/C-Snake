
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef enum{
   UP,
   DOWN,
   LEFT,
   RIGHT 
}Direction;

typedef struct{
   int x;
   int y;
}Vector2; 

typedef struct{
   Vector2 segment;
}Segment;

typedef struct{
   Segment *body;
   int len;
   int capacity;
   Direction dir;
}Snake;

typedef struct{
   Vector2 pos;
}Apple;

typedef struct {
   SDL_AudioSpec spec;
   SDL_AudioStream *audioStream;
   Uint8 *wavData;
   Uint32 wavLen;
}SoundData;

typedef struct{
   Snake snake;
   Apple apple;
   SDL_Window *window;
   SDL_Renderer *renderer;
   SDL_Texture *fontTexture;
   TTF_Font *scoreFont;
   SoundData eatSound;
   SoundData deathSound; 
   int score;
   int lastScore;
   int width;
   int height;
   int cellsX;
   int cellsY;
   int cellSize;
   bool running;
}GameState;
 
void initSnake(Snake *snake);
void reallocSnake(Snake *snake);
void runGame(GameState *gameState);
void update(GameState *gameState);
void draw(GameState *gameState);
void moveSnake(GameState *gameState);
void eatApple(GameState *gameState);
bool collideWithWalls(GameState *gameState);
bool collideWithBody(GameState *gameState);
void resetSnake(GameState *gameState);
void updateScore(GameState *gameState);
void drawScore(GameState *gameState);
void drawApple(GameState *gameState);
void drawSnake(GameState *gameState);
void loadScoreFont(GameState *gameState);
void destroyResources(GameState *gameState);
SoundData loadSound(char *path);
void loadSounds(GameState *gameState);
void playSound(SoundData *soundData);

int main(int argc, char *argv[]){
   if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
      return 1;
   }
   if(!TTF_Init()){
      SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL TTF: %s", SDL_GetError());
      return 1;
   }
   GameState gameState;
   gameState.running = true;
   gameState.width = 640;
   gameState.height = 480;
   gameState.cellSize = 20;
   gameState.score = 0;
   gameState.lastScore = -1;
   gameState.cellsX = (int)(gameState.width / gameState.cellSize);
   gameState.cellsY = (int)(gameState.height / gameState.cellSize);
   gameState.apple.pos.x = rand() % gameState.cellsX;
   gameState.apple.pos.y = rand() % gameState.cellsY;
   if(!SDL_CreateWindowAndRenderer("Snake", gameState.width, gameState.height,
   0,&gameState.window,&gameState.renderer)){
     SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
     return 1;
   }
   SDL_SetRenderVSync(gameState.renderer,true);
   initSnake(&gameState.snake);
   loadScoreFont(&gameState);
   loadSounds(&gameState);
   runGame(&gameState);
   return 0;
}

void loadSounds(GameState *gameState){
   SoundData eatSound = loadSound("Audio/eat sound.wav");
   SoundData deathSound = loadSound("Audio/death sound.wav");
   gameState->eatSound = eatSound;
   gameState->deathSound = deathSound;
}

SoundData loadSound(char *path){
   SoundData soundData;
   if (!SDL_LoadWAV(path, &soundData.spec, &soundData.wavData, &soundData.wavLen)) {
        printf("Failed to load wav: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
   }
   SDL_AudioStream *stream = SDL_OpenAudioDeviceStream(
   SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&soundData.spec,NULL,NULL);
   if (!stream) {
      printf("Failed to open audio stream: %s\n", SDL_GetError());
      exit(EXIT_FAILURE);
   }
   soundData.audioStream = stream;
   return soundData; 
}

void playSound(SoundData *soundData){
   SDL_ClearAudioStream(soundData->audioStream);
   SDL_PutAudioStreamData(soundData->audioStream, soundData->wavData, soundData->wavLen);
   SDL_ResumeAudioStreamDevice(soundData->audioStream);
}

void updateScore(GameState *gameState){
   if(gameState->score != gameState->lastScore){
     if (gameState->fontTexture) {
       SDL_DestroyTexture(gameState->fontTexture);
     }
     SDL_Color scoreColour = {255, 255, 255, 255};
     char buffer[512];
     snprintf(buffer, sizeof(buffer),"Score: %d", gameState->score);
     SDL_Surface *scoreSurface = TTF_RenderText_Blended(gameState->scoreFont,buffer,0,scoreColour);
     SDL_Texture *scoreTexture = SDL_CreateTextureFromSurface(gameState->renderer, scoreSurface);
     gameState->fontTexture = scoreTexture;
     SDL_DestroySurface(scoreSurface);
     gameState->lastScore = gameState->score;
  } 
}

void loadScoreFont(GameState *gameState){
   TTF_Font *font = TTF_OpenFont("Fonts/pixel.ttf", 30);
   if(!font){
      printf("Failed to load font: %s\n", SDL_GetError());
      exit(EXIT_FAILURE);
   }
   gameState->scoreFont = font; 
}

void drawScore(GameState *gameState){
   SDL_FRect dst;
   SDL_GetTextureSize(gameState->fontTexture, &dst.w, &dst.h);
   dst.x = 250;
   dst.y = 20;  
   SDL_RenderTexture(gameState->renderer, gameState->fontTexture, NULL, &dst);
}

void drawApple(GameState *gameState){
   SDL_FRect appleRect = {(float)gameState->apple.pos.x*gameState->cellSize,
   (float)gameState->apple.pos.y*gameState->cellSize, (float)gameState->cellSize, (float)gameState->cellSize};
   SDL_SetRenderDrawColor(gameState->renderer, 0xeb, 0x40, 0x34, 0xFF);
   SDL_RenderFillRect(gameState->renderer, &appleRect);
}

void drawSnake(GameState *gameState){
   Snake *snake = &gameState->snake;
   for(int i=0; i<gameState->snake.len; i++){
      int x = snake->body[i].segment.x * gameState->cellSize;
      int y = snake->body[i].segment.y * gameState->cellSize;
      SDL_FRect bodyPart = {(float)x, (float)y, (float)gameState->cellSize, (float)gameState->cellSize};
      SDL_SetRenderDrawColor(gameState->renderer, 0x3f, 0xa6, 0x5a, 0xFF);
      SDL_RenderFillRect(gameState->renderer, &bodyPart);
   }
} 

void draw(GameState *gameState){
   drawApple(gameState);
   drawSnake(gameState);
   drawScore(gameState);
} 

void update(GameState *gameState){
   moveSnake(gameState);
   if(collideWithWalls(gameState)){
      return;
   }
   if(collideWithBody(gameState)){
      return;
   }
   eatApple(gameState);
   updateScore(gameState);
}

bool collideWithWalls(GameState *gameState){
   Snake *snake = &gameState->snake;
   Segment *head = &snake->body[0];
   if(head->segment.x < 0 || head->segment.x >= gameState->cellsX || 
      head->segment.y < 0 || head->segment.y >= gameState->cellsY){
      playSound(&gameState->deathSound);
      resetSnake(gameState);
      return true;
   }
   return false;
}

bool collideWithBody(GameState *gameState){
   Snake *snake = &gameState->snake;
   Segment *head = &snake->body[0];
   for(int i=1; i<snake->len; i++){
      Segment *bodyPart = &snake->body[i];
      if(bodyPart->segment.x == head->segment.x && bodyPart->segment.y == head->segment.y){
         playSound(&gameState->deathSound);
         resetSnake(gameState);
         return true;
      }
   }
   return false;
}

void resetSnake(GameState *gameState){
   Snake *snake = &gameState->snake;
   snake->capacity = 32;
   snake->len = 3;
   snake->body[0].segment = (Vector2){28, 20};
   snake->body[1].segment = (Vector2){29, 20};
   snake->body[2].segment = (Vector2){30, 20};
   snake->dir = LEFT;
   gameState->score = 0;
   gameState->lastScore = -1;
   gameState->apple.pos.x = rand() % gameState->cellsX;
   gameState->apple.pos.y = rand() % gameState->cellsY;
}

void eatApple(GameState *gameState){
   Snake *snake = &gameState->snake;
   Segment *head = &snake->body[0];
   Apple *apple = &gameState->apple;
   if(head->segment.x == apple->pos.x && head->segment.y == apple->pos.y){
      reallocSnake(snake);
      Segment tail = snake->body[snake->len - 1];
      snake->len++;
      gameState->score++;
      playSound(&gameState->eatSound);
      snake->body[snake->len - 1] = tail;
      apple->pos.x = rand() % gameState->cellsX;
      apple->pos.y = rand() % gameState->cellsY;
   }
} 

void moveSnake(GameState *gameState){
   Snake *snake = &gameState->snake;
   for(int i=snake->len-1; i>0; i--){
     snake->body[i] = snake->body[i-1];
   }
   if(snake->dir == LEFT){
     snake->body[0].segment.x -= 1;
   }
   if(snake->dir == RIGHT){
     snake->body[0].segment.x += 1;
   }
   if(snake->dir == UP){
      snake->body[0].segment.y -= 1;
   }
   if(snake->dir == DOWN){
      snake->body[0].segment.y += 1;
   }
}

void runGame(GameState *gameState){
    SDL_Event event;
    Uint64 lastTime = SDL_GetTicks();
    Uint64 fps = 8;
    double accumulator = 0.0;
    double dt = 1000.0 / (double)fps;
    while (gameState->running) {
        while (SDL_PollEvent(&event)) {
          if (event.type == SDL_EVENT_QUIT) {
             gameState->running = false;
            }
          if(event.type == SDL_EVENT_KEY_DOWN){
            switch(event.key.key){
               case SDLK_A:
                  if(gameState->snake.dir != RIGHT){
                    gameState->snake.dir = LEFT;
                  }
                  break;
               case SDLK_D:
                  if(gameState->snake.dir != LEFT){
                    gameState->snake.dir = RIGHT;
                  }
                  break; 
               case SDLK_W:
                  if(gameState->snake.dir != DOWN){
                    gameState->snake.dir = UP;
                  }
                  break;
               case SDLK_S:
                  if(gameState->snake.dir != UP){
                    gameState->snake.dir = DOWN;
                  }
                  break;
               case SDLK_ESCAPE:
                  gameState->running = false;
                  break;
            }
          }
         }
        Uint64 now = SDL_GetTicks();
        double elapsed = (double)(now-lastTime);
        lastTime = now;
        accumulator += elapsed;
        SDL_SetRenderDrawColor(gameState->renderer, 0x43, 0x44, 0x45, 0x00);
        SDL_RenderClear(gameState->renderer);
        while(accumulator >= dt){
         update(gameState);
         accumulator -= dt; 
        }
         draw(gameState);
         SDL_RenderPresent(gameState->renderer);
    }
    destroyResources(gameState);
}

void destroyResources(GameState *gameState){
   free(gameState->snake.body);
   SDL_free(gameState->eatSound.wavData);
   SDL_free(gameState->deathSound.wavData);
   SDL_DestroyAudioStream(gameState->eatSound.audioStream);
   SDL_DestroyAudioStream(gameState->deathSound.audioStream);
   TTF_CloseFont(gameState->scoreFont);
   TTF_Quit();
   SDL_DestroyRenderer(gameState->renderer);
   SDL_DestroyWindow(gameState->window);
   SDL_Quit();
}

void initSnake(Snake *snake){
   srand(time(NULL));
   snake->capacity = 32;
   snake->len = 3;
   snake->body = (Segment*)malloc(sizeof(Segment)*snake->capacity);
   snake->body[0].segment = (Vector2){28, 20};
   snake->body[1].segment = (Vector2){29, 20};
   snake->body[2].segment = (Vector2){30, 20};
   snake->dir = LEFT; 
}

void reallocSnake(Snake *snake){
   if(snake->len >= snake->capacity){
      snake->capacity = snake->capacity*2;
      Segment *segments = (Segment*)realloc(snake->body,sizeof(Segment)*snake->capacity);
      snake->body = segments;
   }
}