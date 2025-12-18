#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>

using namespace sf;

int N = 30, M = 20;
int size = 16;

int hudHeight = 40;        
int w = size * N;
int h = size * M + hudHeight;

int dir = 0, num = 4;
int score = 0;

bool gameOver = false;
int gameMode = 0;     // 0 = normal, 1 = sem paredes, 2 = hardcore

struct Snake { int x, y; } s[100];
struct Fruit { int x, y; } f;
struct Obstacle { int x, y; } obstacles[5];

// ----------------------------------------------------------
// FUNÇÃO PRINCIPAL DO JOGO
// ----------------------------------------------------------
void Tick()
{
    if (gameOver) return;

    // Move corpo da cobra
    for (int i = num; i > 0; i--)
    {
        s[i].x = s[i - 1].x;
        s[i].y = s[i - 1].y;
    }

    // Move cabeça
    if (dir == 0) s[0].y += 1;
    if (dir == 1) s[0].x -= 1;
    if (dir == 2) s[0].x += 1;
    if (dir == 3) s[0].y -= 1;

    // --- MODO SEM PAREDES ---
    if (gameMode == 1)
    {
        if (s[0].x >= N) s[0].x = 0;
        if (s[0].x < 0)  s[0].x = N - 1;
        if (s[0].y >= M) s[0].y = 0;
        if (s[0].y < 0)  s[0].y = M - 1;
    }

    // --- MODO NORMAL & HARDCORE: bater parede = morte ---
    else
    {
        if (s[0].x >= N || s[0].x < 0 || s[0].y >= M || s[0].y < 0)
        {
            gameOver = true;
            return;
        }
    }

    // Comer fruta
    if (s[0].x == f.x && s[0].y == f.y)
    {
        num++;
        score++;
        f.x = rand() % N;
        f.y = rand() % M;
    }

    // Colisão com o próprio corpo
    for (int i = 1; i < num; i++)
    {
        if (s[0].x == s[i].x && s[0].y == s[i].y)
        {
            gameOver = true;
        }
    }

    // Colisão com obstáculos
    for (int i = 0; i < 5; i++)
    {
        if (s[0].x == obstacles[i].x && s[0].y == obstacles[i].y)
        {
            gameOver = true;
        }
    }
}

