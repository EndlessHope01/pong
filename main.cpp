#include <vector>
#include <string>
#include "raylib.h"
#include <fstream>
using namespace std;


struct Ball{
    float x, y;
    float speedX, speedY;
    int size;
 };


 struct Paddle{
    float y;
    float speed;
    int width, height;
 };


 struct Score{
    int score1;
    int score2;
 };


class Game{
    public:
        Score score;
        int winScore;
        bool isOver;
        int state = 0;

        void checkWin(){
            if (score.score1 >= winScore || score.score2 >= winScore) isOver = true;
        };
};


 void updateBall(Ball* ball){
    ball->x += ball->speedX;
    ball->y += ball->speedY;

    if (ball->y <= 0 || ball->y >= 590){
            ball->speedY *= -1;
        }
 };


 void updatePaddle(Paddle* paddle, int keyUp, int keyDown){
    if(IsKeyDown(keyUp)) paddle->y -= paddle->speed;
    if(IsKeyDown(keyDown)) paddle->y += paddle->speed;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > 500) paddle->y = 500;
 };


 void checkCollisions(Ball* ball, Paddle* paddle1, Paddle* paddle2){
    if(ball->x <= 35 && ball->y >= paddle1->y && ball->y <= paddle1->y + paddle1->height){
        ball->speedX *= -1;
    };
    
    if(ball->x >= 765 && ball->y >= paddle2->y && ball->y <= paddle2->y + paddle2->height){
        ball->speedX *= -1;
    };
 };


 void checkScore(Ball* ball, Score* score, vector<string>& history, string p1name, string p2name){
    if(ball->x > 790){
        score->score1++;
        history.push_back(p1name + " scored!");
        ball->x = 400;
        ball->y = 300;
    };

    if(ball->x < 0){
        score->score2++;
        history.push_back(p2name + " scored!");
        ball->x = 400;
        ball->y = 300;
    };
 };


void saveHistory(vector<string>& history){
    ofstream file("scores.txt");
    for(int i = 0; i<(int)history.size(); i++){
        file << history[i] << "\n";
    }
    file.close();
};

int main() {
    InitWindow(800, 600, "Pong");
    SetTargetFPS(60);

    string p1name;
    string p2name;

    Paddle paddle1, paddle2;
    paddle1.y = 250;
    paddle1.speed = 5;
    paddle1.width = 15;
    paddle1.height = 100;
    paddle2.y = 250;
    paddle2.speed = 5;
    paddle2.width = 15; 
    paddle2.height = 100;

    Ball ball;
    ball.x = 400; 
    ball.y = 300;
    ball.speedX = 4; 
    ball.speedY = 4;
    ball.size = 10;

    Game game;
    game.winScore = 5;
    game.score.score1 = 0;
    game.score.score2 = 0;
    game.isOver = false;
    
    vector<string> scoreHistory;

    while (!WindowShouldClose()) {

        //THE MAGIC WOOOW

        if(!game.isOver){
            if(game.state == 0){
                int key = GetCharPressed();
                if(key >= 32 && key <= 125){
                    p1name += (char)key;
                };
                if(IsKeyPressed(KEY_BACKSPACE) && p1name.size()>0){
                    p1name.pop_back();
                };
                if(IsKeyPressed(KEY_ENTER) && p1name.size()>0){
                    game.state = 1;
                };
            }
            else if(game.state ==1){
                int key = GetCharPressed();
                if(key >= 32 && key <= 125){
                    p2name += (char)key;
                };
                if(IsKeyPressed(KEY_BACKSPACE) && p2name.size()>0){
                    p2name.pop_back();
                };
                if(IsKeyPressed(KEY_ENTER) && p2name.size()>0){
                    game.state = 2;
                };
            }
            else if(game.state == 2){
                updateBall(&ball);
                updatePaddle(&paddle1, KEY_W, KEY_S);
                updatePaddle(&paddle2, KEY_UP, KEY_DOWN);
                checkCollisions(&ball, &paddle1, &paddle2);
                checkScore(&ball, &game.score, scoreHistory, p1name, p2name);
                game.checkWin();
            };
            
            if(game.isOver) saveHistory(scoreHistory);
        };

        
        BeginDrawing();
        ClearBackground(BLACK);
        
        if(game.state == 0){
            DrawText("Enter Player 1 name:", 220, 250, 30, WHITE);
            DrawText(p1name.c_str(), 220, 300, 30, YELLOW);
            DrawText("Press ENTER to confirm", 220, 350, 20, GRAY);
        }
        else if(game.state == 1){
            DrawText("Enter Player 2 name:", 220, 250, 30, WHITE);
            DrawText(p2name.c_str(), 220, 300, 30, YELLOW);
            DrawText("Press ENTER to confirm", 220, 350, 20, GRAY);
        }
        else if(game.state == 2){
            DrawRectangle(20, paddle1.y, paddle1.width, paddle1.height, WHITE);
        
            DrawRectangle(765, paddle2.y, paddle2.width, paddle2.height, WHITE);

            DrawRectangle(ball.x, ball.y, ball.size, ball.size, WHITE);

            DrawLine(400, 0, 400, 600, GRAY);
            DrawText(TextFormat("%d", game.score.score1), 180, 20, 40, WHITE);
            DrawText(TextFormat("%d", game.score.score2), 580, 20, 40, WHITE);

            if(game.isOver){
                if(game.score.score1 >= game.winScore) DrawText((p1name + " wins!").c_str(), 250,250,40, GREEN);
                else DrawText((p2name + " wins!").c_str(),250,250,40,BLUE);
            };

            for(int i = 0; i < (int)scoreHistory.size(); i++){
                DrawText(scoreHistory[i].c_str(), 10, 60 + (i * 20), 15, GRAY);
            }   
        }
        
        EndDrawing();
    }
    CloseWindow();
    return 0;
}