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
#include <iostream>
#include <vector>

void displayHomeScreen();
void displayStatistics();
void displayInstructions();
void displayCredits();
void drawReturnToMenu();

FEHImage background("images/gameBackground.png");
int totalDamageDealt = 0;
int totalHealthHealed = 0;
int totalWins = 0;
int totalLosses = 0;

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
        void drawTimer() {
            sprite.Draw(iconX, iconY);
            if (currentTime >= 0) {
                LCD.WriteAt(currentTime, iconX + 30, iconY);
            } else {
                LCD.WriteAt(0, iconX + 30, iconY);
            }
        }

        void setTime(float time) {
            currentTime = time; // Intentionally truncate
        }
};

class Character {
private:
    FEHImage sprite;
    int health;
    int maxHealth;
    int xCoordSprite;
    int yCoordSprite;
    int xCoordHealth;
    int yCoordHealth;
    int circleSpacing;
    int isAI;
    int spriteHeight;
    double computerFightSequence[5]; // Contains time between the spawning of each projectile
    int computerProjectileSpawnStatuses[5];

public:
    // Constructor: initializes the object when created
    Character(std::string spritePath, int health, int xCoordHealth, int xCoordSprite, int yCoordSprite, int circleSpace, int isAI, int spriteHeight) : 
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

    void drawCharacter() {
        sprite.Draw(xCoordSprite, yCoordSprite);
    }
    void drawHealth() {// Draw health circles
        int dx = 0;
        int outerRadius = 9;
        int innerRadius = 7;
        for (int i = 0; i < health; i++){
                LCD.SetFontColor(BLACK); // set outer edge (BLACK)
                LCD.FillCircle(xCoordHealth + dx, yCoordHealth, outerRadius);
                LCD.SetFontColor(RED); // set inner circle (RED)
                LCD.FillCircle(xCoordHealth + dx, yCoordHealth, innerRadius);
                dx += circleSpacing;
        }
    }

    // Generate 5 random numbers between 0.1 and 0.75
    void generateFightSequence() {
        for (int i = 0; i < 5; i++) {
            computerFightSequence[i] = Random.RandInt() / 16383.5 + 1;
            std::cout << computerFightSequence[i] << ", ";
        }
    }

    int getFightTime(int i) {
        return computerFightSequence[i];
    }

    int projectileIsSpawned(int i) {
        return computerProjectileSpawnStatuses[i];
    }

    void setProjectileSpawnStatus(int i, int status) {
        computerProjectileSpawnStatuses[i] = status;
    }

    void resetProjectileSpawnStatus() {
        for (int i = 0; i < 5; i++) {
            computerProjectileSpawnStatuses[i] = 0;
        }
    }
};

class Projectile {
    private:
    int xCoord;
    int yCoord;
    int AIStatus;
    FEHImage sprite;
    int isHidden;

    public:
    Projectile(int xCoord, int yCoord, int isAI):
            xCoord(xCoord),
            yCoord(yCoord),
            AIStatus(isAI),
            isHidden(0)
        {
            if (isAI) {
                sprite.Open("images/computerProjectile.png");
            } else {
                sprite.Open("images/playerProjectile.png");
            }
        }
        int isOnScreen() {
            return getXCoord() > 0 && getXCoord() < 320;
        }
        void drawProjectile() {
            sprite.Draw(xCoord, yCoord);
        }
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

class MainGameController {
    private:
        Character player, computer;
        int displayButtons;
        float currentTime;
        FEHIcon::Icon fightButton, healButton;
        Timer timer;
        std::vector<Key> upKeys;
        std::vector<Key> downKeys;
        std::vector<Projectile> projectiles;
        int projectilesOnScreen;
        int computerDirection;

    public:
        MainGameController():
            player("images/brutus.png", 5, 10, 1, 73, 18, 0, 94),
            computer("images/guyfieri.png", 5, 308, 250, 64, -18, 1, 111),
            displayButtons(true),
            timer("images/timer.png")
        {
            upKeys = {KEY_UP, KEY_W};
            downKeys = {KEY_DOWN, KEY_S};
        }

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
                if (fightButton.Pressed(x, y, 0) == 1 && userClicked) {
                    displayButtons = 0;
                    projectilesOnScreen = 0;
                    randomizeInitialMovementDirection();
                    playerFightSequence();
                    if (isGameOver()) {
                        std::cout << "player won";
                        totalWins++;
                        break;
                    }
                    projectiles.empty();
                    projectilesOnScreen = 0;
                    // Guy Fieri Fight Sequence
                    randomizeInitialMovementDirection();
                    computerFightSequence();
                    if (isGameOver()) {
                        totalLosses++;
                        break;
                    }
                    computer.generateFightSequence();
                    projectiles.empty();
                    projectilesOnScreen = 0;
                    // Keep running this while timer hasn't run out or any projectiles are on the screen
                    displayButtons = 1;
                    startTime = TimeNow();
                    player.setYCoordSprite(73);
                } else if (healButton.Pressed(x, y, 0) == 1 && userClicked) {
                    displayButtons = 0;
                    player.setHealth(player.getHealth() + 1);
                    totalHealthHealed++;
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
                currentTime = 15 - (TimeNow() - startTime);
                timer.setTime(currentTime);
            }
        }

        int isGameOver() {
            return player.getHealth() <= 0 || computer.getHealth() <= 0;
        }

