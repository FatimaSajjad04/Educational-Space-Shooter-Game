#include "space_shooter.h"       //To include its header file
#include <iostream>
#include <cstdlib>               // To generate random values
#include <ctime>                 // To use time(0)
#include <vector>                // To handle collections like bullets and asteroids dynamically.
#include <SFML/Graphics.hpp>     // To include SFML graphics, audio and video(network is not required right now)
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>
using namespace sf;
sf::Clock timer; // Timer for spawning MCQs and other things
/*We use both win and window as the constructor needs a way to receive the window(win),
 and the class needs a way to keep the window for later use (window).(since win is destroyed once the constructor finishes)
 We could've initialized variables just when declaring but since value of window(win) depend upon value passed to the constructor, it can't be initialized just when declaring it in the start other variables could've been but for felxibility and conciseness
 */
SpaceShooterGame::SpaceShooterGame(sf::RenderWindow& win)   //Initializing the variables
    : window(win), quizCompleted(false), score(0), GameOver(false), currentQuestionIndex(0), activeQuestionIndex(0), showPlayAgainPrompt(false)
{
    srand(static_cast<unsigned>(time(0)));  // Seed for generating random number(unsigning explicitly to ensure safe type conversion) 


    // Populate multiple questions with options

    //25 total mcqs right now but more can be added or removed accordingly
    allQuestions.push_back({
    "Which HTML tag is used to display a paragraph?",
    { {"<p>", true}, {"<para>", false}, {"<text>", false}, {"<pr>", false} }
        });

    allQuestions.push_back({
        "Which attribute is used to add a background color in HTML?",
        { {"bgcolor", true}, {"background", false}, {"color", false}, {"style", false} }
        });

    allQuestions.push_back({
    "Which tag is used to create a list item in HTML?",
    { {"<li>", true}, {"<item>", false}, {"<list-item>", false}, {"<li-item>", false} }
        });

    allQuestions.push_back({
        "Which HTML element is used for the largest heading?",
        { {"<h1>", true}, {"<heading>", false}, {"<h6>", false}, {"<head>", false} }
        });

    allQuestions.push_back({
        "What is the correct HTML element for inserting a line break?",
        { {"<br>", true}, {"<lb>", false}, {"<break>", false}, {"<line>", false} }
        });

    allQuestions.push_back({
        "Which attribute is used to specify a unique identifier for an HTML element?",
        { {"id", true}, {"class", false}, {"name", false}, {"unique", false} }
        });

    allQuestions.push_back({
        "Which tag is used to define an unordered list in HTML?",
        { {"<ul>", true}, {"<ol>", false}, {"<li>", false}, {"<list>", false} }
        });

    allQuestions.push_back({
        "Which HTML attribute specifies the destination URL of a hyperlink?",
        { {"href", true}, {"src", false}, {"link", false}, {"url", false} }
        });

    allQuestions.push_back({
        "How can you make a numbered list in HTML?",
        { {"<ol>", true}, {"<ul>", false}, {"<list>", false}, {"<num>", false} }
        });

    allQuestions.push_back({
        "Which property is used in CSS to change the background color?",
        { {"background-color", true}, {"color", false}, {"bgcolor", false}, {"back-color", false} }
        });

    allQuestions.push_back({
        "What is the default position of an HTML element?",
        { {"static", true}, {"relative", false}, {"absolute", false}, {"fixed", false} }
        });

    allQuestions.push_back({
        "Which CSS property controls text size?",
        { {"font-size", true}, {"text-size", false}, {"size", false}, {"text-style", false} }
        });

    allQuestions.push_back({
    "What does HTML stand for?",
    { {"Hyper Text Markup Language", true}, {"Home Tool Markup Language", false}, {"Hyperlinks and Text Markup Language", false}, {"Hyperlink Text Manipulation Language", false} }
        });

    allQuestions.push_back({
        "What does CSS stand for?",
        { {"Cascading Style Sheets", true}, {"Computer Style Sheets", false}, {"Creative Style System", false}, {"Colorful Style Sheets", false} }
        });

    allQuestions.push_back({
        "Which is the correct CSS syntax?",
        { {"body {color: black;}", true}, {"{body: color=black;}", false}, {"body: color=black;", false}, {"{body;color:black;}", false} }
        });

    allQuestions.push_back({
        "How do you add a comment in CSS?",
        { {"/* comment */", true}, {"// comment", false}, {"<!-- comment -->", false}, {"# comment", false} }
        });

    allQuestions.push_back({
        "Which CSS property is used to change the font of an element?",
        { {"font-family", true}, {"font-style", false}, {"font-size", false}, {"font-weight", false} }
        });

    allQuestions.push_back({
        "How do you make text bold in CSS?",
        { {"font-weight: bold;", true}, {"text-bold: true;", false}, {"font: bold;", false}, {"bold: true;", false} }
        });

    allQuestions.push_back({
        "Which property is used to center text in CSS?",
        { {"text-align: center;", true}, {"align: center;", false}, {"text-center: true;", false}, {"center-align: true;", false} }
        });

    allQuestions.push_back({
        "Which HTML tag is used to define a table?",
        { {"<table>", true}, {"<tr>", false}, {"<td>", false}, {"<tab>", false} }
        });

    allQuestions.push_back({
        "What does the <thead> element represent in HTML tables?",
        { {"Table header", true}, {"Table body", false}, {"Table row", false}, {"Table footer", false} }
        });

    allQuestions.push_back({
        "Which HTML element is used to specify a footer for a document?",
        { {"<footer>", true}, {"<bottom>", false}, {"<section>", false}, {"<end>", false} }
        });

    allQuestions.push_back({
        "What is the purpose of the <div> element in HTML?",
        { {"Define division or section", true}, {"Making text bold", false}, {"Creating hyperlinks", false}, {"Inserting images", false} }
        });


    allQuestions.push_back({
        "How do you apply a class to an HTML element?",
        { {"class=\"classname\"", true}, {"id=\"classname\"", false}, {"name=\"classname\"", false}, {"style=\"classname\"", false} }
        });

    allQuestions.push_back({
        "Which tag is used to create a hyperlink in HTML?",
        { {"<a>", true}, {"<link>", false}, {"<href>", false}, {"<hyper>", false} }
        });

    loadResources();  // Loading images, sounds, and fonts
    timer.restart(); // Start the timer
}
//Loading all the resourcessss(images, sound etc)
void SpaceShooterGame::loadResources()
{
    // Load spaceship texture
    if (!spaceshipTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/ship.png")) {
        std::cerr << "Failed to load spaceship texture!" << std::endl;
        exit(1);
    }
    spaceship.setTexture(spaceshipTexture);
    spaceship.setScale(0.15f, 0.15f);   //Reduce the size of spaceship to fit according to the window
    spaceship.setPosition(window.getSize().x / 2 - spaceship.getGlobalBounds().width / 2,
        window.getSize().y - spaceship.getGlobalBounds().height - 10);

    // Load sound
    if (!laserSoundBuffer.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/laser.wav")) {
        std::cout << "Failed to load laser sound!" << std::endl;
        exit(1);
    }
    laserSound.setBuffer(laserSoundBuffer);
    // Load health increase sound
    if (!healthIncreaseBuffer.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/health_addition.wav")) {
        std::cout << "Failed to load health increase sound!" << std::endl;
        exit(1);
    }
    //
    healthIncrease.setBuffer(healthIncreaseBuffer);
    // Load health decrease sound
    if (!healthDecreaseBuffer.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/health_decrease.wav")) {
        std::cout << "Failed to load health decrease sound!" << std::endl;
        exit(1);
    }
    healthDecrease.setBuffer(healthDecreaseBuffer);

    // Load changing of intro sound
    if (!introChangeBuffer.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/intro_sound.wav")) {
        std::cout << "Failed to load intro sound!" << std::endl;
        exit(1);
    }
    introChange.setBuffer(introChangeBuffer);

    // Load changing of intro sound
    if (!GameOverrBuffer.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/gameover.wav")) {
        std::cout << "Failed to load intro sound!" << std::endl;
        exit(1);
    }
    GameOverr.setBuffer(GameOverrBuffer);

    // Load background music
    if (!backgroundMusic.openFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/background.wav")) {
        std::cout << "Failed to load background music!" << std::endl;
        exit(1);
    }
    backgroundMusic.setLoop(true);  // Play the main bg music continuously
    backgroundMusic.play();

    // Load asteroid texture
    if (!asteroidTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/asteroid.png")) {
        std::cerr << "Failed to load asteroid texture!" << std::endl;
        exit(1);
    }
    // Load enemyy spaceship texture
    if (!Enemy_shipTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/enemy_ship.png")) {
        std::cerr << "Failed to load enemy spaceship texture!" << std::endl;
        exit(1);
    }

    // Load background image texture
    if (!bgTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/backgroundd.jpg")) {
        std::cerr << "Failed to load background texture!" << std::endl;
        exit(1);
    }
    backgroundSprite.setTexture(bgTexture);

    //Third image is the one which displays when user presses 'n' that he doesn't want to play game
    // Load the third image texture
    if (!thirdImageTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/if_don't_wanna_play.png")) {
        std::cerr << "Failed to load third image!" << std::endl;
        exit(1);
    }

    // Set the texture to the sprite
    thirdImage.setTexture(thirdImageTexture);

    // Scale the third image to fit the entire window screen
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = thirdImageTexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
    float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
    thirdImage.setScale(scaleX, scaleY);

    // Position the third image to start from the top-left corner of the window
    thirdImage.setPosition(0, 0);

    // Scale the background to fit the window size
    sf::Vector2u bgTextureSize = bgTexture.getSize();
    float bgScaleX = static_cast<float>(windowSize.x) / bgTextureSize.x;
    float bgScaleY = static_cast<float>(windowSize.y) / bgTextureSize.y;
    backgroundSprite.setScale(bgScaleX, bgScaleY);
    backgroundSprite.setPosition(0, 0);


    // Load the font to use later(for the font of questions, score gameover etc)
    if (!font.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/Bangers-Regular.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        exit(1);
    }
    //Load health(heart) txture
    if (!HealthTexture.loadFromFile("D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/health_heart.png"))
    {
        std::cout << "Failed to load health texture!!" << std::endl;
        exit(1);
    }
    // Initialize health sprites
    for (int i = 0; i < 3; ++i) {
        sf::Sprite healthSprite;
        healthSprite.setTexture(HealthTexture);
        healthSprite.setScale(0.48f, 0.6f);  // Adjust scale( kitna bara ho.....)
        healthSprite.setPosition(
            window.getSize().x - 80.f - (i * 40.f),  // Position from right side
            10.f  // Top margin
        );
        healthSprites.push_back(healthSprite);
    }

    // Load intro textures with proper error handling
    for (int i = 0; i < 5; ++i) {
        std::string path = "D:/CS Nust Assignments/1st semester/Assignments/Fundamentals of computer programming/Project/Projecttt.Snippet_3/Shooting_game/Fonts_And_Images/intro" + std::to_string(i + 1) + ".png";
        if (!introTextures[i].loadFromFile(path)) {
            std::cerr << "Failed to load intro image " << i + 1 << ": " << path << std::endl;
            exit(1);  // Exit if critical resources fail to load
        }

        introImages[i].setTexture(introTextures[i]);

        // Get the window size for scaling
        float windowWidth = static_cast<float>(window.getSize().x);
        float windowHeight = static_cast<float>(window.getSize().y);

        // Get the texture size
        float textureWidth = static_cast<float>(introTextures[i].getSize().x);
        float textureHeight = static_cast<float>(introTextures[i].getSize().y);

        // Calculate scale factors to fit window
        float scaleX = windowWidth / textureWidth;
        float scaleY = windowHeight / textureHeight;

        // Set scale and position
        introImages[i].setScale(scaleX, scaleY);
        introImages[i].setPosition(0, 0);
    }

    // Set the game state to INTRO (0) (since intro imagea have to be displayed first)
    gameState = INTRO;
    currentIntroImageIndex = 0;
    timer.restart();
}

