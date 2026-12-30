#pragma once

class GridMap
{
public:
    GridMap(int width, int height);

    int GetWidth() const;
    int GetHeight() const;

private:
    int width_;
    int height_;
};