// ----------------------------------------------------------
// MAIN
// ----------------------------------------------------------
int main()
{
    srand(time(0));
    RenderWindow window(VideoMode(w, h), "Snake Game");

    // SPRITES
    Texture t1, t2, tFruit, tObstacle;
    t1.loadFromFile("images/white.png");
    t2.loadFromFile("images/red.png");
    tFruit.loadFromFile("images/maca.png");
    tObstacle.loadFromFile("images/obstaculo.png");

    Sprite sprite1(t1);
    Sprite sprite2(t2);
    Sprite fruitSprite(tFruit);
    Sprite spriteObstacle(tObstacle);

    // FONTES
    Font font;
    font.loadFromFile("fonts/edosz.ttf");

    // TEXTOS
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(Color::Black);
    scoreText.setPosition(5, 5);

    Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(40);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setString("GAME OVER");
    gameOverText.setPosition(w / 2 - 120, h / 2 - 100);

    Text restartText;
    restartText.setFont(font);
    restartText.setCharacterSize(20);
    restartText.setFillColor(Color::White);
    restartText.setString("SPACE = Restart     ESC = Exit");
    restartText.setPosition(w / 2 - 150, h / 2 + 20);

    Text modeText;
    modeText.setFont(font);
    modeText.setCharacterSize(22);
    modeText.setFillColor(Color::Yellow);
    modeText.setString(
        "SELECT GAME MODE:\n\n"
        "1 - NORMAL\n"
        "2 - SEM PAREDES\n"
        "3 - HARDCORE\n\n"
        "Press ENTER to start"
    );
    modeText.setPosition(w/2 - 150, h/2 - 120);

    // SONS
    SoundBuffer eatBuf, deathBuf, menuBuf;
    eatBuf.loadFromFile("sounds/eat.wav");
    deathBuf.loadFromFile("sounds/death.wav");
    menuBuf.loadFromFile("sounds/menu.wav");

    Sound sndEat(eatBuf);
    Sound sndDeath(deathBuf);
    Sound sndMenu(menuBuf);

    sndMenu.play();

    // HUD
    RectangleShape hudBar;
    hudBar.setSize(Vector2f(w, hudHeight));
    hudBar.setFillColor(Color(200, 200, 200));
    hudBar.setPosition(0, 0);

    // -----------------------------------------
    // TELA DE SELEÇÃO DE MODO
    // -----------------------------------------
    bool selectingMode = true;

    while (selectingMode)
    {
        window.clear(Color::Black);
        window.draw(modeText);
        window.display();

        if (Keyboard::isKeyPressed(Keyboard::Num1)) gameMode = 0;
        if (Keyboard::isKeyPressed(Keyboard::Num2)) gameMode = 1;
        if (Keyboard::isKeyPressed(Keyboard::Num3)) gameMode = 2;

        if (Keyboard::isKeyPressed(Keyboard::Enter))
            selectingMode = false;
    }

    // Inicializa posições
    s[0].x = N / 2;
    s[0].y = M / 2;

    f.x = rand() % N;
    f.y = rand() % M;

    for (int i = 0; i < 5; i++)
    {
        obstacles[i].x = rand() % N;
        obstacles[i].y = rand() % M;
    }

    Clock clock;
    float timer = 0, delay = 0.12;

    // ----------------------------------------------------------
    // LOOP PRINCIPAL
    // ----------------------------------------------------------
    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();
        }

        // GAME OVER SCREEN
        if (gameOver)
        {
            sndDeath.play();

            window.clear(Color::Black);
            window.draw(gameOverText);

            Text finalScore;
            finalScore.setFont(font);
            finalScore.setCharacterSize(25);
            finalScore.setFillColor(Color::Yellow);
            finalScore.setString("Final Score: " + std::to_string(score));
            finalScore.setPosition(w / 2 - 120, h / 2 - 40);
            window.draw(finalScore);

            window.draw(restartText);
            window.display();

            // restart
            if (Keyboard::isKeyPressed(Keyboard::Space))
            {
                num = 4;
                score = 0;
                dir = 0;
                gameOver = false;

                s[0].x = N / 2;
                s[0].y = M / 2;

                f.x = rand() % N;
                f.y = rand() % M;

                for (int i = 0; i < 5; i++)
                {
                    obstacles[i].x = rand() % N;
                    obstacles[i].y = rand() % M;
                }
            }

            if (Keyboard::isKeyPressed(Keyboard::Escape))
                window.close();

            continue;
        }

        // CONTROLES
        if (Keyboard::isKeyPressed(Keyboard::Left)) dir = 1;
        if (Keyboard::isKeyPressed(Keyboard::Right)) dir = 2;
        if (Keyboard::isKeyPressed(Keyboard::Up)) dir = 3;
        if (Keyboard::isKeyPressed(Keyboard::Down)) dir = 0;

        // AÇÃO DO JOGO
        if (timer > delay)
        {
            timer = 0;

            int prevScore = score;
            Tick();

            if (score > prevScore)
                sndEat.play();
        }

        scoreText.setString("Score: " + std::to_string(score));

        // DESENHO
        window.clear();
        window.draw(hudBar);
        window.draw(scoreText);

        // MAPA
        for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
        {
            sprite1.setPosition(i * size, j * size + hudHeight);
            window.draw(sprite1);
        }

        // Obstáculos
        for (int i = 0; i < 5; i++)
        {
            spriteObstacle.setPosition(obstacles[i].x * size, obstacles[i].y * size + hudHeight);
            window.draw(spriteObstacle);
        }

        // Cobra
        for (int i = 0; i < num; i++)
        {
            sprite2.setPosition(s[i].x * size, s[i].y * size + hudHeight);
            window.draw(sprite2);
        }

        // Fruta
        fruitSprite.setPosition(f.x * size, f.y * size + hudHeight);
        window.draw(fruitSprite);

        window.display();

        // Velocidade aumenta com o tamanho
        delay = 0.12f - (num * 0.002f);
        if (delay < 0.03f) delay = 0.03f;
    }

    return 0;
}
