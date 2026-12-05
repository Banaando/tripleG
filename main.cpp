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
#include <iostream>
#include <vector>

void displayHomeScreen();
void displayStatistics();
void displayInstructions();
void displayCredits();
void drawReturnToMenu();

FEHImage background("images/homeBackground.png");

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
        spriteHeight(spriteHeight)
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
    
    // Function that allows the user to heal one point in a turn
    void heal() {
        if (health < maxHealth) {
            health++;
        }
        drawHealth();

    }

    // void fight() {
    //     int yspot = rand() % 100;
    //     int xguy = 300;
    //     int xbrutus = 10;
    //     if (isAI) { // Player is attacking

    //     } else {    // Computer is attacking

    //     }
        
    //     if(isAI == 1){ // if Guy is attacking (assuming isAI)
    //         LCD.SetFontColor(YELLOW);
    //         LCD.DrawCircle(xguy, yspot, 10);
    //         LCD.SetFontColor(ORANGE);
    //         LCD.FillCircle(xguy, yspot, 10);
    //         LCD.Update();
            
    //         while(xguy > xbrutus){ 
    //             LCD.Clear();
                
    //             drawCharacter();
    //             drawHealth();
                
    //             xguy = xguy - 3;
    //             LCD.SetFontColor(YELLOW);
    //             LCD.DrawCircle(xguy, yspot, 10);
    //             LCD.SetFontColor(ORANGE);
    //             LCD.FillCircle(xguy, yspot, 10);
                
    //             LCD.Update();
    //             Sleep(0.5);
    //         }

    //         if(yCoordSprite = yspot){
    //             health--;
    //         }
    //         else{
    //             LCD.Clear();
    //             drawCharacter();
    //             drawHealth();

    //             LCD.Update();
    //         }
            
    //     }
    //     else { // if Brutus is attacking
    //         LCD.SetFontColor(GRAY);
    //         LCD.DrawCircle(xguy, yspot, 10);
    //         LCD.SetFontColor(RED);
    //         LCD.FillCircle(xguy, yspot, 10);

    //         LCD.Update();

    //         while(xbrutus < xguy){ 
    //             LCD.Clear();
                
    //             drawCharacter();
    //             drawHealth();
                
    //             xbrutus = xbrutus + 3;
    //             LCD.SetFontColor(GRAY);
    //             LCD.DrawCircle(xguy, yspot, 10);
    //             LCD.SetFontColor(RED);
    //             LCD.FillCircle(xguy, yspot, 10);
    //             Sleep(0.5);
    //             LCD.Update();
    //         }
    //         if(yCoordSprite = yspot){
    //             health--;
    //         }
    //         else{
    //             LCD.Clear();
    //             drawCharacter();
    //             drawHealth();

    //             LCD.Update();
    //         }
    //     }
    // }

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
};

class Projectile {
    private:
    int xCoordProjectile;
    int yCoordProjectile;
    int AIStatus;
    FEHImage sprite;

