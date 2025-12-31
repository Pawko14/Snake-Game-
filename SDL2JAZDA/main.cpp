//Uzywalem funkcji DrawString() z templatki 

#define _CRT_SECURE_NO_WARNINGS
#include<SDL.h>
#include<SDL_image.h>
#include<stdio.h>
#include<cstdlib>
#include<time.h>
#include<math.h>
#include<string.h>

#define WinWidth 1080
#define WinHei 1920

//sciezki

#define SJablko "assets/jablko.png"
#define SJablkoLight "assets/jablkoLight.png"
#define SBanan "assets/Banan.png"
#define SBananLight "assets/BananLight.png"
#define SSnakeHead "assets/snakeHead.png"
#define SSnakeSrodek "assets/SnakeSroder.png"
#define SSnakeSrodekPrawa "assets/snakeprawa.png"
#define SSnakeSrodekLewa "assets/snakelewa.png"
#define SSnakeTail "assets/SnakeTail.png"


SDL_Texture* Obrazek1(SDL_Renderer* ren, const char* sciezka) {
    SDL_Surface* Pom = IMG_Load(sciezka);
    SDL_Texture* Obraz = SDL_CreateTextureFromSurface(ren, Pom);
    SDL_FreeSurface(Pom);
    return Obraz;
}

struct Czesci {
    int x;
    int y;
    int dir;
    bool Strona;
};

struct Snake {
    int lenght;
    Czesci* czesci;
    int Punkty;
    int Przyspieszenie;
    int StanGry;
    int Czas;
};

struct jablko {
    int x;
    int y;
    int Kolor;
};

struct Banan {
    int x;
    int y;
    int Dlugosc;
    bool alive;
};

void DrawString(SDL_Surface* screen, int x, int y, const char* text,
    SDL_Surface* charset) {
    int px, py, c;
    SDL_Rect s, d;
    s.w = 8;
    s.h = 8;
    d.w = 8;
    d.h = 8;
    while (*text) {
        c = *text & 255;
        px = (c % 16) * 8;
        py = (c / 16) * 8;
        s.x = px;
        s.y = py;
        d.x = x;
        d.y = y;
        SDL_BlitSurface(charset, &s, screen, &d);
        x += 8;
        text++;
    };
};


void Zapis(Snake* snake, jablko* Jablko, Banan* banan) {
    FILE* file;
    file = fopen("gamedata.txt", "w");
    fprintf(file, "%d %d %d\n", snake->lenght, snake->StanGry, snake->Czas);
    for (int i = 0; i < snake->lenght; i++) {
        fprintf(file, "%d %d %d\n", snake->czesci[i].x, snake->czesci[i].y, snake->czesci[i].dir);
    }
    fprintf(file, "%d %d\n", snake->Punkty, snake->Przyspieszenie);
    fprintf(file, "%d %d\n", Jablko->x, Jablko->y);
    if (banan->alive == true) {
        fprintf(file, "%d %d %d %d\n", banan->alive, banan->Dlugosc, banan->x, banan->y);
    }
    else {
        fprintf(file, "%d %d %d %d\n", banan->alive, 0, 0, 0);
    }
    fclose(file);
}

void Wczyt(Snake* snake, jablko* Jablko, Banan* banan) {
    FILE* file;
    file = fopen("gamedata.txt", "r");
    if (file == NULL) {
        printf("Nie odczytano");
    }
    else {
        int x;
        fscanf(file, "%d %d %d", &snake->lenght, &snake->StanGry, &snake->Czas);
        for (int i = 0; i < snake->lenght; i++) {
            fscanf(file, "%d %d %d", &snake->czesci[i].x, &snake->czesci[i].y, &snake->czesci[i].dir);
        }
        fscanf(file, "%d %d", &snake->Punkty, &snake->Przyspieszenie);
        fscanf(file, "%d %d", &Jablko->x, &Jablko->y);
        fscanf(file, "%d %d %d %d", &banan->alive, &banan->Dlugosc, &banan->x, &banan->y);
    }
    fclose(file);

}


