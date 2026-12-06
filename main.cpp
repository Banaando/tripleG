/************************************************/
/* Name: Eric Dando & Sean Cartinella           */
/* File: main.cpp                               */
/* Date: 11/30/26                               */
/* Instructor: Ethan Joll 12:40                 */
/************************************************/

#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHImages.h"
#include "FEHKeyboard.h"
#include "FEHRandom.h"
#include <vector>

void displayHomeScreen();
void displayStatistics();
void displayInstructions();
void displayCredits();
void drawReturnToMenu();

// Variables used across entire game
FEHImage background("images/gameBackground.png"); // Generated with Gemini and edited with Paint.NET
int totalDamageDealt = 0;
int totalHealthHealed = 0;
int totalWins = 0;
int totalLosses = 0;

/**
 * Game timer class that represents a timer and its icon at
 * the top of the screen during gameplay.
 * 
 * Written by Eric Dando.
 */
class Timer {
    private:
        FEHImage sprite;
        int currentTime;
        int iconX, iconY;
    public:
        Timer(std::string imagePath):
            sprite(imagePath.c_str()),
            iconX(134),
            iconY(3)
        {}

        /**
         * Draws the timer and its currently stored time on the screen
         */
        void drawTimer() {
            sprite.Draw(iconX, iconY);
            if (currentTime >= 0) {
                LCD.WriteAt(currentTime, iconX + 30, iconY);
            } else {
                LCD.WriteAt(0, iconX + 30, iconY);
            }
        }

        /**
         * Updates this timer's time to parameter time
         */
        void setTime(float time) {
            currentTime = time; // Intentionally truncate
        }
};


/**
 * Class representing both the player and the computer.
 * Stores various attributes specific to each character
 * and allows easy manipulation of those attributes.
 * Referenced https://www.geeksforgeeks.org/cpp/when-do-we-use-initializer-list-in-c/
 * to learn about the initializer list
 * 
 * Written by Eric Dando besides drawHealth()
 */
class Character {
private:
    FEHImage sprite;
    int health;
    int maxHealth;
    // Sprite coordinates based on top left corner
    int xCoordSprite;
    int yCoordSprite;
    // Health coordinates based on center of heart
    int xCoordHealth;
    int yCoordHealth;
    int circleSpacing; // How far to space out this character's hearts
    int isAI;
    int spriteHeight; // Height of this character's image in pixels
    double computerFightSequence[5]; // Contains time between the spawning of each projectile
    int computerProjectileSpawnStatuses[5]; // Contains whether or not each projectile in the computer's
                                            // fight sequence has been spawned

public:
<<<<<<< HEAD
    
    // Function that allows the user to heal one point in a turn
    void heal(int health) {
    
        ++health; // increases health by 1, 
        drawHealth(health);

    }