    public:
    Projectile(int xCoordProjectile, int yCoordProjectile, int isAI):
            xCoordProjectile(xCoordProjectile),
            yCoordProjectile(yCoordProjectile),
            AIStatus(isAI)
        {
            if (isAI) {
                sprite.Open("images/computerProjectile.png");
            } else {
                sprite.Open("images/playerProjectile.png");
            }
        }
        int isOnScreen() {
            return getXCoordProjectile() > 0 && getXCoordProjectile() < 320;
        }
        void drawProjectile() {
            sprite.Draw(xCoordProjectile, yCoordProjectile);
        }
        int getXCoordProjectile() {
            return xCoordProjectile;
        }
        int getYCoordProjectile() {
            return yCoordProjectile;
        }
        void setXCoordProjectile(int newXCoordProjectile) {
            xCoordProjectile = newXCoordProjectile;
            std::cout << xCoordProjectile;
        }
        void setYCoordProjectile(int newYCoordProjectile) {
            yCoordProjectile = newYCoordProjectile;
        }
        int isAI() {
            return AIStatus;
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
            int showButtons = 1;
            float x, y;
            currentTime = 15 - (TimeNow() - startTime);
            timer.setTime(currentTime);
            while (currentTime > 0) {
                renderFrame(player, computer, showButtons);
                int userClicked = LCD.Touch(&x, &y, false);
                if (fightButton.Pressed(x, y, 0) == 1 && userClicked) {
                    std::cout << "fight button pressed";
                    showButtons = 0;
                    double fightStartTime = TimeNow();
                    double fightCurrentTime = 4 - (TimeNow() - fightStartTime);
                    int isSpaceStillPressed = 0;
                    timer.setTime(fightCurrentTime);
                    int projectilesOnScreen = 0;
                    while (fightCurrentTime > 0 || projectilesOnScreen) {
                        if (Keyboard.isPressed(KEY_SPACE) && !isSpaceStillPressed && fightCurrentTime > 0) {
                            isSpaceStillPressed = 1;
                        } else if (!Keyboard.isPressed(KEY_SPACE) && isSpaceStillPressed && fightCurrentTime > 0) {
                            isSpaceStillPressed = 0;
                            projectiles.push_back(Projectile(106, player.getYCoordSpite() + (player.getSpriteHeight() / 2), 0));
                        } else if (Keyboard.areAnyPressed(upKeys)) {
                            player.setYCoordSprite(player.getYCoordSpite() - 3);
                        } else if (Keyboard.areAnyPressed(downKeys)) {
                            player.setYCoordSprite(player.getYCoordSpite() + 3);
                        } 
                        fightCurrentTime = 3 - (TimeNow() - fightStartTime);
                        timer.setTime(fightCurrentTime);
                        projectilesOnScreen = 0;
                        for (int i = 0; i < projectiles.size(); i++) {
                            Projectile* p = &projectiles[i];
                            if ((*p).isOnScreen()) {
                                projectilesOnScreen = 1;
                                int newXCoord;
                                if ((*p).isAI()) {
                                    newXCoord = (*p).getXCoordProjectile() - 5;
                                } else {
                                    newXCoord = (*p).getXCoordProjectile() + 5;
                                }
                                (*p).setXCoordProjectile(newXCoord);

                                // Detect to see if a projectile has hit the computer or player and remove health + projectile accordingly
                                
                            }
                        }
                        
                        renderFrame(player, computer, showButtons);
                    }
                    // Keep running this while timer hasn't run out or any projectiles are on the screen
                    showButtons = 1;
                    startTime = TimeNow();
                    player.setYCoordSprite(73);
                } else if (healButton.Pressed(x, y, 0) == 1 && userClicked) {
                    // Give player vertical control over their character
                    // Make computer shoot 3 projectiles
                    // If the projectile hits the player, decrease their health by 1 and remove the projectile
                    // Keep running this while timer hasn't run out or any projectiles are on the screen
                }
                currentTime = 15 - (TimeNow() - startTime);
                timer.setTime(currentTime);
            }
            // Run the same fight sequence as in the else if statement
        }

        void renderFrame(Character player, Character computer, int displayButtons) {
            LCD.Clear();
            LCD.SetFontColor(WHITE);
            background.Draw(0, 0);
            player.drawCharacter();
            computer.drawCharacter();
            player.drawHealth();
            computer.drawHealth();
            timer.drawTimer();
            for (int i = 0; i < projectiles.size(); i++) {
                if (projectiles[i].isOnScreen()) {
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
        while (!LCD.Touch(&x, &y));
        while (LCD.Touch(&x, &y));
        if (playButton.Pressed(x, y, 0) == 1) {
            MainGameController game;
            game.mainGameLoop();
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
    LCD.WriteRC("Total Damage Dealt: 0", 2, 0);
    LCD.WriteRC("Total Health Healed: 0", 4, 0);
    LCD.WriteRC("Total Wins: 0", 6, 0);
    LCD.WriteRC("Total Losses: 0", 8, 0);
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
    LCD.WriteRC("up and down and click to shoot a projectile at Guy ", 9, 1);
    LCD.WriteRC("Fieri", 10, 1);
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
            displayHomeScreen();
        }
    }
}

int main() {
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    displayHomeScreen();
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}