#pragma once

#include <vector>

struct Person {
    float x, y, z;
    int level;
    int colorType;
};

struct Line {
    float x1, y1, z1;
    float x2, y2, z2;
    int colorType;
};

extern std::vector<Person> leftMen;
extern std::vector<Person> leftWomen;
extern std::vector<Person> rightMen;
extern std::vector<Person> rightWomen;
extern std::vector<Line> leftLines;
extern std::vector<Line> rightLines;

extern const int LEVELS;
extern const float SPACING;
extern const float START_Y;

void buildScene();