    void attack(int xCoordSprite, int isAI, int yCoordSprite, int health) {
        int yspot = rand() % 100;
        int xguy = 300;
        int xbrutus = 10;
        
        if(isAI == 1){ // if Guy is attacking (assuming isAI)
            LCD.SetFontColor(YELLOW);
            LCD.DrawCircle(xguy, yspot, 10);
            LCD.SetFontColor(ORANGE);
            LCD.FillCircle(xguy, yspot, 10);
            LCD.Update();
            
            while(xguy > xbrutus){ 
                LCD.Clear();
                
                drawCharacter();
                drawScene();
                drawHealth(health);
                
                xguy = xguy - 3;
                LCD.SetFontColor(YELLOW);
                LCD.DrawCircle(xguy, yspot, 10);
                LCD.SetFontColor(ORANGE);
                LCD.FillCircle(xguy, yspot, 10);
                
                LCD.Update();
                Sleep(0.5);
            }

            if(yCoordSprite = yspot){
                health--;
            }
            else{
                LCD.Clear();
                drawCharacter();
                drawScene();
                drawHealth(health);

                LCD.Update();
            }
            
        }
        else { // if Brutus is attacking
            LCD.SetFontColor(GRAY);
            LCD.DrawCircle(xguy, yspot, 10);
            LCD.SetFontColor(RED);
            LCD.FillCircle(xguy, yspot, 10);

            LCD.Update();

            while(xbrutus < xguy){ 
                LCD.Clear();
                
                drawCharacter();
                drawHealth(health);
                
                xbrutus = xbrutus + 3;
                LCD.SetFontColor(GRAY);
                LCD.DrawCircle(xguy, yspot, 10);
                LCD.SetFontColor(RED);
                LCD.FillCircle(xguy, yspot, 10);
                Sleep(0.5);
                LCD.Update();
            }
            if(yCoordSprite = yspot){
                health--;
            }
            else{
                LCD.Clear();
                drawCharacter();
                drawHealth(health);

                LCD.Update();
            }
        }
    }
    void drawCharacter() {
        sprite.Draw(xCoordSprite, yCoordSprite);
    }
    void drawHealth(int health) {// Draw health circles
=======
    /**
     * Character constructor
     */
    Character(std::string spritePath, int health, int xCoordHealth, int xCoordSprite, 
        int yCoordSprite, int circleSpace, int isAI, int spriteHeight) : 
        sprite(spritePath.c_str()),
        health(health),
        maxHealth(health),
        xCoordSprite(xCoordSprite),
        yCoordSprite(yCoordSprite),
        xCoordHealth(xCoordHealth),
        yCoordHealth(10),
        circleSpacing(circleSpace),
        isAI(isAI),
        spriteHeight(spriteHeight),
        computerProjectileSpawnStatuses({0})
    {}

    /**
     * Draw the character on the screen.
     */
    void drawCharacter() {
        sprite.Draw(xCoordSprite, yCoordSprite);
    }

    /**
     * Draw health circles for this character.
     * 
     * Written by Sean Cartinella
     */
    void drawHealth() {
>>>>>>> f5befee6c28c2254c032b3be39fa701f9165d9d4
        int dx = 0;
        int outerRadius = 9;
        int innerRadius = 7;
        for (int i = 0; i < health; i++){
<<<<<<< HEAD
                std::cout << dx;
=======
>>>>>>> f5befee6c28c2254c032b3be39fa701f9165d9d4
                LCD.SetFontColor(BLACK); // set outer edge (BLACK)
                LCD.FillCircle(xCoordHealth + dx, yCoordHealth, outerRadius);
                LCD.SetFontColor(RED); // set inner circle (RED)
                LCD.FillCircle(xCoordHealth + dx, yCoordHealth, innerRadius);
                dx += circleSpacing;
        }
    }

    /**
     * Generate 5 random numbers between 1 and 3 for times the computer will
     * launch projectiles.
     */
    void generateFightSequence() {
        for (int i = 0; i < 5; i++) {
            computerFightSequence[i] = Random.RandInt() / 16383.5 + 1;
        }
    }


    /**
     * Returns whether or not the projectile at the index i in 
     * computerProjectileSpawnStatuses has been spawned.
     */
    int projectileIsSpawned(int i) {
        return computerProjectileSpawnStatuses[i];
    }

    /**
     * Updates computerProjectileSpawnStatuses at index i to
     * status.
     */
    void setProjectileSpawnStatus(int i, int status) {
        computerProjectileSpawnStatuses[i] = status;
    }

    /**
     * Resets all projectile computer projectile spawn
     * statuses to 0.
     */
    void resetProjectileSpawnStatus() {
        for (int i = 0; i < 5; i++) {
            computerProjectileSpawnStatuses[i] = 0;
        }
    }

    // Getters and setters for various fields

    int getSpriteHeight() {
        return spriteHeight;
    }

    int getXCoordSpite() {
        return xCoordSprite;
    }

    int getYCoordSpite() {
        return yCoordSprite;
    }

    void setXCoordSprite(int newXCoord) {
        xCoordSprite = newXCoord;
    }

    void setYCoordSprite(int newYCoord) {
        yCoordSprite = newYCoord;
    }
    
    int getHealth() {
        return health;
    }
    
    void setHealth(int newHealth) {
        health = newHealth;
    }

    // Intentionally truncates fight sequence times so projectiles
    // spawn in batches (yes, this was initially a bug).
    int getFightTime(int i) {
        return computerFightSequence[i];
    }

    int getMaxHealth() {
        return maxHealth;
    }
};

/**
 * Represents a projectile shot by the player
 * or computer.
 * 
 * Written by Eric Dando
 */
class Projectile {
    private:
    int xCoord;
    int yCoord;
    int AIStatus; // Whether or not the computer shot this projectile
    FEHImage sprite;
    int isHidden; // Whether or not this projectile should be rendered

<<<<<<< HEAD
void drawScene() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    background.Draw(0, 0);
    Character brutus("images/brutus.png", 5, 10, 1, 73, 18, 0);
    Character guyFieri("images/guyfieri.png", 5, 308, 250, 64, -18, 1);
    brutus.drawCharacter();
    guyFieri.drawCharacter();
    brutus.drawHealth(5);
    guyFieri.drawHealth(5);
    FEHIcon::Icon fightButton;
    FEHIcon::Icon healButton;
    fightButton.SetProperties("FIGHT", 86, 184, 68, 30, WHITE, WHITE);
    healButton.SetProperties("HEAL", 166, 184, 68, 30, WHITE, WHITE);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(86, 184, 68, 30);
    LCD.FillRectangle(166, 184, 68, 30);
    fightButton.Draw();
    healButton.Draw();
=======
    /**
     * Projectile constructor
     */
    public:
    Projectile(int xCoord, int yCoord, int isAI):
            xCoord(xCoord),
            yCoord(yCoord),
            AIStatus(isAI),
            isHidden(0)
        {
            // Change the projectile sprite based on who shot it
            if (isAI) {
                sprite.Open("images/computerProjectile.png");
            } else {
                sprite.Open("images/playerProjectile.png"); // Generated using PLACEHOLDER
            }
        }
>>>>>>> f5befee6c28c2254c032b3be39fa701f9165d9d4