void SpaceShooterGame::start() {
    while (window.isOpen()) {
        sf::Event event;
        //When any event occurs(any key is pressed..so to handle that)
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();

                // Handle different states if anyy key is pressed or just wait for 25 seconds on a single intro
                if (gameState == INTRO)
                {
                    // Handle intro state key presses
                    if (currentIntroImageIndex < 5) {
                        currentIntroImageIndex++;
                        introChange.play(); //Play the sound for intro change
                        timer.restart();
                        if (currentIntroImageIndex >= 5) {
                            gameState = GAME;
                        }
                    }
                }
                else if (gameState == THIRD_IMAGE) {
                    // Handle Y/N for Third Image state
                    if (event.key.code == sf::Keyboard::Y) {
                        resetGame();
                    }
                    else if (event.key.code == sf::Keyboard::N) {
                        window.close();
                    }
                }
                else if (GameOver) {
                    // Handle Y/N for Game Over state
                    if (event.key.code == sf::Keyboard::Y) {
                        resetGame();
                    }
                    else if (event.key.code == sf::Keyboard::N) {
                        window.close();
                    }
                }
            }
        }

        // Handle intro state auto-transition
        if (gameState == INTRO) {
            // Check for 'N' key during third intro image
            if (currentIntroImageIndex == 3 && sf::Keyboard::isKeyPressed(sf::Keyboard::N)) {
                gameState = THIRD_IMAGE;
                timer.restart(); // Reset timer when switching to third image
            }
            else if (timer.getElapsedTime().asSeconds() > 25.f) {
                currentIntroImageIndex++;
                timer.restart();
                if (currentIntroImageIndex >= 5) {
                    gameState = GAME;
                }
            }
        }

        // Handle game logic only when in GAME state
        if (gameState == GAME && !GameOver) {

            handleInput();
            update();
            if (!quizCompleted && currentQuestionIndex < allQuestions.size()) {
                if (timer.getElapsedTime().asSeconds() > 5.f && optionBlocks.empty()) {
                    spawnMCQs();
                }
            }
        }
        render();
    }
}

