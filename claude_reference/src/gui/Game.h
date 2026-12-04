#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Ui.h"
#include "../logic/GameSession.h"

//The window: screens, clicks, and animation.
//The rules live in GameSession; drawing helpers live in Ui.
class Game{
    public:
    Game();
    void run();

    private:
    enum class Screen{ MainMenu, LevelSelect, HowToPlay, Playing };
    enum class Overlay{ None, Paused, Solved };

    //order matters: window must exist before ui (ui draws into it)
    sf::RenderWindow window;
    Ui ui;
    GameSession session;
    sf::Clock frameClock;

    //--- which screen we're on ---
    Screen screen = Screen::MainMenu;
    Screen howToPlayReturn = Screen::MainMenu;   //where "Back" goes from How to Play
    Overlay overlay = Overlay::None;

    //--- view-only state (not part of the game rules) ---
    int selected = -1;               //selected tube index, -1 = none
    std::vector<float> lift;         //how high each tube is lifted (animated)
    int shakeTube = -1;              //tube shaking red after an invalid move
    sf::Clock shakeClock;
    std::string status;
    sf::Color statusColor;
    bool solvePending = false;       //show "Solving..." for one frame, then solve
    bool autoPlay = false;
    sf::Clock autoClock;

    //--- actions ---
    void startLevel(int index);
    void continueGame();
    void restartLevel();
    void resetView();
    void clickTube(int index);
    void undo();
    void toggleSolve();
    void runSolver();
    void playStepsUpTo(int step);
    void afterPour(int from, int to, char color);
    void pause();
    void setStatus(const std::string& text, sf::Color color);
    void showInvalid(const std::string& message, int tube);

    //--- frame ---
    void handleEvents();
    void update(float dt);
    void draw();

    //--- screens ---
    void drawMainMenu();
    void drawLevelSelect();
    void drawHowToPlay();
    void drawPlaying();
    void drawHud();
    void drawBoard(float regionLeft, float regionWidth);
    void drawStatusBar();
    void drawSolutionPanel();
    void drawPauseMenu();
    void drawSolvedPopup();
};
