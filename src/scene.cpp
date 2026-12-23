#include "../include/scene.h"

#include <cstdlib>
#include <ctime>

std::vector<Person> leftMen;
std::vector<Person> leftWomen;
std::vector<Person> rightMen;
std::vector<Person> rightWomen;
std::vector<Line> leftLines;
std::vector<Line> rightLines;

const int LEVELS = 10;
const float SPACING = 0.9f;
const float START_Y = -4.0f;

void buildScene() {
    leftMen.clear();
    leftWomen.clear();
    rightMen.clear();
    rightWomen.clear();
    leftLines.clear();
    rightLines.clear();
    srand((unsigned)time(NULL));

    const float leftMenX = -14.0f;
    const float leftWomenX = -9.0f;
    const float rightMenX = 1.0f;
    const float rightWomenX = 6.0f;

    for (int i = 0; i < LEVELS; ++i) {
        const float y = START_Y + i * SPACING;

        Person lm;
        lm.x = leftMenX; lm.y = y; lm.z = 0.0f; lm.level = i; lm.colorType = 0;
        leftMen.push_back(lm);

        Person lw;
        lw.x = leftWomenX; lw.y = y; lw.z = 0.0f; lw.level = i; lw.colorType = 1;
        leftWomen.push_back(lw);

        Person rm;
        rm.x = rightMenX; rm.y = y; rm.z = 0.0f; rm.level = i; rm.colorType = 2;
        rightMen.push_back(rm);

        Person rw;
        rw.x = rightWomenX; rw.y = y; rw.z = 0.0f; rw.level = i; rw.colorType = 1;
        rightWomen.push_back(rw);
    }

    for (int i = 0; i < LEVELS; ++i) {
        int targets[3];
        int count = 0;
        targets[count++] = i;
        if (i + 1 < LEVELS) targets[count++] = i + 1;
        if (i - 1 >= 0) targets[count++] = i - 1;

        for (int k = 0; k < count; ++k) {
            Line l;
            l.x1 = leftMen[i].x;
            l.y1 = leftMen[i].y;
            l.z1 = leftMen[i].z;
            l.x2 = leftWomen[targets[k]].x;
            l.y2 = leftWomen[targets[k]].y;
            l.z2 = leftWomen[targets[k]].z;
            l.colorType = 0;
            leftLines.push_back(l);
        }
    }

    const int topLevels[3] = { LEVELS - 1, LEVELS - 2, LEVELS - 3 };
    for (int i = 0; i < LEVELS; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int t = topLevels[j];
            Line l;
            l.x1 = rightWomen[i].x; l.y1 = rightWomen[i].y; l.z1 = rightWomen[i].z;
            l.x2 = rightMen[t].x; l.y2 = rightMen[t].y; l.z2 = rightMen[t].z;
            l.colorType = 2;
            rightLines.push_back(l);
        }
    }
}