int KliknieciaGracza(SDL_Event event, int dir, Snake* snake, jablko* Jablko, Banan* banan) {

    if ((event.type == SDL_QUIT)) {
        dir = 4;
    }

    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
        case SDLK_RIGHT:
            if (dir != 3 && snake->czesci[0].x != WinHei - 32) {
                dir = 2;
            }
            break;
        case SDLK_LEFT:
            if (dir != 2 && snake->czesci[0].x != 0) {
                dir = 3;
            }
            break;
        case SDLK_UP:
            if (dir != 1 && snake->czesci[0].y != 64) {
                dir = 0;
            }
            break;
        case SDLK_DOWN:
            if (dir != 0 && snake->czesci[0].y < WinWidth - 32) {
                dir = 1;
            }
            break;
        case SDLK_ESCAPE:
            dir = 4;
            break;
        case SDLK_n:
            dir = 5;
            break;
        case SDLK_s:
            Zapis(snake, Jablko, banan);
            break;
        case SDLK_i:
            Wczyt(snake, Jablko, banan);
            return snake->czesci[0].dir;
        }
    }
    return dir;
}

int KliknieciaGracza2(SDL_Event event, int dir, Snake* snake, jablko* Jablko, Banan* banan) {

    if ((event.type == SDL_QUIT)) {
        dir = 4;
    }

    if (event.type == SDL_KEYDOWN) {
        switch (event.key.keysym.sym) {
        case SDLK_ESCAPE:
            dir = 4;
            break;
        case SDLK_n:
            dir = 5;
            break;
        case SDLK_i:
            Wczyt(snake, Jablko, banan);
            return snake->czesci[0].dir;
        }
    }
    return dir;
}

void Jabuszko(jablko* Jablko, Snake* snake) {
    Jablko->x = rand() % 60 * 32;
    Jablko->y = rand() % 30 * 32 + 64;
    bool Prawda = true;
    int j = 0;
    while (Prawda) {
        j = 0;
        for (int i = 0; i < snake->lenght; i++) {
            if (Jablko->x == snake->czesci[i].x && Jablko->y == snake->czesci[i].y) {
                Jablko->x = rand() % 60 * 32;
                Jablko->y = rand() % 30 * 32 + 64;
                j++;
            }
        }
        if (j > 0) {
            Prawda = true;
        }
        else {
            Prawda = false;
        }
    }
}


void Banan1(Banan* banan, Snake* snake) {
    banan->x = rand() % 60 * 32;
    banan->y = rand() % 30 * 32 + 64;
    bool Prawda = true;
    int j = 0;
    while (Prawda) {
        j = 0;
        for (int i = 0; i < snake->lenght; i++) {
            if (banan->x == snake->czesci[i].x && banan->y == snake->czesci[i].y) {
                banan->x = rand() % 60 * 32;
                banan->y = rand() % 30 * 32 + 64;
                j++;
            }
        }
        if (j > 0) {
            Prawda = true;
        }
        else {
            Prawda = false;
        }
    }
    banan->Dlugosc = 100;
    banan->alive = true;
}

void Pom(int i, SDL_Renderer* renderer, SDL_Texture* ObrazHead, SDL_Texture* ObrazSrodekPrawa, SDL_Texture* ObrazSrodekLewa, SDL_Texture* ObrazTail, SDL_Rect r, Snake* snake, double kat, double kat1) {
    if (i == 0) {
        SDL_RenderCopyEx(renderer, ObrazHead, NULL, &r, kat, NULL, SDL_FLIP_NONE);
    }
    else if (i == snake->lenght - 1) {
        SDL_RenderCopyEx(renderer, ObrazTail, NULL, &r, kat1, NULL, SDL_FLIP_NONE);
    }
    else if (snake->czesci[i].Strona == 0) {
        SDL_RenderCopyEx(renderer, ObrazSrodekPrawa, NULL, &r, kat, NULL, SDL_FLIP_NONE);
        snake->czesci[i].Strona = 1;
    }
    else {
        SDL_RenderCopyEx(renderer, ObrazSrodekLewa, NULL, &r, kat, NULL, SDL_FLIP_NONE);
        snake->czesci[i].Strona = 0;
    }
}

void TekstuGory(SDL_Renderer* renderer, Snake* snake, SDL_Surface* screen, SDL_Surface* charset, SDL_Texture* scrtex, int StartKlatkowania, char* text) {
    SDL_RenderClear(renderer);
    sprintf(text, "Czas trwania = %d s Punkty = %d. Kliknij ESC aby wyjsc z gry lub kliknij n, aby zaczac nowa gre. Wykonane: 1234ABCDEG", StartKlatkowania, snake->Punkty);
    DrawString(screen, screen->w / 2 - strlen(text) * 8 / 2, 10, text, charset);
    SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
    SDL_RenderCopy(renderer, scrtex, NULL, NULL);
}

