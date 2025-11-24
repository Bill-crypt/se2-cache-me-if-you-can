#pragma once

class Vehicle {
public:
    Vehicle(int x, int y, int length, int width, int height);
    ~Vehicle() = default;

    // Getter
    float getX() const;
    float getY() const;
    float getSpeed() const;
    int getLength() const;
    int getWidth() const;
    int getHeight() const;
    float getMaxSpeed() const;
    float getMaxReverseSpeed() const;

    // Setter
    void setAccelerating(bool value);
    void setBraking(bool value);
    void setSpeed(float value);

    void update();

private:
    float x, y;
    float speed = 0;
    int length, width, height, weight;

    const float maxSpeed = 15.0f;
    const float maxReverseSpeed = -5.0f;
    const float acceleration = 0.3f;
    const float friction = 0.96f;

    bool accelerating = false;
    bool braking = false;
};
