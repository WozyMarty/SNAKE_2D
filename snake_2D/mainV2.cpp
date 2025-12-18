#include <SFML/Graphics.hpp>
#include <time.h>

using namespace sf;

int N=30,M=20;
int size = 16;

int hudHeight = 40;        // altura da barra superior
int w = size*N;
int h = size*M + hudHeight;

int dir , num=4;

int score = 0;

bool gameOver = false;

struct Snake
{
	int x,y;
}s[100];

struct Fruit
{
	int x,y;
}f;

void Tick()
{
	for (int i = num; i>0; i--)
	{
		s[i].x = s[i-1].x;
		s[i].y = s[i-1].y;
	}
	if (dir == 0) s[0].y +=1;
	if (dir == 1) s[0].x -=1;
	if (dir == 2) s[0].x +=1;
	if (dir == 3) s[0].y -=1;

	if ((s[0].x == f.x) && (s[0].y == f.y))
	{
		num++;
		score++;
		f.x = rand() % N;
		f.y = rand() % M;
	}
	if (s[0].x > N) s[0].x = 0; if(s[0].x < 0) s[0].x = N;
	if (s[0].y > M) s[0].y = 0; if(s[0].y < 0) s[0].y = M;
	
	for(int i=1; i<num; i++)
	{
		if(s[0].x == s[i].x && s[0].y == s[i].y)
		{
			gameOver = true;  
		}
	}

	

}

int main ()
{
	srand(time(0));
	RenderWindow window(VideoMode(w,h), "Snake Game");
	Texture t1,t2;

	t1.loadFromFile("images/white.png");
	t2.loadFromFile("images/red.png");
	Sprite sprite1(t1);
	Sprite sprite2(t2);
	
		
	Texture tFruit;
	tFruit.loadFromFile("images/maca.png");
	Sprite fruitSprite(tFruit);

	
		// --- HUD BAR ---
	RectangleShape hudBar;
	hudBar.setSize(Vector2f(w, hudHeight));
	hudBar.setFillColor(Color(200, 200, 200));  // cinza claro
	hudBar.setPosition(0, 0);
	
		// --- SCORE TEXT ---
	Font font;
	font.loadFromFile("fonts/arial.ttf");  // coloque um .ttf na pasta do jogo

	Text scoreText;
	scoreText.setFont(font);
	scoreText.setCharacterSize(20);
	scoreText.setFillColor(Color::Black);
	scoreText.setPosition(5, 5);
	
		// --- GAME OVER TEXT ---
	Text gameOverText;
	gameOverText.setFont(font);
	gameOverText.setCharacterSize(40);
	gameOverText.setFillColor(Color::Red);
	gameOverText.setString("GAME OVER");
	gameOverText.setPosition(w/2 - 120, h/2 - 100);

	Text restartText;
	restartText.setFont(font);
	restartText.setCharacterSize(20);
	restartText.setFillColor(Color::White);
	restartText.setString("Press SPACE to Play Again\nPress ESC to Exit");
	restartText.setPosition(w/2 - 150, h/2);



	Clock clock;
	float timer=0 , delay=0.1;
	f.x=10;
	f.y=10;
	while(window.isOpen())
	{
		float time = clock.getElapsedTime().asSeconds();
		clock.restart();
		timer +=time;
		
		Event e;
		while(window.pollEvent(e))
		{
			if(e.type == Event::Closed)
				window.close();
		}
		
		if (gameOver)
{
		window.clear(Color::Black);

		window.draw(gameOverText);

		// Mostra o score final
		Text finalScore;
		finalScore.setFont(font);
		finalScore.setCharacterSize(25);
		finalScore.setFillColor(Color::Yellow);
		finalScore.setString("Final Score: " + std::to_string(score));
		finalScore.setPosition(w/2 - 120, h/2 - 40);
		window.draw(finalScore);

		window.draw(restartText);

		window.display();

		if (Keyboard::isKeyPressed(Keyboard::Space))
		{
			// reiniciar jogo
			num = 4;
			score = 0;
			dir = 0;
			s[0].x = N/2;
			s[0].y = M/2;
			gameOver = false;
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape))
			window.close();

		continue; // pula o resto do loop
	}

		
		if(Keyboard::isKeyPressed(Keyboard::Left)) dir = 1;
		if(Keyboard::isKeyPressed(Keyboard::Right)) dir = 2;
		if(Keyboard::isKeyPressed(Keyboard::Up)) dir = 3;
		if(Keyboard::isKeyPressed(Keyboard::Down)) dir = 0;

		if(timer > delay) {
			timer=0;
			Tick();
		}
		
		scoreText.setString("Score: " + std::to_string(num - 4));

		window.clear();
		
		window.draw(hudBar);
		window.draw(scoreText);
		
		for (int i=0; i<N; i++)
		for (int j=0; j<M; j++)
		{ sprite1.setPosition(i*size, j*size + hudHeight); window.draw(sprite1); }
	
		for (int i=0; i<num; i++)
		{ sprite2.setPosition(s[i].x*size, s[i].y*size + hudHeight); window.draw(sprite2); }
	
		fruitSprite.setPosition(f.x*size, f.y*size + hudHeight); window.draw(fruitSprite);
		
		window.display();
		
		delay = 0.1f - (num * 0.002f);
		if (delay < 0.03f) delay = 0.03f;

	}
	return 0;
}	