void Plansza(SDL_Renderer* renderer, SDL_Texture* ObrazHead, SDL_Texture* ObrazSrodekPrawa, SDL_Texture* ObrazSrodekLewa, SDL_Texture* ObrazTail, SDL_Texture* Obraz1, SDL_Texture* Obraz1Light, Snake* snake, jablko* Jablko, Banan* banan, SDL_Texture* ObrazBanan, SDL_Texture* ObrazBananLight, int StartKlatkowania) {

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, 0, 56, WinHei, 56);
    SDL_RenderDrawLine(renderer, 0, WinWidth - 1, WinHei, WinWidth - 1);
    SDL_RenderDrawLine(renderer, WinHei, 0, WinHei, WinWidth);
    SDL_RenderDrawLine(renderer, 1, 56, 1, WinWidth);
    SDL_RenderDrawLine(renderer, WinHei - 1, 56, WinHei - 1, WinWidth);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    SDL_Rect BananPasek;
    if (banan->alive == true) {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        BananPasek = { WinHei / 2,30,banan->Dlugosc,10 };
        SDL_RenderDrawRect(renderer, &BananPasek);
    }
    double kat, kat1;

    for (int i = 0; i < snake->lenght; i++) {
        SDL_Rect r = { snake->czesci[i].x,snake->czesci[i].y,32,32 };
        if (snake->czesci[i].dir == 0) {
            kat = 0.0;
            kat1 = 180.0;
            Pom(i, renderer, ObrazHead, ObrazSrodekPrawa, ObrazSrodekLewa, ObrazTail, r, snake, kat, kat1);
        }
        else if (snake->czesci[i].dir == 1) {
            kat = 180.0;
            kat1 = 0.0;
            Pom(i, renderer, ObrazHead, ObrazSrodekPrawa, ObrazSrodekLewa, ObrazTail, r, snake, kat, kat1);
        }
        else if (snake->czesci[i].dir == 2) {
            kat = 90.0;
            kat1 = 90.0;
            Pom(i, renderer, ObrazHead, ObrazSrodekPrawa, ObrazSrodekLewa, ObrazTail, r, snake, kat, kat1);
        }
        else if (snake->czesci[i].dir == 3) {
            kat = 270.0;
            kat1 = 270.0;
            Pom(i, renderer, ObrazHead, ObrazSrodekPrawa, ObrazSrodekLewa, ObrazTail, r, snake, kat, kat1);
        }

    }
    SDL_Rect J = { Jablko->x,Jablko->y , 32, 32 };
    static int x = 0;
    if (x % 10 == 0) {
        SDL_RenderCopy(renderer, Obraz1, NULL, &J);
        x++;
    }
    else {
        SDL_RenderCopy(renderer, Obraz1Light, NULL, &J);
        x++;
    }

    SDL_Rect B = { banan->x,banan->y,32,32 };
    if (banan->alive == true) {
        if (banan->Dlugosc % 10 == 0) {
            SDL_RenderCopy(renderer, ObrazBananLight, NULL, &B);
        }
        else {
            SDL_RenderCopy(renderer, ObrazBanan, NULL, &B);
        }
    }

    SDL_RenderPresent(renderer);
}

void petla(Snake* snake) {
    for (int i = snake->lenght; i > 0; i--) {
        if (snake->czesci[i].y > snake->czesci[i - 1].y) {
            snake->czesci[i].dir = 1;
        }
        else if (snake->czesci[i].y < snake->czesci[i - 1].y) {
            snake->czesci[i].dir = 0;
        }
        snake->czesci[i].y = snake->czesci[i - 1].y;
        if (snake->czesci[i].x > snake->czesci[i - 1].x) {
            snake->czesci[i].dir = 3;
        }
        else if (snake->czesci[i].x < snake->czesci[i - 1].x) {
            snake->czesci[i].dir = 2;
        }
        snake->czesci[i].x = snake->czesci[i - 1].x;
    }
}