        /**
         * Returns whether or not this projectile is on screen
         * based on its top left corner
         */
        int isOnScreen() {
            return getXCoord() > -38 && getXCoord() < 320;
        }

        /**
         * Draws this projectile
         */
        void drawProjectile() {
            sprite.Draw(xCoord, yCoord);
        }

        // Getters and setters for various fields

        int getXCoord() {
            return xCoord;
        }
        int getYCoord() {
            return yCoord;
        }
        void setXCoord(int newXCoord) {
            xCoord = newXCoord;
        }
        void setYCoord(int newYCoord) {
            yCoord = newYCoord;
        }
        int isAI() {
            return AIStatus;
        }
        void hide() {
            isHidden = 1;
        }
        void unhide() {
            isHidden = 0;
        }
        int getIsHidden() {
            return isHidden;
        }
};

/**
 * Controller for the main game. Contains variables
 * and functions needed for core game loop.
 * 
 * Referenced https://www.w3schools.com/cpp/cpp_vectors.asp
 * to learn about vectors
 * 
 * Written by Eric Dando
 */
class MainGameController {
    private:
        Character player, computer;
        int displayButtons; // Whether the Fight and Heal buttons should be displayed
        float currentTime; // Time for the player to pick a button
        FEHIcon::Icon fightButton, healButton;
        Timer timer;
        std::vector<Key> upKeys; // Contains all keys the player can press to move up
        std::vector<Key> downKeys; // Contains all keys the player can press to move down
        std::vector<Projectile> projectiles; // Dynamic list containing all of the spawned projectiles for the current turn
        int projectilesOnScreen; // Whether any projectiles are on screen
        int computerDirection; // Direction the computer should move in (1 = up, 0 = down)