void SpaceShooterGame::handleInput() {
    if (Keyboard::isKeyPressed(Keyboard::Left) && spaceship.getPosition().x > 0)
        spaceship.move(-8.f, 0.f);

    if (Keyboard::isKeyPressed(Keyboard::Right) &&
        spaceship.getPosition().x < window.getSize().x - spaceship.getGlobalBounds().width)
        spaceship.move(8.f, 0.f);

    if (Keyboard::isKeyPressed(Keyboard::Space))
    {
        laserSound.play();
        CircleShape bullet(2.f);
        bullet.setFillColor(sf::Color(255, 0, 0)); // Set the fill color to red
        bullet.setOutlineColor(sf::Color(139, 0, 0)); // Set the outline color to dark red
        bullet.setOutlineThickness(2); // Set the outline thickness
        //to have bullets in the center of spaceship but 10 pixels above and 5 pixels to the left for alignment
        bullet.setPosition(
            spaceship.getPosition().x + spaceship.getGlobalBounds().width / 2 - 5,
            spaceship.getPosition().y - 10
        );
        bullets.push_back(bullet);
    }
}

// Replace the spawnMCQs function with:
// Modify the spawnMCQs function to properly handle question text
void SpaceShooterGame::spawnMCQs()
{
    if (quizCompleted || currentQuestionIndex >= allQuestions.size() || !optionBlocks.empty())
        return;

    // Clear any existing MCQs
    optionBlocks.clear();
    optionTexts.clear();

    // Make sure activeQuestionIndex matches currentQuestionIndex
    activeQuestionIndex = currentQuestionIndex;

    // Update question text immediately
    const auto& currentQuestionData = allQuestions[currentQuestionIndex];
    questionText.setString(currentQuestionData.first);
    questionText.setFont(font);
    questionText.setCharacterSize(40);
    questionText.setFillColor(sf::Color(0, 255, 255));
    questionText.setOutlineColor(sf::Color::Blue);
    questionText.setOutlineThickness(2);
    questionText.setPosition(
        window.getSize().x / 2 - questionText.getGlobalBounds().width / 2,
        window.getSize().y - 80.f
    );

    // Spawn new option blocks
    const auto& currentOptions = currentQuestionData.second;
    std::vector<sf::Vector2f> shipPositions;
    const float minSeparation = 150.f;

    for (size_t i = 0; i < currentOptions.size(); i++) {
        sf::Sprite enemyShip(Enemy_shipTexture);
        enemyShip.setScale(0.5f, 0.5f);

        sf::Vector2f newPosition;
        bool validPosition = false;

        while (!validPosition) {
            float x = static_cast<float>(rand() % (window.getSize().x - 200));
            float y = -50.f - i * 60;
            newPosition = sf::Vector2f(x, y);
            validPosition = true;

            for (const auto& pos : shipPositions) {
                float dx = newPosition.x - pos.x;
                float dy = newPosition.y - pos.y;
                if (std::sqrt(dx * dx + dy * dy) < minSeparation) {
                    validPosition = false;
                    break;
                }
            }
        }

        enemyShip.setPosition(newPosition);
        optionBlocks.push_back(enemyShip);
        shipPositions.push_back(newPosition);

        sf::Text optionText(currentOptions[i].first, font, 20);
        optionText.setFillColor(sf::Color::White);
        optionText.setPosition(
            enemyShip.getPosition().x + enemyShip.getGlobalBounds().width / 2 - optionText.getGlobalBounds().width / 2,
            enemyShip.getPosition().y + enemyShip.getGlobalBounds().height + 5.f
        );
        optionTexts.push_back(optionText);
    }
}