void initSnake(Snake* snake) {
    snake->Punkty = 0;
    snake->lenght = 3;
    snake->Czas = 0;
    snake->czesci[0].x = 416;
    snake->czesci[0].y = 320;
    snake->czesci[0].dir = 0;
    snake->czesci[0].Strona = 0;
    snake->Przyspieszenie = 1200;
    snake->StanGry = 1;
    for (int i = 1; i < snake->lenght; i++) {
        snake->czesci[i].y = snake->czesci[i - 1].y - 32;
        snake->czesci[i].x = snake->czesci[i - 1].x;
        snake->czesci[i].dir = 0;
        if (snake->czesci[i - 1].Strona == 0) {
            snake->czesci[i].Strona = 1;
        }
        else {
            snake->czesci[i].Strona = 0;
        }
    }
}

void Zjedzone(Snake* snake, jablko* Jablko) {
    if (snake->czesci[0].x == Jablko->x && snake->czesci[0].y == Jablko->y) {
        snake->lenght++;
        snake->Punkty += 10;
        Jabuszko(Jablko, snake);
    }
}

void ZjedzonyBanan(Snake* snake, Banan* banan) {
    if (snake->czesci[0].x == banan->x && snake->czesci[0].y == banan->y) {
        int x = rand() % 2 + 1;
        if (x == 1 && snake->lenght > 2) {
            snake->lenght -= 2;
        }
        else if (x == 2) {
            snake->Przyspieszenie += 100;
        }
        banan->alive = false;
    }
}

int Kraksa(Snake* snake, int dir, jablko* Jablko, Banan* banan) {
    SDL_Event event1;
    for (int i = 1; i < snake->lenght; i++) {
        if (snake->czesci[0].x == snake->czesci[i].x && snake->czesci[0].y == snake->czesci[i].y) {
            while (true) {
                while (SDL_PollEvent(&event1)) {
                    dir = KliknieciaGracza2(event1, dir, snake, Jablko, banan);
                }
                if (dir == 4 or dir == 5) {
                    break;
                }
            }
            if (dir == 4) {
                return 4;
            }
            else if (dir == 5) {
                return 1;
            }
        }
    }
    return 0;
}

void FStanGry(Snake* snake, jablko* Jablko, Banan* banan) {
    switch (snake->StanGry) {
        //gora
    case 0:
        petla(snake);
        if (snake->czesci[0].y <= 64) {
            if (snake->czesci[0].x >= WinHei - 64) {
                snake->StanGry = 3;
                snake->czesci[0].x -= 32;
            }
            else {
                snake->StanGry = 2;
                snake->czesci[0].x += 32;
            }
        }
        else {
            snake->czesci[0].y -= 32;
        }
        Zjedzone(snake, Jablko);
        ZjedzonyBanan(snake, banan);
        break;
        //dol
    case 1:
        petla(snake);
        if (snake->czesci[0].y >= WinWidth - 32) {
            if (snake->czesci[0].x == 0) {
                snake->StanGry = 2;
                snake->czesci[0].x += 32;
            }
            else {
                snake->StanGry = 3;
                snake->czesci[0].x -= 32;
            }
        }
        else {
            snake->czesci[0].y += 32;
        }
        Zjedzone(snake, Jablko);
        ZjedzonyBanan(snake, banan);
        break;
        //prawo
    case 2:
        petla(snake);

        if (snake->czesci[0].x >= WinHei - 32) {
            if (snake->czesci[0].y >= WinWidth - 32) {
                snake->StanGry = 0;
                snake->czesci[0].y -= 32;
            }
            else {
                snake->StanGry = 1;
                snake->czesci[0].y += 32;
            }
        }
        else {
            snake->czesci[0].x += 32;
        }
        Zjedzone(snake, Jablko);
        ZjedzonyBanan(snake, banan);
        break;
        //lewo
    case 3:
        petla(snake);
        if (snake->czesci[0].x <= 0) {
            if (snake->czesci[0].y == 64) {
                snake->StanGry = 1;
                snake->czesci[0].y += 32;
            }
            else {
                snake->StanGry = 0;
                snake->czesci[0].y -= 32;
            }
        }
        else {
            snake->czesci[0].x -= 32;
        }
        Zjedzone(snake, Jablko);
        ZjedzonyBanan(snake, banan);
        break;
    case 4:
        break;
    case 5:
        break;
    }
}