    public:
        /**
         * Constructor for MainGameController object.
         */
        MainGameController():
            player("images/brutus.png", 5, 10, 1, 73, 18, 0, 94), // Generated with Gemini
            computer("images/guyfieri.png", 5, 308, 250, 64, -18, 1, 111), // Generated with Gemini
            displayButtons(true),
            timer("images/timer.png")   // https://img.itch.zone/aW1nLzIwMzM5NTEwLnBuZw==/315x250%23c/xEvBVM.png
        {
            upKeys = {KEY_UP, KEY_W};
            downKeys = {KEY_DOWN, KEY_S};
        }

        /**
         * Runs the main loop of the game including the player
         * and computer fight sequences.
         */
        void mainGameLoop() {
            // Begin 15 second timer
            double startTime = TimeNow();
            displayButtons = 1;
            float x, y;
            computer.generateFightSequence();
            currentTime = 15 - (TimeNow() - startTime);
            timer.setTime(currentTime);
            while (!isGameOver()) {
                renderFrame(player, computer);
                int userClicked = LCD.Touch(&x, &y, false);
                // Respond to the user clicking the Fight or Heal button
                if (fightButton.Pressed(x, y, 0) == 1 && userClicked) {
                    displayButtons = 0;
                    projectilesOnScreen = 0;
                    randomizeInitialMovementDirection(); // For the computer
                    playerFightSequence();
                    if (isGameOver()) {
                        totalWins++;
                        break;
                    }
                    projectiles.empty();
                    projectilesOnScreen = 0;
                    // Computer Fight Sequence
                    randomizeInitialMovementDirection();
                    computerFightSequence();
                    if (isGameOver()) {
                        totalLosses++;
                        break;
                    }
                    computer.generateFightSequence(); // Generate new projectile timings for next time computer fights
                    projectiles.empty();
                    projectilesOnScreen = 0;
                    displayButtons = 1;
                    startTime = TimeNow(); // Reset timer
                    player.setYCoordSprite(73); // Reset player position
                } else if (healButton.Pressed(x, y, 0) == 1 && userClicked) {
                    displayButtons = 0;
                    // Heal the player if they don't have max health
                    if (player.getHealth() < player.getMaxHealth()) {
                        player.setHealth(player.getHealth() + 1);
                        totalHealthHealed++;
                    }
                    // Run the computer's fight sequence
                    randomizeInitialMovementDirection();
                    computerFightSequence();
                    if (isGameOver()) {
                        totalLosses++;
                        break;
                    }
                    displayButtons = 1;
                    startTime = TimeNow(); // Reset the timer
                    player.setYCoordSprite(73); // Reset player position
                }
                // Start computer fight sequence if player doesn't
                // click a button in time
                if (currentTime <= 0) {
                    displayButtons = 0;
                    randomizeInitialMovementDirection();
                    computerFightSequence();
                    if (isGameOver()) {
                        totalLosses++;
                        break;
                    }
                    displayButtons = 1;
                    startTime = TimeNow();
                    player.setYCoordSprite(73);
                }
                // Update timer
                currentTime = 15 - (TimeNow() - startTime);
                timer.setTime(currentTime);
            }
        }

        /**
         * Returns whether the player or computer have lost all their health.
         */
        int isGameOver() {
            return player.getHealth() <= 0 || computer.getHealth() <= 0;
        }

        /**
         * Clears the game screen and renders every object that should currently
         * be on the screen. Runs at 60 FPS 
         */
        void renderFrame(Character player, Character computer) {
            // Clear the screen
            LCD.Clear();
            LCD.SetFontColor(WHITE);
            // Draw all objects that should be on screen
            background.Draw(0, 0);
            player.drawCharacter();
            computer.drawCharacter();
            player.drawHealth();
            computer.drawHealth();
            timer.drawTimer();
            for (int i = 0; i < projectiles.size(); i++) {
                if (projectiles[i].isOnScreen() && !projectiles[i].getIsHidden()) {
                    projectiles[i].drawProjectile();
                }
            }
            if (displayButtons) {
                fightButton.SetProperties("FIGHT", 86, 184, 68, 30, WHITE, WHITE);
                healButton.SetProperties("HEAL", 166, 184, 68, 30, WHITE, WHITE);
                LCD.SetFontColor(BLACK);
                LCD.FillRectangle(86, 184, 68, 30);
                LCD.FillRectangle(166, 184, 68, 30);
                fightButton.Draw();
                healButton.Draw();
            }
            LCD.Update();
            Sleep(0.016); // 60 FPS
        }