        void renderFrame(Character player, Character computer) {
            LCD.Clear();
            LCD.SetFontColor(WHITE);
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
            Sleep(0.016);
        }

        void playerFightSequence() {
            double fightStartTime = TimeNow();
            double fightCurrentTime = 4 - (TimeNow() - fightStartTime);
            int isSpaceStillPressed = 0;
            timer.setTime(fightCurrentTime);
            int numProjectiles = 0;
            while (fightCurrentTime > 0 || projectilesOnScreen) {
                if (Keyboard.isPressed(KEY_SPACE) && !isSpaceStillPressed && fightCurrentTime > 0) {
                    isSpaceStillPressed = 1;
                } else if (!Keyboard.isPressed(KEY_SPACE) && isSpaceStillPressed && fightCurrentTime > 0 && numProjectiles < 2) {
                    isSpaceStillPressed = 0;
                    projectiles.push_back(Projectile(106, player.getYCoordSpite() + (player.getSpriteHeight() / 2), 0));
                    numProjectiles++;
                }
                respondToKeyboard();
                updateComputerPosition();
                fightCurrentTime = 3 - (TimeNow() - fightStartTime);
                timer.setTime(fightCurrentTime);
                projectilesOnScreen = 0;
                updateProjectiles();
                renderFrame(player, computer);
            }
        }

        void updateComputerPosition() {
            if (computerDirection) {
                // 1 = up
                computerDirection = !(computer.getYCoordSpite() <= 0);
                if (computer.getYCoordSpite() <= 0) {
                    computerDirection = 0;
                } else {
                    computer.setYCoordSprite(computer.getYCoordSpite() - 5);
                }
            } else {
                // 0 = down
                if (computer.getYCoordSpite() >= 129) {
                    computerDirection = 1;
                } else {
                    computer.setYCoordSprite(computer.getYCoordSpite() + 5);
                }
            }
        }

        void computerFightSequence() {
            int numProjectilesFired = 0;
            double fightStartTime = TimeNow();
            double fightCurrentTime = TimeNow() - fightStartTime;
            while (numProjectilesFired < 5 || projectilesOnScreen) {
                // Spawn any projectiles that need spawning on this frame
                for (int i = 0; i < 5; i++) {
                    if (fightCurrentTime >= computer.getFightTime(i) && !computer.projectileIsSpawned(i)) {
                        int projYCoord = Random.RandInt() / 168.0358974 + 25;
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
                (*p).setYCoord(1000);
                player.setHealth(player.getHealth() - 1);
            } else if ((*p).getXCoord() >= 251 && ((*p).getYCoord() >= computer.getYCoordSpite() 
            && (*p).getYCoord() <= (computer.getYCoordSpite() + computer.getSpriteHeight()))) {
                (*p).hide();
                (*p).setYCoord(1000);
                computer.setHealth(computer.getHealth() - 1);
                totalDamageDealt++;
            }
        }
};

void displayHomeScreen() {
    LCD.Clear();
    float x, y;
    LCD.SetFontColor(WHITE);
    
    background.Draw(0, 0);
    FEHImage logo("images/homeLogo.png");
    logo.Draw(126, 74);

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

    int buttonPressed = 0;
    while (!buttonPressed) {
        std::cout << "buttonPressed = " << buttonPressed;
        while (!LCD.Touch(&x, &y));
        while (LCD.Touch(&x, &y));
        if (playButton.Pressed(x, y, 0) == 1) {
            MainGameController game;
            game.mainGameLoop();
            std::cout << "game is over";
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

void displayStatistics() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Statistics", 0, 1);
    std::string damageDealtText = "Total Damage Dealt: " + std::to_string(totalDamageDealt);
    std::string healthHealedText = "Total Health Healed: " + std::to_string(totalHealthHealed);
    std::string totalWinsText = "Total Wins: " + std::to_string(totalWins);
    std::string totalLossesText = "Total Losses: " + std::to_string(totalLosses);
    std::cout << damageDealtText << healthHealedText << totalWinsText << totalLossesText;
    LCD.WriteRC(damageDealtText.c_str(), 2, 0);
    LCD.WriteRC(healthHealedText.c_str(), 4, 0);
    LCD.WriteRC(totalWinsText.c_str(), 6, 0);
    LCD.WriteRC(totalLossesText.c_str(), 8, 0);
    drawReturnToMenu();

}

void displayInstructions() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Instructions", 0, 1);
    LCD.SetFontScale(0.5);
    LCD.WriteRC("Help Brutus defeat Guy Fieri to save Sloopy's!", 3, 1);
    LCD.WriteRC("Each turn, choose Fight to attack Guy Fieri, and ", 5, 1);
    LCD.WriteRC("Heal to heal your health.", 6, 1);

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

void displayCredits() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteRC("Developed by the mayors", 0, 1);
    LCD.WriteRC("of Flavortown", 1, 1);
    LCD.WriteRC("Eric Dando", 3, 1);
    LCD.WriteRC("Sean Cartinella", 5, 1);
    LCD.WriteRC("Created using OSU's SDP", 8, 1);
    LCD.WriteRC("Simulator", 9, 1);
    drawReturnToMenu();
}

void drawReturnToMenu() {
    FEHIcon::Icon returnToMenu;
    returnToMenu.SetProperties("Return to main menu", 13, 205, 240, 30, GREEN, WHITE);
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
        // Never end
    }
    return 0;
}