// Add this function to check if MCQ blocks are off screen
// Modify the checkMCQOffScreen() function
void SpaceShooterGame::checkMCQOffScreen() {
    bool allBlocksOffScreen = true;

    for (const auto& block : optionBlocks) {
        if (block.getPosition().y <= window.getSize().y) {
            allBlocksOffScreen = false;
            break;
        }
    }

    if (!optionBlocks.empty() && allBlocksOffScreen) {
        // Reset combo when MCQ is skipped
        comboStreak = 0;

        // Clear MCQs and move to next question
        optionBlocks.clear();
        optionTexts.clear();
        currentQuestionIndex++;
        timer.restart();
        readyForNextMCQ = true;
        mcqSpawnTimerStarted = true;
    }
}

void SpaceShooterGame::update() {
    if (GameOver) return;

    if (currentHealth <= 0) {
        GameOver = true;
        return;
    }

    if (currentQuestionIndex >= allQuestions.size()) {
        if (correctAnswers > 0) { // Ensure at least one correct answer is provided
            quizCompleted = true;
        }
        else
            gameState = INTRO; // Reset to intro state
        return;
    }


    // Move bullets
    for (auto& bullet : bullets) bullet.move(0.f, -10.f);
    //Removing all bullets moved out of screen
    bullets.erase(remove_if(bullets.begin(), bullets.end(),
        [](const CircleShape& bullet) { return bullet.getPosition().y < 0.f; }), bullets.end());

    // Handle MCQ spawning timing
    if (gameState == GAME && !GameOver) {
        if (!quizCompleted && currentQuestionIndex < allQuestions.size()) {
            float currentTime = timer.getElapsedTime().asSeconds();

            if (currentQuestionIndex == 0 && !mcqSpawnTimerStarted) {
                // First MCQ should appear after initial delay
                if (currentTime > initialDelay && readyForNextMCQ) {
                    spawnMCQs();
                    readyForNextMCQ = false;
                }
            }
            else if (mcqSpawnTimerStarted && currentTime > mcqSpawnDelay && readyForNextMCQ && optionBlocks.empty()) {
                // Subsequent MCQs appear after delay
                spawnMCQs();
                readyForNextMCQ = false;
            }
        }
    }

    // Update combo text position and other existing updates...
    if (comboStreak >= 3) {
        comboText.setString("Combo x " + std::to_string(comboStreak));
        comboText.setPosition(10.f, 40.f); // Position below score
    }

    // Move asteroids
    float deltaTime = 0.016f; // Assuming 60 FPS, adjust if needed
    for (auto& asteroid : asteroids) {
        // Update rotation
        asteroid.sprite.rotate(asteroid.rotationSpeed * deltaTime);

        // Update wobble
        asteroid.wobblePhase += asteroid.wobbleSpeed * deltaTime;
        float wobbleOffset = sin(asteroid.wobblePhase) * 15.f; // 15 pixels amplitude

        // Update position
        asteroid.sprite.setPosition(
            asteroid.originalX + wobbleOffset,
            asteroid.sprite.getPosition().y + 2.f
        );
    }

    // Move MCQ blocks and their text
    for (size_t i = 0; i < optionBlocks.size(); ++i) {
        optionBlocks[i].move(0.f, 2.f);
        if (i < optionTexts.size()) {
            optionTexts[i].setPosition(
                optionBlocks[i].getPosition().x + 30.f,
                optionBlocks[i].getPosition().y + 18.f
            );
        }
    }

    // Check if MCQ blocks are off screen
    checkMCQOffScreen();

    spawnAsteroids();
    checkCollisions();
}