        /**
         * Allows the player to move and gives them 4 seconds to shoot up
         * to 2 projectiles at the computer.
         */
        void playerFightSequence() {
            double fightStartTime = TimeNow();
            double fightCurrentTime = 4 - (TimeNow() - fightStartTime);
            int isSpaceStillPressed = 0; // Prevents projectiles from being shot multiple times when the user holds the spacebar
            timer.setTime(fightCurrentTime);
            int numProjectiles = 0;
            // Runs this fight sequence until the timer is up and no projectiles are on the screen
            while (fightCurrentTime > 0 || projectilesOnScreen) {
                // Spawns a projectile from the player if they hit spacebar
                if (Keyboard.isPressed(KEY_SPACE) && !isSpaceStillPressed && fightCurrentTime > 0) {
                    isSpaceStillPressed = 1;
                } else if (!Keyboard.isPressed(KEY_SPACE) && isSpaceStillPressed && fightCurrentTime > 0 && numProjectiles < 2) {
                    isSpaceStillPressed = 0;
                    projectiles.push_back(Projectile(106, player.getYCoordSpite() + (player.getSpriteHeight() / 2), 0));
                    numProjectiles++;
                }
                // Move both the player and computer
                respondToKeyboard();
                updateComputerPosition();
                // Update the time and projectile positions
                fightCurrentTime = 3 - (TimeNow() - fightStartTime);
                timer.setTime(fightCurrentTime);
                projectilesOnScreen = 0;
                updateProjectiles();
                renderFrame(player, computer);
            }
        }

        /**
         * Moves the computer up or down depending on the initial value of ComputerDirection.
         * Prevents computer from moving off the screen.
         */
        void updateComputerPosition() {
            if (computerDirection) {
                // 1 = up
                computerDirection = !(computer.getYCoordSpite() <= 0); // Updates computerDirection so computer doesn't go off screen
                if (computer.getYCoordSpite() <= 0) {
                    computerDirection = 0;
                } else {
                    computer.setYCoordSprite(computer.getYCoordSpite() - 5);
                }
            } else {
                // 0 = down
                if (computer.getYCoordSpite() >= 129) { // Updates computerDirection so computer doesn't go off screen
                    computerDirection = 1;
                } else {
                    computer.setYCoordSprite(computer.getYCoordSpite() + 5);
                }
            }
        }

        /**
         * Moves the computer up or down depending on the initial value of ComputerDirection
         * and shoots 5 random projectiles at the player.
         */
        void computerFightSequence() {
            int numProjectilesFired = 0;
            double fightStartTime = TimeNow();
            double fightCurrentTime = TimeNow() - fightStartTime;
            while (numProjectilesFired < 5 || projectilesOnScreen) {
                // Spawn any projectiles that need spawning on this frame
                for (int i = 0; i < 5; i++) {
                    if (fightCurrentTime >= computer.getFightTime(i) && !computer.projectileIsSpawned(i)) {
                        int projYCoord = Random.RandInt() / 168.0358974 + 25; // Sets this projectile's y position to a random one on screen
                        projectiles.push_back(Projectile(250, projYCoord, 1));
                        computer.setProjectileSpawnStatus(i, 1);
                        numProjectilesFired++;
                    }
                    
                }
                respondToKeyboard();
                projectilesOnScreen = 0;
                // Move every projectile on screen and check for collision
                updateComputerPosition();
                updateProjectiles();
                fightCurrentTime = TimeNow() - fightStartTime;
                renderFrame(player, computer);
            }
            computer.resetProjectileSpawnStatus();
        }

