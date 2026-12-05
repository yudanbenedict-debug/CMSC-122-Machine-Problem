#include "Game.h"
#include "../logic/Levels.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>

using Font = Ui::Font;
using Align = Ui::Align;

//================= constants =================

namespace{
    constexpr unsigned int WINDOW_WIDTH = 960;
    constexpr unsigned int WINDOW_HEIGHT = 640;
    constexpr float HUD_HEIGHT = 64.f;
    //top of the status bar
    constexpr float STATUS_Y = 572.f;
    constexpr float PANEL_WIDTH = 230.f;
    //solution panel
    constexpr float LIFT_HEIGHT = 26.f;
    //how far a selected tube rises
    constexpr float SHAKE_TIME = 0.45f;
    //seconds/duration a tube shakes on an invalid move
    constexpr float AUTOPLAY_DELAY = 0.6f;
    //seconds between auto-play steps

    sf::Color liquidColor(char color){
        //easier to manage instead of having to repeatedly define it later on.
        switch(color){
            case 'r': return sf::Color(224, 75, 75);
            case 'g': return sf::Color(63, 174, 90);
            case 'b': return sf::Color(41, 128, 185);
            case 'y': return sf::Color(242, 201, 76);
            case 'p': return sf::Color(142, 68, 173);
            case 'o': return sf::Color(240, 140, 50);
            default:  return sf::Color::Black;
        }
    }

