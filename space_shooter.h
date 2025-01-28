
//Game.h declares all the member variables and functions, simply like table of contents(declares what the game can do)
#pragma once //Ensuring it runs only once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <string>
class SpaceShooterGame
{
public:
    SpaceShooterGame(sf::RenderWindow& win);    //To create a reference object for RenderWindow but it doesn't have any value yet

    void start();  // Main game loop

private:
    //All functionss of our class
    void loadResources();      // Loads all game resources (textures, fonts, sounds)
    void handleInput();         // Handles user input (e.g., spaceship movement)
    void update();              // Updates game logic and object movement
    void render();               // Draws objects on the screen
    void checkCollisions();       // Handles collision logic
    void spawnMCQs();            // Spawns MCQ blocks and options
    void checkMCQOffScreen(); //to check if MCQ blocks are off screen
    void spawnAsteroids();      // Spawns asteroids
    void resetGame();          // Resets the game after Game Over


    //We didn't create the window inside a function, its scope would be limited to that function, which could lead to loss of control over the window's state and undesirable behavior.
    sf::RenderWindow& window;   //window is a reference to RenderWindow

    //Declaring all the textures and fonts
    sf::Texture spaceshipTexture;
    sf::Sprite spaceship;

    sf::Texture asteroidTexture;

    sf::Texture bgTexture;
    sf::Sprite backgroundSprite;

    sf::Texture thirdImageTexture;
    sf::Sprite thirdImage;

    sf::Texture HealthTexture;
    sf::Font Health;
    std::vector<sf::Sprite> healthSprites;
    int currentHealth = 3;

    sf::Texture Enemy_shipTexture;
    sf::Sprite Enemy_ship;
    sf::Font font;
    sf::Text scoreText;
    sf::Text questionText;
    // Intro-related
    sf::Texture introTextures[5];  // Array to store intro textures
    sf::Sprite introImages[5];     // Array to store intro sprites
    bool showPlayAgainPrompt;
    sf::Text playAgainText;

    //struct for all asteroid properties(had to write this before declaring asteroids vector :|
    struct AsteroidProperties {
        sf::Sprite sprite;
        float rotationSpeed;
        float wobblePhase;
        float wobbleSpeed;
        float originalX;
    };
    //Declaring vectors( dynamic arrays) that holds objects of type Sprite, Text, etc with some variable name such as asteroids, bullets etc...
    //<> is called template argument it tells about the type of argument inside it
    std::vector<sf::CircleShape> bullets;
    std::vector<AsteroidProperties> asteroids;
    std::vector<sf::Sprite> optionBlocks;  // MCQ Blocks
    std::vector<sf::Text> optionTexts;  // MCQ Option Texts

    //First part(before comma) is for storing questions
    //Second part(after comma) is for storing multiple mcq options in pair, 1st part of pair is for answer string, 2nd part is for boolean(to tell if ans is true or false)
    std::vector<std::pair<std::string, std::vector<std::pair<std::string, bool>>>> allQuestions;
    //Could've used int but it is not safe as size_t will only have unsigned int type, having only non negative values
    size_t currentQuestionIndex = 0;

    int score;
    bool GameOver;
    int activeQuestionIndex; // Tracks the currently active question
    int correctAnswers = 0;  // To store the number of correct answers
    bool quizCompleted;  // Flag to track if the quiz is complete
    bool allBlocksOffScreen = true;
    int currentIntroImageIndex;
    sf::Text congratulatoryText;  // Text to display the congratulatory message
    sf::Text comboText;
    //bool mcqSpawnTimerStarted = false;
    bool readyForNextMCQ = true;
    float initialDelay = 5.0f;
    //Thing added to cause mcq block delayyy cuz it's hard for me to understand it lol
    int comboStreak = 0;
    float mcqSpawnDelay = 3.0f;

    bool mcqSpawnTimerStarted = false;
    // SFML Sound and Music
    //SoundBuffer holds the audio data for sound effect, sound actually plays the soundBuffer sound and music plays audio directly from file
    sf::SoundBuffer laserSoundBuffer;
    sf::Sound laserSound;

    sf::SoundBuffer healthDecreaseBuffer;
    sf::Sound healthDecrease;

    sf::SoundBuffer healthIncreaseBuffer;
    sf::Sound healthIncrease;

    sf::SoundBuffer introChangeBuffer;
    sf::Sound introChange;

    sf::SoundBuffer GameOverrBuffer;
    sf::Sound GameOverr;

    sf::Music backgroundMusic;

    sf::Clock timer;
    //It is a user defined datatype allowing to define a set of named constant values that represent related options or states.
    enum GameState {
        INTRO,
        GAME,
        THIRD_IMAGE // New state for the third image
    };
    //The default values given to INTRO and GAME are 0 and 1, and if we add more variables to it without explicitly specifying it, their values will be 2, 3, 4, ... and so on
    GameState gameState;
};