        /**
         * Move the player up or down if they pressed any of the keys in upKeys or downKeys.
         */
        void respondToKeyboard() {
            if (Keyboard.areAnyPressed(upKeys)) {
                if (player.getYCoordSpite() > 0) {
                    player.setYCoordSprite(player.getYCoordSpite() - 8);
                }
            } else if (Keyboard.areAnyPressed(downKeys)) {
                if (player.getYCoordSpite() < 240 - 94) {
                    player.setYCoordSprite(player.getYCoordSpite() + 8);
                }
            }
        }

        /**
         * Moves all the projectiles currently on the screen and checks to see
         * if any have hit the player or computer.
         */
        void updateProjectiles() {
            for (int i = 0; i < projectiles.size(); i++) {
                Projectile* p = &projectiles[i];
                if ((*p).isOnScreen()) {
                    projectilesOnScreen = 1;
                    int newXCoord;
                    if ((*p).isAI()) {
                        newXCoord = (*p).getXCoord() - 8;
                    } else {
                        newXCoord = (*p).getXCoord() + 8;
                    }
                    (*p).setXCoord(newXCoord);

                    checkProjectileCollision(p);
                }
            }
        }

        /**
         * Gives ~50% chance for the computer to start moving up or down during
         * its attack sequence or the player's attack sequence.
         */
        void randomizeInitialMovementDirection() {
            computerDirection = Random.RandInt() < 16383;
        }

        /**
         * Detect to see if projectile p has hit the computer or player.
         * Remove health, the projectile, and update statistics accordingly.
         */
        void checkProjectileCollision(Projectile* p) {
            if ((*p).getXCoord() <= 58 && ((*p).getYCoord() >= player.getYCoordSpite() 
            && (*p).getYCoord() <= (player.getYCoordSpite() + player.getSpriteHeight()))) {
                (*p).hide();
                (*p).setYCoord(1000); // Prevent projectile from hitting multiple times.
                player.setHealth(player.getHealth() - 1);
            } else if ((*p).getXCoord() >= 251 && ((*p).getYCoord() >= computer.getYCoordSpite() 
            && (*p).getYCoord() <= (computer.getYCoordSpite() + computer.getSpriteHeight()))) {
                (*p).hide();
                (*p).setYCoord(1000); // Prevent projectile from hitting multiple times.
                computer.setHealth(computer.getHealth() - 1);
                totalDamageDealt++;
            }
        }
};

/**
 * Displays the game's home screen and waits for the user
 * to click on a button.
 * 
 * Written by Eric Dando
 */
void displayHomeScreen() {
    LCD.Clear();
    float x, y;
    LCD.SetFontColor(WHITE);
    
    background.Draw(0, 0);
    FEHImage logo("images/homeLogo.png"); // Created with https://www.namedesign.app/italic.html
                                          // and Paint.NET
    logo.Draw(126, 74);

    // Create and display the buttons
    FEHIcon::Icon playButton;
    FEHIcon::Icon instructionsButton;
    FEHIcon::Icon statsButton;
    FEHIcon::Icon creditsButton;
    LCD.SetFontScale(0.5);
    playButton.SetProperties("PLAY", 43, 67, 78, 21, WHITE, WHITE);
    instructionsButton.SetProperties("INSTRUCTIONS", 43, 97, 78, 21, WHITE, WHITE);
    statsButton.SetProperties("STATS", 43, 127, 78, 21, WHITE, WHITE);
    creditsButton.SetProperties("CREDITS", 43, 157, 78, 21, WHITE, WHITE);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(43, 67, 78, 21);
    LCD.FillRectangle(43, 97, 78, 21);
    LCD.FillRectangle(43, 127, 78, 21);
    LCD.FillRectangle(43, 157, 78, 21);
    LCD.Update();
    playButton.Draw();
    instructionsButton.Draw();
    statsButton.Draw();
    creditsButton.Draw();
    LCD.SetFontScale(1.0);

    // Wait for the user to press a button and respond accorrdingly
    int buttonPressed = 0;
    while (!buttonPressed) {
        while (!LCD.Touch(&x, &y));
        while (LCD.Touch(&x, &y));
        if (playButton.Pressed(x, y, 0) == 1) {
            MainGameController game;
            game.mainGameLoop();
            buttonPressed = 1;
        } else if (instructionsButton.Pressed(x, y, 0) == 1) {
            displayInstructions();
            buttonPressed = 1;
        } else if (statsButton.Pressed(x, y, 0) == 1) {
            displayStatistics();
            buttonPressed = 1;
        } else if (creditsButton.Pressed(x, y, 0) == 1) {
            displayCredits();
            buttonPressed = 1;
        }
    }
    
}

/**
 * Displays the statistics screen and waits for the user to
 * return to the home screen.
 * Referenced https://stackoverflow.com/questions/191757/how-to-concatenate-a-stdstring-and-an-int
 * to concatenate the text with the integer statistic.
 * 
 * Written by Eric Dando
 */
void displayStatistics() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Statistics", 0, 1);
    std::string damageDealtText = "Total Damage Dealt: " + std::to_string(totalDamageDealt);
    std::string healthHealedText = "Total Health Healed: " + std::to_string(totalHealthHealed);
    std::string totalWinsText = "Total Wins: " + std::to_string(totalWins);
    std::string totalLossesText = "Total Losses: " + std::to_string(totalLosses);
    LCD.WriteRC(damageDealtText.c_str(), 2, 0);
    LCD.WriteRC(healthHealedText.c_str(), 4, 0);
    LCD.WriteRC(totalWinsText.c_str(), 6, 0);
    LCD.WriteRC(totalLossesText.c_str(), 8, 0);
    drawReturnToMenu();
}

