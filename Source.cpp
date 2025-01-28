#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "Space_shooter.h"

int main()
{
    // Get the desktop size
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();

    // Create window with desktop dimensions
    sf::RenderWindow window(sf::VideoMode(desktop.width, desktop.height), "Space Shooter", sf::Style::Fullscreen);  //to open our main window

    //sf::RenderWindow window(sf::VideoMode(1300, 600), "Space Shooter", sf::Style::Default);
    window.setFramerateLimit(60);       //Set the limit to 60 frames per second to create more predictable, stable performance, optimize resource use, and improve the user experience.

    SpaceShooterGame game(window);      //Creating an object of class SpaceShooterGame
    game.start();                       //start function of our game class

    return 0;
}



//After setting our source.cpp, everything else is to be done in game.cpp and game.h
/*We set our frame rate here to set 
the frequency of drawing frames to ensure smooth and predictable visuals */