// Update spawnAsteroids():
void SpaceShooterGame::spawnAsteroids() {
    if (rand() % 60 == 0) {
        AsteroidProperties asteroid;
        asteroid.sprite.setTexture(asteroidTexture);

        // Set random scale
        float scale = 0.05f + static_cast<float>(rand()) / (RAND_MAX / 0.05f);
        asteroid.sprite.setScale(scale, scale);

        // Set position
        float x = rand() % (window.getSize().x - static_cast<int>(asteroid.sprite.getGlobalBounds().width));
        asteroid.sprite.setPosition(x, -50.f);

        // Set rotation origin to center
        sf::FloatRect bounds = asteroid.sprite.getLocalBounds();
        asteroid.sprite.setOrigin(bounds.width / 2, bounds.height / 2);

        // Initialize properties
        asteroid.rotationSpeed = -50.f + static_cast<float>(rand()) / (RAND_MAX / 100.f); // -50 to 50 degrees/second
        asteroid.wobblePhase = 0.f;
        asteroid.wobbleSpeed = 1.f + static_cast<float>(rand()) / (RAND_MAX / 2.f); // 2-4 Hz
        asteroid.originalX = x;

        asteroids.push_back(asteroid);
    }
}

void SpaceShooterGame::checkCollisions() {
    if (GameOver) return;

    // Check collisions with asteroids
    for (size_t i = 0; i < asteroids.size(); i++) {
        if (spaceship.getGlobalBounds().intersects(asteroids[i].sprite.getGlobalBounds())) {
            currentHealth--;
            healthDecrease.play();
            asteroids.erase(asteroids.begin() + i);
            if (currentHealth <= 0) {
                GameOver = true;
                bullets.clear();
                asteroids.clear();
                optionBlocks.clear();
                optionTexts.clear();
                return;
            }
            break;
        }
    }
    // Check bullet collisions with asteroids
    for (size_t j = 0; j < asteroids.size(); ) {
        bool asteroidRemoved = false;

        for (size_t i = 0; i < bullets.size(); ) {
            if (bullets[i].getGlobalBounds().intersects(asteroids[j].sprite.getGlobalBounds())) {
                score++;
                bullets.clear();
                asteroids.erase(asteroids.begin() + j);
                asteroidRemoved = true;
                break;
            }
            else {
                i++;
            }
        }

        if (!asteroidRemoved) {
            j++;
        }
    }

    // Store indices for erasing bullets and option blocks
    std::vector<int> bulletsToErase;
    std::vector<int> blocksToErase;

    // Check bullet collisions with MCQ option blocks
    for (size_t i = 0; i < bullets.size(); ++i) {
        for (size_t j = 0; j < optionBlocks.size(); ++j) {
            if (bullets[i].getGlobalBounds().intersects(optionBlocks[j].getGlobalBounds())) {
                bool isCorrect = allQuestions[activeQuestionIndex].second[j].second;

                bullets.erase(bullets.begin() + i);

                if (isCorrect) {
                    score += 5;
                    correctAnswers++;
                    comboStreak++;

                    // Add extra health if 5 correct answers and health < 3
                    if (comboStreak % 5 == 0 && currentHealth < 3) {
                        healthIncrease.play();
                        currentHealth++;
                    }
                }
                else {
                    currentHealth--;
                    comboStreak = 0; // Reset combo on wrong answer
                    if (currentHealth <= 0) {
                        GameOver = true;
                        bullets.clear();
                        asteroids.clear();
                        optionBlocks.clear();
                        optionTexts.clear();
                        return;
                    }
                }

                // Clear current MCQs
                optionBlocks.clear();
                optionTexts.clear();
                currentQuestionIndex++;
                activeQuestionIndex = currentQuestionIndex;
                mcqSpawnTimerStarted = true;
                readyForNextMCQ = true;
                timer.restart();
                return;
            }
        }
    }

    // Check bullet collisions with asteroids - keep this separate
    for (size_t j = 0; j < asteroids.size(); ) {
        bool asteroidRemoved = false;
        for (size_t i = 0; i < bullets.size(); ) {
            if (bullets[i].getGlobalBounds().intersects(asteroids[j].sprite.getGlobalBounds())) {
                score++; // Increase score for destroying asteroid
                bullets.erase(bullets.begin() + i);
                asteroids.erase(asteroids.begin() + j);
                asteroidRemoved = true;
                break;
            }
            else {
                i++;
            }
        }
        if (!asteroidRemoved) {
            j++;
        }
    }
    // Store indices for erasing bullets and option blocks
    /*std::vector<int> bulletsToErase;
    std::vector<int> blocksToErase;*/

    // Sort and erase bullets in reverse order
    std::sort(bulletsToErase.rbegin(), bulletsToErase.rend());
    for (int i : bulletsToErase) {
        if (i >= 0 && i < bullets.size()) {
            bullets.erase(bullets.begin() + i);
        }
    }

    // Sort and erase option blocks and their texts in reverse order
    std::sort(blocksToErase.rbegin(), blocksToErase.rend());
    for (int j : blocksToErase) {
        if (j >= 0 && j < optionBlocks.size()) {
            optionBlocks.erase(optionBlocks.begin() + j);
            optionTexts.erase(optionTexts.begin() + j);
        }
    }
}