/**
 * Displays the instructions screen and waits for the user to
 * return to the home screen.
 * 
 * Written by Eric Dando
 */
void displayInstructions() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Instructions", 0, 1);
    LCD.SetFontScale(0.5);
    LCD.WriteRC("Help Brutus defeat Guy Fieri to save Sloopy's!", 3, 1);
    LCD.WriteRC("Each turn, choose Fight to attack Guy Fieri, and ", 5, 1);
    LCD.WriteRC("Heal to heal up to your initial health.", 6, 1);

    LCD.WriteRC("When attacking, use the arrow keys to move Brutus", 8, 1);
    LCD.WriteRC("up and down and click to shoot up to 2 projectiles", 9, 1);
    LCD.WriteRC("at Guy Fieri", 10, 1);
    LCD.WriteRC("When healing, Brutus heals a random amount of health", 12, 1);
    LCD.WriteRC("before Guy Fieri attacks.", 13, 1);
    LCD.WriteRC("After you heal or attack, Guy Fieri will attack you.", 15, 1);
    LCD.WriteRC("Use the up and down arrow keys to dodge his", 16, 1);
    LCD.WriteRC("projectiles.", 17, 1);
    LCD.SetFontScale(1.0);
    drawReturnToMenu();
}

/**
 * Displays the credits screen and waits for the user to
 * return to the home screen.
 * 
 * Written by Eric Dando
 */
void displayCredits() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Developed by the mayors", 0, 1);
    LCD.WriteRC("of Flavortown", 1, 1);
    LCD.WriteRC("Eric Dando", 3, 1);
    LCD.WriteRC("Sean Cartinella", 5, 1);
    LCD.WriteRC("Written using OSU's SDP", 7, 1);
    LCD.WriteRC("Simulator", 8, 1);
    LCD.WriteRC("Images created with", 10, 1);
    LCD.WriteRC("Gemini and Paint.NET", 11, 1);
    drawReturnToMenu();
}

/**
 * Draws the Return to Menu button and waits for the
 * user to click it.
 * 
 * Written by Eric Dando
 */
void drawReturnToMenu() {
    FEHIcon::Icon returnToMenu;
    returnToMenu.SetProperties("Return to main menu", 13, 210, 240, 30, GREEN, WHITE);
    returnToMenu.Draw();
    float x, y;
    while (true) {
        while (!LCD.Touch(&x, &y));
        while (LCD.Touch(&x, &y));
        if (returnToMenu.Pressed(x, y, 0)) {
            break;
        }
    }
}

int main() {
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    while (true) {
        displayHomeScreen();
    }
}