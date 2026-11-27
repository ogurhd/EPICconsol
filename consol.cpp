#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

// Размеры игрового поля
const int WIDTH = 40;
const int HEIGHT = 20;

// Направления движения
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

// Координаты змейки и еды
struct Point {
    int x, y;
};

std::vector<Point> snake;
Point fruit;
int score;
bool gameOver;

// Кроссплатформенная функция проверки нажатия клавиши
#ifndef _WIN32
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ~ICANON");
    return buf;
}
#endif

// Инициализация игры
void Setup() {
    gameOver = false;
    dir = RIGHT;
    score = 0;
    
    snake.clear();
    // Начальная длина змейки — 3 блока
    snake.push_back({WIDTH / 2, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 1, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 2, HEIGHT / 2});

    // Спавн первой еды
    std::srand(std::time(nullptr));
    fruit.x = std::rand() % (WIDTH - 2) + 1;
    fruit.y = std::rand() % (HEIGHT - 2) + 1;
}

// Отрисовка игрового поля
void Draw() {
    // Перенос курсора в начало консоли (убирает мерцание экрана)
#ifdef _WIN32
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    std::cout << "\033[H";
#endif

    // Буфер строки для быстрой отрисовки
    for (int i = 0; i < WIDTH + 2; i++) std::cout << "#";
    std::cout << "\n";

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0) std::cout << "#"; // Левая граница

            bool isPrinted = false;

            // Проверка на голову и тело змейки
            if (snake[0].x == x && snake[0].y == y) {
                std::cout << "O"; // Голова змейки
                isPrinted = true;
            } else {
                for (size_t i = 1; i < snake.size(); i++) {
                    if (snake[i].x == x && snake[i].y == y) {
                        std::cout << "o"; // Тело змейки
                        isPrinted = true;
                        break;
                    }
                }
            }

            // Проверка на еду
            if (!isPrinted) {
                if (fruit.x == x && fruit.y == y) {
                    std::cout << "*"; // Еда
                } else {
                    std::cout << " "; // Пустое пространство
                }
            }

            if (x == WIDTH - 1) std::cout << "#"; // Правая граница
        }
        std::cout << "\n";
    }

    for (int i = 0; i < WIDTH + 2; i++) std::cout << "#";
    std::cout << "\n";

    std::cout << "Score: " << score << "\tControls: W/A/S/D, X to exit\n";
}

// Обработка ввода с клавиатуры
void Input() {
    if (kbhit()) {
        char ch = getch();
        switch (ch) {
            case 'a': case 'A':
                if (dir != RIGHT) dir = LEFT;
                break;
            case 'd': case 'D':
                if (dir != LEFT) dir = RIGHT;
                break;
            case 'w': case 'W':
                if (dir != DOWN) dir = UP;
                break;
            case 's': case 'S':
                if (dir != UP) dir = DOWN;
                break;
            case 'x': case 'X':
                gameOver = true;
                break;
        }
    }
}

// Игровая логика
void Logic() {
    // Перемещение тела змейки
    Point prevCoord = snake[0];
    Point prev2Coord;
    snake[0].x += (dir == RIGHT ? 1 : (dir == LEFT ? -1 : 0));
    snake[0].y += (dir == DOWN ? 1 : (dir == UP ? -1 : 0));

    for (size_t i = 1; i < snake.size(); i++) {
        prev2Coord = snake[i];
        snake[i] = prevCoord;
        prevCoord = prev2Coord;
    }

    // Столкновение со стенами (смерть)
    if (snake[0].x < 0 || snake[0].x >= WIDTH || snake[0].y < 0 || snake[0].y >= HEIGHT) {
        gameOver = true;
    }

    // Столкновение с собственным хвостом
    for (size_t i = 1; i < snake.size(); i++) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            gameOver = true;
        }
    }

    // Поедание еды
    if (snake[0].x == fruit.x && snake[0].y == fruit.y) {
        score += 50; //Был изменён счёт
        // Добавление нового сегмента змейке
        snake.push_back(snake.back());
        // Спавн новой еды
        fruit.x = std::rand() % (WIDTH - 2) + 1;
        fruit.y = std::rand() % (HEIGHT - 2) + 1;
    }
}

int main() {
    // Скрытие курсора в консоли под Windows (опционально)
#ifdef _WIN32
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    std::cout << "\e[?25l"; // Скрыть курсор в Linux/macOS
#endif

    Setup();

    while (!gameOver) {
        Draw();
        Input();
        Logic();
        
        // Задержка кадра (скорость игры), в миллисекундах
#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif
    }

    // Возврат курсора обратно при выходе
#ifdef _WIN32
    info.bVisible = TRUE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    std::cout << "\e[?25h";
#endif

    std::cout << "\nGame Over! Final Score: " << score << "\n";
    return 0;
}