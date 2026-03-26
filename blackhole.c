#include <SDL2/SDL.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

#define BLACK_HOLE_MASS 200000.0
#define BLACK_HOLE_RADIUS 40
#define G 20.0
#define STAR_COUNT 120

typedef struct {
    double x, y;
    double vx, vy;
    Uint8 r,g,b;
} Star;

Star stars[STAR_COUNT];

double randf(double min, double max){
    return min + (double)rand()/RAND_MAX * (max-min);
}

void init_star(Star *s){
    double angle = randf(0, 2*M_PI);
    double dist = randf(300,390);
    double speed = randf(0.5,2.0);

    double cx = WIDTH/2;
    double cy = HEIGHT/2;

    s->x = cx + dist * cos(angle);
    s->y = cy + dist * sin(angle);

    s->vx = -speed * sin(angle);
    s->vy =  speed * cos(angle);

    s->r = rand()%55 + 200;
    s->g = rand()%55 + 200;
    s->b = rand()%100 + 100;
}

int update_star(Star *s){
    double cx = WIDTH/2;
    double cy = HEIGHT/2;

    double dx = cx - s->x;
    double dy = cy - s->y;
    double dist = hypot(dx,dy);

    if(dist < BLACK_HOLE_RADIUS)
        return 0;

    double force = G * BLACK_HOLE_MASS / (dist*dist);

    dx /= dist;
    dy /= dist;

    s->vx += dx * force / 5000.0;
    s->vy += dy * force / 5000.0;

    s->x += s->vx;
    s->y += s->vy;

    return 1;
}

void draw_circle(SDL_Renderer *r,int cx,int cy,int radius){
    for(int w=-radius; w<=radius; w++){
        for(int h=-radius; h<=radius; h++){
            if(w*w + h*h <= radius*radius)
                SDL_RenderDrawPoint(r,cx+w,cy+h);
        }
    }
}

int main(){

    srand(time(NULL));

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow(
        "Simulacao Buraco Negro",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,HEIGHT,0);

    SDL_Renderer *renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    for(int i=0;i<STAR_COUNT;i++)
        init_star(&stars[i]);

    int running = 1;
    SDL_Event event;

    while(running){

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT)
                running = 0;
        }

        SDL_SetRenderDrawColor(renderer,0,0,10,255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer,10,10,12,255);
        draw_circle(renderer,WIDTH/2,HEIGHT/2,BLACK_HOLE_RADIUS);

        for(int i=0;i<STAR_COUNT;i++){

            if(!update_star(&stars[i]))
                init_star(&stars[i]);

            SDL_SetRenderDrawColor(renderer,
                stars[i].r,
                stars[i].g,
                stars[i].b,
                255);

            SDL_RenderDrawPoint(renderer,
                (int)stars[i].x,
                (int)stars[i].y);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}