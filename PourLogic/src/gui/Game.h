#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <vector>
#include "Ui.h"
#include "../logic/GameSession.h"

//the game window: screens, clicks and animation. the rules are in GameSession
class Game{
    public:
    Game();
    void run();

    private:
    enum class Screen{ MainMenu, LevelSelect, HowToPlay, Playing };
    enum class Overlay{ None, Paused, Solved };

    //window has to be made before ui
    sf::RenderWindow window;
    Ui ui;
    GameSession session;
    sf::Clock frameClock;

    //screens
    Screen screen = Screen::MainMenu;
    //where Back goes from how to play
    Screen howToPlayReturn = Screen::MainMenu;
    Overlay overlay = Overlay::None;

    //view only (not game rules)
    //selected tube, -1 = none
    int selected = -1;
    //how high each tube is lifted (animated)
    std::vector<float> lift;
    int shakeTube = -1;
    sf::Clock shakeClock;
    std::string status;
    sf::Color statusColor;
    //shows "Solving..." for one frame before solving
    bool solvePending = false;
    bool autoPlay = false;
    sf::Clock autoClock;

    //music and sound effects (based on DCurro's SFML answer on Stack Overflow)
    sf::Music music;
    sf::SoundBuffer selectBuffer;
    sf::SoundBuffer pourBuffer;
    sf::SoundBuffer invalidBuffer;
    sf::SoundBuffer winBuffer;
    //SFML 3: a sound needs its buffer when it's made, so the buffers come first
    sf::Sound selectSound{selectBuffer};
    sf::Sound pourSound{pourBuffer};
    sf::Sound invalidSound{invalidBuffer};
    sf::Sound winSound{winBuffer};

    //actions
    void loadSounds();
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

    //frame
    void handleEvents();
    void update(float dt);
    void draw();

    //screens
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