// Update render() to properly handle different states
void SpaceShooterGame::render() {
    window.clear();
    window.draw(backgroundSprite);

    if (gameState == INTRO) {
        if (currentIntroImageIndex < 5) {  // Adjusted to handle the fifth image
            std::cout << "Drawing intro image: " << currentIntroImageIndex << std::endl; // Debug output
            window.draw(introImages[currentIntroImageIndex]);
        }
    }
    else if (gameState == THIRD_IMAGE) {
        window.draw(thirdImage);
        sf::Text playAgainText("Do you want to play again? (Y/N)", font, 30);
        playAgainText.setFillColor(sf::Color::White);
        sf::FloatRect imageBounds = thirdImage.getGlobalBounds();
        playAgainText.setPosition(
            window.getSize().x / 2 - playAgainText.getGlobalBounds().width / 2,
            imageBounds.top + imageBounds.height + 20.f
        );
        window.draw(playAgainText);
    }
    else if (quizCompleted) {
        // Only show congratulatory message when quiz is completed
        sf::Text congratulatoryText;
        congratulatoryText.setFont(font);
        congratulatoryText.setString("Congratulations, you helped Xylus in his space journey\nand also learnt the basics of HTML along the way!!");
        congratulatoryText.setCharacterSize(50);
        congratulatoryText.setFillColor(sf::Color::White);

        // Center the text
        sf::FloatRect textBounds = congratulatoryText.getLocalBounds();
        congratulatoryText.setOrigin(textBounds.width / 2, textBounds.height / 2);
        congratulatoryText.setPosition(window.getSize().x / 2, window.getSize().y / 2);

        window.draw(congratulatoryText);

        // Display the score
        sf::Text scoreText("Score: " + std::to_string(score), font, 40);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(window.getSize().x / 2 - scoreText.getGlobalBounds().width / 2,
            window.getSize().y / 2 + congratulatoryText.getGlobalBounds().height / 2 + 60);
        window.draw(scoreText);

        // Display the number of correct answers
        sf::Text correctAnswersText("Correct Answers: " + std::to_string(correctAnswers), font, 40);
        correctAnswersText.setFillColor(sf::Color::White);
        correctAnswersText.setPosition(window.getSize().x / 2 - correctAnswersText.getGlobalBounds().width / 2,
            window.getSize().y / 2 + congratulatoryText.getGlobalBounds().height / 2 + scoreText.getGlobalBounds().height + 80);
        window.draw(correctAnswersText);
    }
    else if (gameState == GAME) {
        if (!GameOver) {
            // Draw regular game elements
            window.draw(spaceship);

            for (const auto& bullet : bullets)
                window.draw(bullet);

            for (const auto& asteroid : asteroids)
                window.draw(asteroid.sprite);

            // Draw MCQ elements
            for (size_t i = 0; i < optionBlocks.size(); i++) {
                window.draw(optionBlocks[i]);
                if (i < optionTexts.size()) {
                    window.draw(optionTexts[i]);
                }
            }

            // Draw question text if MCQ blocks exist
            if (!optionBlocks.empty()) {
                window.draw(questionText);
            }
            if (comboStreak >= 3) {
                comboText.setFont(font);
                comboText.setCharacterSize(24);
                comboText.setFillColor(sf::Color::Yellow);
                window.draw(comboText);
            }
            // Draw health sprites
            for (int i = 0; i < currentHealth; ++i) {
                window.draw(healthSprites[i]);
            }

            // Display score
            scoreText.setString("Score: " + std::to_string(score));
            scoreText.setFont(font);
            scoreText.setCharacterSize(24);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(10.f, 10.f);
            window.draw(scoreText);
        }
        else {
            if (timer.getElapsedTime().asSeconds() < 5.f)
                GameOverr.play();
            // Game Over screen 
            sf::Text gameOverText("Game Over!", font, 100);
            gameOverText.setFillColor(sf::Color::Red);
            gameOverText.setPosition(
                window.getSize().x / 2 - gameOverText.getGlobalBounds().width / 2,
                window.getSize().y / 2 - gameOverText.getGlobalBounds().height / 2 - 40
            );
            window.draw(gameOverText);

            // Score text
            sf::Text finalScoreText("Score: " + std::to_string(score), font, 40);
            finalScoreText.setFillColor(sf::Color::White);
            finalScoreText.setPosition(
                window.getSize().x / 2 - finalScoreText.getGlobalBounds().width / 2,
                gameOverText.getPosition().y + gameOverText.getGlobalBounds().height + 20
            );
            window.draw(finalScoreText);

            // Correct answers text
            sf::Text correctAnswersText("Correct Answers: " + std::to_string(correctAnswers), font, 40);
            correctAnswersText.setFillColor(sf::Color::White);
            correctAnswersText.setPosition(
                window.getSize().x / 2 - correctAnswersText.getGlobalBounds().width / 2,
                finalScoreText.getPosition().y + finalScoreText.getGlobalBounds().height + 20
            );
            window.draw(correctAnswersText);

            // Play again text
            sf::Text playAgainText("Do you want to play again? (Y/N)", font, 30);
            playAgainText.setFillColor(sf::Color::White);
            playAgainText.setPosition(
                window.getSize().x / 2 - playAgainText.getGlobalBounds().width / 2,
                correctAnswersText.getPosition().y + correctAnswersText.getGlobalBounds().height + 40
            );
            window.draw(playAgainText);
        }
    }

    window.display();
}


void SpaceShooterGame::resetGame() {
    // Reset all game variables
    score = 0;
    correctAnswers = 0;
    optionBlocks.clear();
    optionTexts.clear();
    asteroids.clear();
    bullets.clear();
    GameOver = false;
    quizCompleted = false;

    // Reset spaceship position
    spaceship.setPosition(
        window.getSize().x / 2 - spaceship.getGlobalBounds().width / 2,
        window.getSize().y - spaceship.getGlobalBounds().height - 10
    );

    currentHealth = 3;  // Reset health to full

    // Reset question indices
    currentQuestionIndex = 0;
    activeQuestionIndex = 0;
    comboStreak = 0;
    mcqSpawnTimerStarted = false;
    readyForNextMCQ = true;
    timer.restart();


    // Reset game state and intro sequence
    gameState = INTRO;
    currentIntroImageIndex = 0;

    // Restart timer
    timer.restart();

    // Ensure background music is playing
    if (backgroundMusic.getStatus() != sf::Music::Playing) {
        backgroundMusic.play();
    }
}

