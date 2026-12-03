/************************************************/
/* Name: Eric Dando & Sean Cartinella           */
/* File: main.cpp                               */
/* Date: 11/30/26                               */
/* Instructor: Ethan Joll 12:40                 */
/************************************************/

#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHImages.h"

void displayHomeScreen();
void displayStatistics();
void displayInstructions();
void displayCredits();
void drawScene();
void drawReturnToMenu();

class Character {
private:
    // Data members (variables) - private by default
    FEHImage sprite;
    int isAI;
    int health;
    int xCoordHealth;
    int xCoordSprite;
    int yCoordSprite;
    int maxHealth;
    int circleSpacing;

public:
    
    // Function that allows the user to heal one point in a turn
    void heal() {
    
        ++health; // increases health by 1, 
        drawHealth();

    }

    void attack(int xCoordSprite, int isAI, int health, int circleSpace, int xCoordHealth, int yCoordSprite) {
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
                drawHealth(circleSpace, health, xCoordHealth);
                
                xguy = xguy - 3;
                LCD.SetFontColor(YELLOW);
                LCD.DrawCircle(xguy, yspot, 10);
                LCD.SetFontColor(ORANGE);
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
                drawHealth(circleSpace, health, xCoordHealth);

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
                drawHealth(circleSpace, health, xCoordHealth);
                
                xbrutus = xbrutus + 3;
                LCD.SetFontColor(GRAY);
                LCD.DrawCircle(xguy, yspot, 10);
                LCD.SetFontColor(RED);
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
                drawHealth(circleSpace, health, xCoordHealth);

                LCD.Update();
            }
        }
    }
    void drawCharacter() {
        sprite.Draw(xCoordSprite, yCoordSprite);
    }
    void drawHealth() {// Draw health circles
        int dx = 0;
        int outerRadius = 9;
        int innerRadius = 7;
        for (int i = 0; i < maxHealth; i++){
                std::cout << dx;
                LCD.SetFontColor(BLACK); // set outer edge (BLACK)
                LCD.DrawCircle(xCoordHealth + dx, 10, outerRadius);
                LCD.FillCircle(xCoordHealth + dx, 10, outerRadius);
                LCD.SetFontColor(RED); // set inner circle (RED)
                LCD.DrawCircle(xCoordHealth + dx, 10, innerRadius);
                LCD.FillCircle(xCoordHealth + dx, 10, innerRadius);
                dx += circleSpacing;
                LCD.Update();
        }
    }
    // Constructor: initializes the object when created
    Character(std::string spritePath, int health, int xCoordHealth, int xCoordSprite, int yCoordSprite, int circleSpace, int isAI) : 
        sprite(spritePath.c_str())
    {
        this->health = health;
        this->xCoordHealth = xCoordHealth;
        this->xCoordSprite = xCoordSprite;
        this->isAI = isAI;
        this->maxHealth = health;
        this->circleSpacing = circleSpace;
        this->yCoordSprite = yCoordSprite;
    }

};

FEHImage background("images/homeBackground.png");

void drawScene() {
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    background.Draw(0, 0);
    Character brutus("images/brutus.png", 5, 10, 1, 73, 18, 0);
    Character guyFieri("images/guyfieri.png", 5, 308, 250, 64, -18, 1);
    brutus.drawCharacter();
    guyFieri.drawCharacter();
    brutus.drawHealth();
    guyFieri.drawHealth();
    FEHIcon::Icon fightButton;
    FEHIcon::Icon healButton;
    fightButton.SetProperties("FIGHT", 86, 184, 68, 30, WHITE, WHITE);
    healButton.SetProperties("HEAL", 166, 184, 68, 30, WHITE, WHITE);
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(86, 184, 68, 30);
    LCD.FillRectangle(166, 184, 68, 30);
    fightButton.Draw();
    healButton.Draw();

    // timer.draw();
    // timer.startCountdown;
    // // Wait for user to click
    // if (fight button clicked) {
    //     brutus.fight();
    // } else {
    //     brutus.heal();
    // }

}

void displayHomeScreen() {
    LCD.Clear();
    int x, y;
    LCD.SetFontColor(WHITE);
    
    background.Draw(0, 0);
    FEHImage logo("images/homeLogo.png");
    logo.Draw(126, 74);

    char button_labels[4][20] = {"Start Game", "Statistics", "Instructions", "Credits"};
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

    while (!LCD.Touch(&x, &y));
    while (LCD.Touch(&x, &y));
    if (playButton.Pressed(x, y, 0) == 1) {
        drawScene();
    } else if (instructionsButton.Pressed(x, y, 0) == 1) {
        displayInstructions();
    } else if (statsButton.Pressed(x, y, 0) == 1) {
        displayStatistics();
    } else if (creditsButton.Pressed(x, y, 0) == 1) {
        displayCredits();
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
    int x, y;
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