    std::string toLower(std::string text){
        for(char& c : text){
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        return text;
    }

    std::string tubeName(int index){
        return "Tube " + std::to_string(index + 1);
    }
}
//creates the game window
Game::Game()
: window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Pour Logic", sf::Style::Titlebar | sf::Style::Close),
  ui(window),
  statusColor(Colors::INK)
{
    window.setFramerateLimit(60);
    loadSounds();
}

//loads the music and sound effects (based on DCurro's SFML answer on Stack Overflow).
//a missing file is skipped so the game still runs without it
void Game::loadSounds(){
    if(!music.openFromFile("assets/audio/music.ogg")){
        std::cerr << "could not load music.ogg" << std::endl;
    }
    if(!selectBuffer.loadFromFile("assets/audio/select.wav")){
        std::cerr << "could not load select.wav" << std::endl;
    }
    if(!pourBuffer.loadFromFile("assets/audio/pour.wav")){
        std::cerr << "could not load pour.wav" << std::endl;
    }
    if(!invalidBuffer.loadFromFile("assets/audio/invalid.wav")){
        std::cerr << "could not load invalid.wav" << std::endl;
    }
    if(!winBuffer.loadFromFile("assets/audio/win.wav")){
        std::cerr << "could not load win.wav" << std::endl;
    }
}
//updates the ui every ticks
void Game::run(){
    //background music, loops for the whole game
    music.setLooping(true);
    music.setVolume(40.f);
    music.play();

    while(window.isOpen()){
        float dt = frameClock.restart().asSeconds();
        handleEvents();
        update(dt);
        draw();
        //"Solving..." has now been on screen for one frame, so solve
        if(solvePending){
            runSolver();
        }
    }
}
//handles events 
void Game::handleEvents(){
    std::optional<sf::Vector2f> click;
    while(const std::optional event = window.pollEvent()){
        if(event->is<sf::Event::Closed>()){
            window.close();
        }
        else if(const auto* press = event->getIf<sf::Event::MouseButtonPressed>()){
            if(press->button == sf::Mouse::Button::Left){
                click = window.mapPixelToCoords(press->position);
            }
        }
        else if(const auto* key = event->getIf<sf::Event::KeyPressed>()){
            //Esc opens / closes the pause menu
            if(key->code == sf::Keyboard::Key::Escape && screen == Screen::Playing){
                if(overlay == Overlay::Paused){
                    overlay = Overlay::None;
                }
                else if(overlay == Overlay::None){
                    pause();
                }
            }
        }
    }
    ui.beginFrame(click, window.mapPixelToCoords(sf::Mouse::getPosition(window)));
}

//checks any changes within the screen / basically what ever is in the screen
void Game::update(float dt){
    //slide each tube toward its target height (lifted if selected)
    for(int i = 0; i < (int)lift.size(); i++){
        float target = (i == selected) ? LIFT_HEIGHT : 0.f;
        lift.at(i) += (target - lift.at(i)) * std::min(1.f, dt * 14.f);
    }
    if(shakeTube != -1 && shakeClock.getElapsedTime().asSeconds() > SHAKE_TIME){
        shakeTube = -1;
    }

    //auto play has a delay which was defined earlier in the namespace.
    if(autoPlay && overlay == Overlay::None && session.isShowingSolution()
       && autoClock.getElapsedTime().asSeconds() > AUTOPLAY_DELAY){
        playStepsUpTo(session.getNextStep());
        autoClock.restart();
        if(session.getNextStep() >= (int)session.getSolution().size()){
            autoPlay = false;
        }
    }
}

//draws the panels / screens / frames and plays whatever data update has
void Game::draw(){
    window.clear(Colors::BACKGROUND);
    switch(screen){
        case Screen::MainMenu:
            drawMainMenu();
            break;
        case Screen::LevelSelect:
            drawLevelSelect();
            break;
        case Screen::HowToPlay:
            drawHowToPlay();
            break;
        case Screen::Playing:
            drawPlaying();
            break;
    }
    window.display();
}


void Game::setStatus(const std::string& text, sf::Color color){
    status = text;
    statusColor = color;
}

void Game::showInvalid(const std::string& message, int tube){
    setStatus(message, Colors::INVALID_RED);
    invalidSound.play();
    shakeTube = tube;
    shakeClock.restart();
}

//clears everything that only exists on screen (selection, animation, popups)
void Game::resetView(){
    selected = -1;
    lift.assign(session.getBoard().getNumberOfTubes(), 0.f);
    shakeTube = -1;
    autoPlay = false;
    solvePending = false;
    overlay = Overlay::None;
    screen = Screen::Playing;
}

// Gameplay

void Game::startLevel(int index){
    session.startLevel(index);
    resetView();
    setStatus("Click a tube to pick it up", Colors::INK);
}

void Game::continueGame(){
    if(session.continueSavedGame()){
        resetView();
        setStatus("Welcome back! | Click a tube to pick it up", Colors::INK);
    }
}

void Game::restartLevel(){
    session.restart();
    resetView();
    setStatus("Level restarted | Click a tube to pick it up", Colors::INK);
}

void Game::pause(){
    overlay = Overlay::Paused;
    autoPlay = false;
    selected = -1;
}

void Game::clickTube(int index){
    autoPlay = false;
    const Board& board = session.getBoard();

    //nothing selected yet pick this tube up
    if(selected == -1){
        if(board.getTube(index).isEmpty()){
            showInvalid("Invalid Move: cannot be chosen, Tube is Empty!", index);
            return;
        }
        selected = index;
        selectSound.play();
        setStatus(tubeName(index) + " currently selected | Click a Target Tube.", Colors::INK);
        return;
    }

    //selecting same tube, cancels
    if(selected == index){
        selected = -1;
        setStatus("Selection cancelled | Click a tube to pick it up", Colors::INK);
        return;
    }

    //second tube, (pour to), if possible, won't shake, else it will.
    int from = selected;
    selected = -1;
    char color = board.getTube(from).peek();
    char targetColor = board.getTube(index).peek();

    switch(session.pour(from, index)){
        case PourResult::Ok:
            afterPour(from, index, color);
            break;

        case PourResult::FullTarget:
            showInvalid("Invalid Move: " + tubeName(index) + " is Full!", index);
            break;

        case PourResult::WrongColor:
            showInvalid("Invalid Move: cannot pour " + toLower(colorName(color)) + " onto " + toLower(colorName(targetColor)) + "!", index);
            break;

        default:
            break;
    }
}

//status message (the bar/rectangle under), and a win message appears after winnin.
void Game::afterPour(int from, int to, char color){
    setStatus("Poured from " + tubeName(from) + " -> " + tubeName(to) + " | Color: " + colorName(color), Colors::OK_GREEN);
    pourSound.play();
    if(session.isSolved()){
        winSound.play();
        overlay = Overlay::Solved;
        autoPlay = false;
        selected = -1;
        setStatus("Solved!", Colors::OK_GREEN);
    }
}

//undo 
void Game::undo(){
    selected = -1;
    autoPlay = false;
    Move undone;
    char color;

    if(!session.undo(undone, color)){
        setStatus("Nothing to undo.", Colors::INK);
        return;
    }

    setStatus("Undid the move " + tubeName(undone.from) + " -> " + tubeName(undone.to) + " | Color: " + colorName(color), Colors::INK);
}


void Game::toggleSolve(){
    if(session.isShowingSolution()){
        session.hideSolution();
        autoPlay = false;
        setStatus("Solution hidden | Click a tube to pick it up", Colors::INK);
        return;
    }
    selected = -1;
    solvePending = true;
    setStatus("Solving from the current Board....", Colors::INK);
}

//uses solver

void Game::runSolver(){
    solvePending = false;
    if(!session.findSolution()){
        setStatus("No solution from the current Board. Try Undo or Restart.", Colors::INVALID_RED);
        return;
    }
    setStatus("Solution found! | " + std::to_string(session.getSolution().size()) + " Moves.", Colors::OK_GREEN);
}

//plays solution steps until `step` has been played (used by clicks and auto-play)
void Game::playStepsUpTo(int step){
    selected = -1;
    while(session.isShowingSolution() && session.getNextStep() <= step && overlay == Overlay::None){
        Move move = session.getSolution().at(session.getNextStep());
        char color = session.getBoard().getTube(move.from).peek();
        if(!session.playNextStep()){
            break;
        }
        afterPour(move.from, move.to, color);
    }
}

//screens

void Game::drawMainMenu(){
    float centerX = WINDOW_WIDTH / 2.f;
    ui.text("Pour Logic", Font::Bold, 64, {centerX, 140.f}, Colors::INK, Align::Center);
    ui.text("Sort the colors, one pour at a time.", Font::Italic, 20, {centerX, 200.f},
            Colors::GREY, Align::Center);

    const float width = 260.f;
    const float height = 50.f;
    float x = centerX - width / 2.f;
    float y = 245.f;

    //Continue only shows up when there's an unfinished game saved
    if(session.hasSavedGame()){
        if(ui.button({{x, y}, {width, height}}, "Continue", false, true, 20)){
            continueGame();
            return;
        }
        y += 64.f;
    }
    if(ui.button({{x, y}, {width, height}}, "Play", false, true, 20)){
        startLevel(0);
        return;
    }
    y += 64.f;
    if(ui.button({{x, y}, {width, height}}, "Select Level", false, true, 20)){
        screen = Screen::LevelSelect;
        return;
    }
    y += 64.f;
    if(ui.button({{x, y}, {width, height}}, "How to Play", false, true, 20)){
        howToPlayReturn = Screen::MainMenu;
        screen = Screen::HowToPlay;
        return;
    }
    y += 64.f;
    if(ui.button({{x, y}, {width, height}}, "Quit", false, true, 20)){
        window.close();
    }
}

void Game::drawLevelSelect(){
    float centerX = WINDOW_WIDTH / 2.f;

    ui.text("Select Level", Font::Bold, 40, {centerX, 110.f}, Colors::INK, Align::Center);
    ui.text("Completed levels can be played again.", Font::Italic, 18, {centerX, 160.f}, Colors::GREY, Align::Center);

    int count = session.getLevelCount();
    const float width = 130.f;
    const float height = 100.f;
    const float gap = 24.f;
    float startX = centerX - (count * width + (count - 1) * gap) / 2.f;

    for(int i = 0; i < count; i++){
        bool unlocked = i < session.getUnlockedLevels();
        std::string label = unlocked ? "Level " + std::to_string(i + 1) : "Locked";
        sf::FloatRect box({startX + i * (width + gap), 230.f}, {width, height});
        if(ui.button(box, label, false, unlocked, 20)){
            startLevel(i);
            return;
        }
    }
    if(ui.button({{centerX - 70.f, 470.f}, {140.f, 48.f}}, "Back")){
        screen = Screen::MainMenu;
    }
}

void Game::drawHowToPlay(){
    float centerX = WINDOW_WIDTH / 2.f;
    ui.text("How to Play", Font::Bold, 40, {centerX, 90.f}, Colors::INK, Align::Center);

    const std::vector<std::string> lines = {
        "1. Click a tube to pick it up. Click it again to cancel.",
        "2. Click another tube to pour the top color into it.",
        "3. You can only pour onto the same color, or into an empty tube.",
        "4. You can't pour into a full tube or pick up an empty one.",
        "5. Win by sorting every tube into one color (or leaving it empty).",
        "",
        "Undo - take back your last pour.",
        "Restart - start the level over.",
        "Solve - BFS finds the shortest solution from your current board.",
        "Menu / Esc - pause. Your board is saved after every move.",
    };
    float y = 160.f;
    for(const std::string& line : lines){
        ui.text(line, Font::Regular, 19, {110.f, y}, Colors::INK);
        y += 34.f;
    }
    if(ui.button({{centerX - 70.f, 530.f}, {140.f, 48.f}}, "Back")){
        screen = howToPlayReturn;
    }
}

void Game::drawPlaying(){
    //while a popup is open, everything behind it ignores the mouse
    ui.setBlocked(overlay != Overlay::None);
    drawHud();
    if(screen != Screen::Playing){
        return;
    }
    if(session.isShowingSolution()){
        drawBoard(0.f, WINDOW_WIDTH - PANEL_WIDTH - 30.f);
        drawSolutionPanel();
    }
    else{
        drawBoard(0.f, (float)WINDOW_WIDTH);
    }
    drawStatusBar();
    ui.setBlocked(false);

    if(overlay == Overlay::Paused){
        drawPauseMenu();
    }
    else if(overlay == Overlay::Solved){
        drawSolvedPopup();
    }
}

void Game::drawHud(){
    ui.rect({{0.f, 0.f}, {(float)WINDOW_WIDTH, HUD_HEIGHT}}, Colors::HUD_BACKGROUND);
    ui.rect({{0.f, HUD_HEIGHT}, {(float)WINDOW_WIDTH, 2.f}}, Colors::INK);

    ui.text("Level: " + std::to_string(session.getLevelIndex() + 1), Font::Regular, 20, {28.f, HUD_HEIGHT / 2.f}, Colors::INK);

    ui.text("Moves: " + std::to_string(session.getMoves()), Font::Regular, 20,{150.f, HUD_HEIGHT / 2.f}, Colors::INK);

    //buttons
    const float height = 38.f;
    const float y = (HUD_HEIGHT - height) / 2.f;
    const float right = WINDOW_WIDTH - 24.f;
    sf::FloatRect menuBox({right - 90.f, y}, {90.f, height});
    sf::FloatRect solveBox({menuBox.position.x - 12.f - 90.f, y}, {90.f, height});
    sf::FloatRect restartBox({solveBox.position.x - 12.f - 100.f, y}, {100.f, height});
    sf::FloatRect undoBox({restartBox.position.x - 28.f - 90.f, y}, {90.f, height});

    if(ui.button(undoBox, "Undo", false, true, 16)){
        undo();
    }
    if(ui.button(restartBox, "Restart", false, true, 16)){
        restartLevel();
    }
    if(ui.button(solveBox, "Solve", session.isShowingSolution() || solvePending, true, 16)){
        toggleSolve();
    }
    if(ui.button(menuBox, "Menu", false, true, 16)){
        pause();
    }
}

void Game::drawBoard(float regionLeft, float regionWidth){
    const Board& board = session.getBoard();
    const int count = board.getNumberOfTubes();
    const int capacity = board.getCapacity();
    const float tubeWidth = 60.f;
    const float radius = tubeWidth / 2.f;
    const float padding = 9.f;
    const float layerWidth = tubeWidth - 2.f * padding;
    const float layerHeight = 40.f;
    //how far the bottom layer can sit inside the round bottom without poking out
    const float dip = std::sqrt(radius * radius - (layerWidth / 2.f) * (layerWidth / 2.f)) - 4.f;
    const float tubeHeight = capacity * layerHeight + 2.f * radius - dip + 6.f;

    float gap = std::min(44.f, (regionWidth - count * tubeWidth) / (count + 1));
    float totalWidth = count * tubeWidth + (count - 1) * gap;
    float startX = regionLeft + (regionWidth - totalWidth) / 2.f;
    float baseY = (HUD_HEIGHT + STATUS_Y) / 2.f - tubeHeight / 2.f + 10.f;

    int clickedIndex = -1;
    for(int i = 0; i < count; i++){
        const Tube& tube = board.getTube(i);
        float x = startX + i * (tubeWidth + gap);
        float y = baseY - lift.at(i);

        //invalid target: wiggle left and right, fading out
        if(i == shakeTube){
            float t = shakeClock.getElapsedTime().asSeconds();
            x += std::sin(t * 55.f) * 7.f * (1.f - t / SHAKE_TIME);
        }

        bool complete = tube.isFull() && tube.isSolved();
        sf::Color outline = Colors::INK;
        float thickness = 2.5f;
        if(i == shakeTube){
            outline = Colors::INVALID_RED;
            thickness = 4.f;
        }
        else if(i == selected){
            outline = Colors::SELECT_YELLOW;
            thickness = 4.f;
        }
        else if(complete){
            outline = Colors::COMPLETE_GREEN;
            thickness = 4.f;
            
        }
        ui.roundedRect({{x, y}, {tubeWidth, tubeHeight}}, radius, Colors::WHITE, outline, thickness);

        //liquid layers, bottom to top
        const std::vector<char>& colors = tube.getColors();
        float layerBottom = y + tubeHeight - radius + dip;

        for(int k = 0; k < (int)colors.size(); k++){
            sf::FloatRect layer({x + padding, layerBottom - (k + 1) * layerHeight}, {layerWidth, layerHeight});
            ui.rect(layer, liquidColor(colors.at(k)), sf::Color(0, 0, 0, 60), -1.f);

        }

        ui.text(std::to_string(i + 1), Font::Bold, 18, {x + radius, baseY + tubeHeight + 24.f}, Colors::GREY, Align::Center);

        //clickable area also covers the spot it was lifted from
        if(ui.clicked({{x, y}, {tubeWidth, tubeHeight + lift.at(i)}})){
            clickedIndex = i;
        }
    }
    //handle the click after drawing so the board doesn't change mid-loop
    if(clickedIndex != -1){
        clickTube(clickedIndex);
    }
}

void Game::drawStatusBar(){
    sf::FloatRect box({40.f, STATUS_Y}, {WINDOW_WIDTH - 80.f, 44.f});
    ui.rect(box, Colors::WHITE, Colors::GREY, 1.5f);
    std::string text = status.empty() ? "Click a tube to pick it up" : status;
    ui.text(text, Font::Italic, 17, {box.position.x + 16.f, box.position.y + box.size.y / 2.f}, statusColor);
}


void Game::drawSolutionPanel(){
    const std::vector<Move>& solution = session.getSolution();
    const int nextStep = session.getNextStep();
    const int total = (int)solution.size();

    sf::FloatRect panel({WINDOW_WIDTH - PANEL_WIDTH - 24.f, HUD_HEIGHT + 20.f},
                        {PANEL_WIDTH, STATUS_Y - HUD_HEIGHT - 40.f});
    ui.roundedRect(panel, 10.f, Colors::WHITE, Colors::INK, 2.f);
    float left = panel.position.x;
    ui.text("Solution", Font::Bold, 22, {left + 20.f, panel.position.y + 30.f}, Colors::INK);

    //list of steps; scrolls so the next step stays in view
    const float rowHeight = 30.f;
    const float listTop = panel.position.y + 56.f;
    const float listBottom = panel.position.y + panel.size.y - 76.f;
    int maxRows = (int)((listBottom - listTop) / rowHeight);
    int lastFirst = std::max(0, total + 1 - maxRows);
    int first = std::clamp(nextStep - 2, 0, lastFirst);

    int clickedStep = -1;
    int row = 0;
    for(int k = first; k < total && row < maxRows; k++, row++){
        sf::FloatRect rowBox({left + 10.f, listTop + row * rowHeight}, {panel.size.x - 20.f, rowHeight - 4.f});
        const Move& move = solution.at(k);
        std::string label = std::to_string(k + 1) + ". Tube " + std::to_string(move.from + 1) + " -> " + std::to_string(move.to + 1);
        bool done = k < nextStep;
        bool isNext = k == nextStep;

        if(isNext || (!done && ui.hovered(rowBox))){
            ui.roundedRect(rowBox, 5.f, isNext ? Colors::NEXT_STEP_FILL : Colors::STEP_HOVER_FILL, sf::Color::Transparent, 0.f);
        }
        sf::Vector2f textPos(rowBox.position.x + 10.f, rowBox.position.y + rowBox.size.y / 2.f);
        if(done){
            ui.text(label, Font::Regular, 17, textPos, Colors::GREY);
            //small green square on the right = step done
            float squareSize = 10.f;
            float squareX = rowBox.position.x + rowBox.size.x - 20.f;
            float squareY = rowBox.position.y + (rowBox.size.y - squareSize) / 2.f;
            ui.rect({{squareX, squareY}, {squareSize, squareSize}}, Colors::COMPLETE_GREEN);
        }
        else{
            ui.text(label, isNext ? Font::Bold : Font::Regular, 17, textPos, Colors::INK);
            //clicking a step plays every step up to it
            if(ui.clicked(rowBox)){
                clickedStep = k;
            }
        }
    }
    if(row < maxRows){
        sf::Color color = nextStep >= total ? Colors::OK_GREEN : Colors::GREY;
        ui.text("Board is Solved.", Font::Italic, 17, {left + 20.f, listTop + row * rowHeight + 13.f}, color);
    }

    sf::FloatRect autoBox({left + 30.f, panel.position.y + panel.size.y - 60.f}, {panel.size.x - 60.f, 42.f});
    if(ui.button(autoBox, autoPlay ? "Pause" : "Auto-play", autoPlay, nextStep < total, 17)){
        autoPlay = !autoPlay;
        autoClock.restart();
        if(autoPlay){
            playStepsUpTo(session.getNextStep());   //first step right away
        }
        return;
    }
    if(clickedStep != -1){
        autoPlay = false;
        playStepsUpTo(clickedStep);
    }
}

void Game::drawPauseMenu(){
    ui.dim();
    float centerX = WINDOW_WIDTH / 2.f;
    ui.roundedRect({{centerX - 170.f, 160.f}, {340.f, 320.f}}, 12.f, Colors::BACKGROUND, Colors::INK, 2.f);
    ui.text("Paused", Font::Bold, 32, {centerX, 205.f}, Colors::INK, Align::Center);

    const float width = 240.f;
    const float x = centerX - width / 2.f;
    if(ui.button({{x, 250.f}, {width, 50.f}}, "Resume", false, true, 20)){
        overlay = Overlay::None;
        return;
    }
    if(ui.button({{x, 315.f}, {width, 50.f}}, "Tutorial", false, true, 20)){
        howToPlayReturn = Screen::Playing;   //Back returns here, still paused
        screen = Screen::HowToPlay;
        return;
    }
    if(ui.button({{x, 380.f}, {width, 50.f}}, "Save and Quit", false, true, 20)){
        //the board is already saved after every move, so just leave
        overlay = Overlay::None;
        screen = Screen::MainMenu;
    }
}

void Game::drawSolvedPopup(){
    ui.dim();
    float centerX = WINDOW_WIDTH / 2.f;
    ui.roundedRect({{centerX - 290.f, 160.f}, {580.f, 280.f}}, 12.f, Colors::WHITE, Colors::OK_GREEN, 3.f);

    ui.text("Puzzle Solved!", Font::Bold, 38, {centerX, 215.f}, Colors::OK_GREEN, Align::Center);

    ui.text("Your Moves: " + std::to_string(session.getMoves()), Font::Regular, 21, {centerX - 130.f, 280.f}, Colors::INK, Align::Center);

    ui.text("Optimal Moves: " + std::to_string(session.getOptimalMoves()), Font::Regular, 21, {centerX + 130.f, 280.f}, Colors::INK, Align::Center);

    if(session.usedTheSolver()){
        ui.text("(the solver helped on this one)", Font::Italic, 16, {centerX, 318.f}, Colors::GREY, Align::Center);
    }

    const float width = 150.f;
    const float y = 360.f;
    if(ui.button({{centerX - 240.f, y}, {width, 50.f}}, "Next Level", false, session.hasNextLevel(), 19)){
        startLevel(session.getLevelIndex() + 1);
        return;
    }
    if(ui.button({{centerX - width / 2.f, y}, {width, 50.f}}, "Retry", false, true, 19)){
        restartLevel();
        return;
    }
    if(ui.button({{centerX + 90.f, y}, {width, 50.f}}, "Menu", false, true, 19)){
        overlay = Overlay::None;
        screen = Screen::MainMenu;
    }
}
