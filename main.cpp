#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>

const int X = 10;
const int Y = 10;
const char HERO_CODE = 206;
const char BULLET_CODE = '^';
const char ALIEN_CODE = 'A';

using namespace std;

struct Hero {
    char code;
    int posx;
    int posy;
    int vidas;
};

struct Bullet {
    int posx;
    int posy;
    bool active;
};

struct Alien {
    int posx;
    int posy;
    bool active;
};

void init(char world[][Y], Hero &link, vector<Alien> &aliens) {
    link.code = HERO_CODE;
    link.posx = X - 1;
    link.posy = Y / 2;
    link.vidas = 3;

    for (int i = 0; i < X; i++) {
        for (int j = 0; j < Y; j++) {
            world[i][j] = ' ';
        }
    }

    // Initialize aliens at different coordinates
    aliens.clear();
    Alien alien1 = {1, 2, true};
    Alien alien2 = {1, 5, true};
    Alien alien3 = {2, 3, true};
    Alien alien4 = {2, 7, true};
    aliens.push_back(alien1);
    aliens.push_back(alien2);
    aliens.push_back(alien3);
    aliens.push_back(alien4);

    // Place hero and aliens in the world
    world[link.posx][link.posy] = link.code;
    for (const auto &alien : aliens) {
        if (alien.active) {
            world[alien.posx][alien.posy] = ALIEN_CODE;
        }
    }
}

void paint(char world[][Y], Hero link, const vector<Bullet> &bullets, const vector<Alien> &aliens) {
    system("cls");
    cout << endl << endl;

    // Create a copy of the world to display
    char display[X][Y];
    for (int i = 0; i < X; i++) {
        for (int j = 0; j < Y; j++) {
            display[i][j] = world[i][j];
        }
    }

    // Place bullets in display
    for (const auto &bullet : bullets) {
        if (bullet.active) {
            display[bullet.posx][bullet.posy] = BULLET_CODE;
        }
    }

    // Place aliens in display
    for (const auto &alien : aliens) {
        if (alien.active) {
            display[alien.posx][alien.posy] = ALIEN_CODE;
        }
    }

    // Place hero in display
    display[link.posx][link.posy] = link.code;

    // Print the game board
    for (int i = 0; i < X; i++) {
        cout << "\t";
        for (int j = 0; j < Y; j++) {
            cout << display[i][j] << " ";
        }
        cout << endl;
    }

    // Display lives panel
    cout << endl;
    cout << "\tLives: ";
    for (int i = 0; i < link.vidas; i++) {
        cout << char(3) << " "; // Heart symbol for lives
    }
    cout << endl;
    cout << "\tSPACE INVADERS" << endl;
}

void moveHero(char key, char world[][Y], Hero &link) {
    // Clear hero's current position
    world[link.posx][link.posy] = ' ';

    if (key == 75 && link.posy > 0) { // Left arrow
        link.posy--;
    }
    if (key == 77 && link.posy < Y - 1) { // Right arrow
        link.posy++;
    }

    // Update hero's position
    world[link.posx][link.posy] = link.code;
}

void shootBullet(vector<Bullet> &bullets, Hero link) {
    Bullet bullet = {link.posx - 1, link.posy, true};
    bullets.push_back(bullet);
}

void updateBullets(char world[][Y], vector<Bullet> &bullets, vector<Alien> &aliens, Hero &link) {
    for (auto &bullet : bullets) {
        if (!bullet.active) continue;

        // Clear bullet's current position
        if (world[bullet.posx][bullet.posy] == BULLET_CODE) {
            world[bullet.posx][bullet.posy] = ' ';
        }

        // Move bullet up
        bullet.posx--;

        // Check if bullet is out of bounds
        if (bullet.posx < 0) {
            bullet.active = false;
            continue;
        }

        // Check for collision with aliens
        for (auto &alien : aliens) {
            if (alien.active && bullet.posx == alien.posx && bullet.posy == alien.posy) {
                bullet.active = false;
                alien.active = false;
                world[alien.posx][alien.posy] = ' ';
                break;
            }
        }
    }

    // Remove inactive bullets
    bullets.erase(
        remove_if(bullets.begin(), bullets.end(), [](const Bullet &b) { return !b.active; }),
        bullets.end()
    );
}

void updateAliens(char world[][Y], vector<Alien> &aliens, Hero &link) {
    static int moveCounter = 0;
    moveCounter++;
    if (moveCounter % 10 != 0) return; // Move aliens every 10 ticks

    for (auto &alien : aliens) {
        if (!alien.active) continue;

        // Clear alien's current position
        world[alien.posx][alien.posy] = ' ';

        // Move alien down
        alien.posx++;

        // Check if alien reaches hero's row
        if (alien.posx == link.posx && alien.posy == link.posy) {
            link.vidas--;
            alien.active = false;
            if (link.vidas <= 0) {
                system("cls");
                cout << "\tGAME OVER" << endl;
                exit(0);
            }
        }
    }

    // Update alien positions in world
    for (const auto &alien : aliens) {
        if (alien.active) {
            world[alien.posx][alien.posy] = ALIEN_CODE;
        }
    }

    // Check if all aliens are defeated
    bool allDefeated = true;
    for (const auto &alien : aliens) {
        if (alien.active) {
            allDefeated = false;
            break;
        }
    }
    if (allDefeated) {
        system("cls");
        cout << "\tYOU WIN!" << endl;
        exit(0);
    }
}

void timer(char world[][Y], Hero &link, vector<Bullet> &bullets, vector<Alien> &aliens) {
    char key;
    while (true) {
        paint(world, link, bullets, aliens);

        if (_kbhit()) {
            key = _getch();
            if (key == 75 || key == 77) { // Left or Right arrow
                moveHero(key, world, link);
            }
            if (key == 32) { // Spacebar to shoot
                shootBullet(bullets, link);
            }
            if (key == 27) { // ESC to exit
                break;
            }
        }

        updateBullets(world, bullets, aliens, link);
        updateAliens(world, aliens, link);

        Sleep(100);
    }
}

int main() {
    char world[X][Y];
    Hero link;
    vector<Bullet> bullets;
    vector<Alien> aliens;

    init(world, link, aliens);
    timer(world, link, bullets, aliens);

    return 0;
}