int main(int argc, char* argv[]) {

    if (WinHei != 1920 || WinWidth != 1080) {
        printf("Zle wymiary mapy");
        return 0;
    }

    srand(time(NULL));
    Snake* snake = new Snake;
    snake->czesci = new Czesci[1000];
    initSnake(snake);

    SDL_Event event;
    SDL_Init(SDL_INIT_EVERYTHING);
    SDL_ShowCursor(SDL_DISABLE);

    SDL_Window* window = SDL_CreateWindow("Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WinHei, WinWidth, false);
    if (!window) {
        printf("Nie wygenerowano okna!");
        return 1;
    }
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        printf("Nie wygenerowano renderera!");
        return 1;
    }

    SDL_Surface* screen, * charset;
    screen = SDL_CreateRGBSurface(0, WinHei, WinWidth, 32,
        0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

    SDL_Texture* scrtex;

    scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WinHei, WinWidth);

    charset = SDL_LoadBMP("./assets/cs8x8.bmp");

    char text[128];

    bool IsRunning = true;

    jablko* Jablko = new jablko;
    Jabuszko(Jablko, snake);

    Banan* banan = new Banan;
    banan->alive = false;

    int FPS = 20;

    //m tutaj

    while (IsRunning) {
        int Klatki = snake->Przyspieszenie / FPS;
        Uint32 StartKlatkowania;
        int KoniecKlatkowania;

        // Bonus

        int Zmienna = rand() % 10000 + 1;
        if (Zmienna > 9900 && banan->alive == false) {
            Banan1(banan, snake);
        }
        if (banan->alive == true) {
            banan->Dlugosc--;
            if (banan->Dlugosc <= 0) {
                delete banan;
                banan = new Banan;
                banan->alive = false;
            }
        }

        StartKlatkowania = SDL_GetTicks();
        while (SDL_PollEvent(&event)) {
            snake->StanGry = KliknieciaGracza(event, snake->StanGry, snake, Jablko, banan);
        }

        FStanGry(snake, Jablko, banan);

        if (snake->StanGry == 4) {
            break;
        }
        else if (snake->StanGry == 5) {
            delete[] snake->czesci;
            delete snake;
            snake = new Snake;
            snake->czesci = new Czesci[1000];
            initSnake(snake);
            StartKlatkowania = SDL_GetTicks();
        }
        else {
            snake->czesci[0].dir = snake->StanGry;
        }

        //Kiedy waz wiedzie w siebie 

        int pomoc;
        pomoc = Kraksa(snake, snake->StanGry, Jablko, banan);
        switch (pomoc) {
        case 0: break;
        case 1:
            delete[] snake->czesci;
            delete snake;
            snake = new Snake;
            snake->czesci = new Czesci[1000];
            initSnake(snake);
            snake->StanGry = 1;
            break;
        case 4: IsRunning = false;
            break;
        }

        //tekstury, render gry

        SDL_Texture* Obraz1 = Obrazek1(renderer, SJablko);
        SDL_Texture* Obraz1Light = Obrazek1(renderer, SJablkoLight);
        SDL_Texture* ObrazHead = Obrazek1(renderer, SSnakeHead);
        SDL_Texture* ObrazSrodekPrawa = Obrazek1(renderer, SSnakeSrodekPrawa);
        SDL_Texture* ObrazSrodekLewa = Obrazek1(renderer, SSnakeSrodekLewa);
        SDL_Texture* ObrazTail = Obrazek1(renderer, SSnakeTail);
        SDL_Texture* ObrazBanan = Obrazek1(renderer, SBanan);
        SDL_Texture* ObrazBananLight = Obrazek1(renderer, SBananLight);

        KoniecKlatkowania = SDL_GetTicks() - StartKlatkowania;

        int pom2 = floor(StartKlatkowania * 0.001);
        snake->Czas = pom2;
        if (snake->Przyspieszenie > 700) {
            snake->Przyspieszenie--;
        }
        if (Klatki > KoniecKlatkowania) {
            SDL_Delay(Klatki - KoniecKlatkowania);
        }
        TekstuGory(renderer, snake, screen, charset, scrtex, pom2, text);
        Plansza(renderer, ObrazHead, ObrazSrodekPrawa, ObrazSrodekLewa, ObrazTail, Obraz1, Obraz1Light, snake, Jablko, banan, ObrazBananLight, ObrazBanan, pom2);
    }

    delete[] snake->czesci;
    delete snake;
    delete Jablko;
    delete banan;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}