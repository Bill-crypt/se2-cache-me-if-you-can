#include "Vehicle.h"

#include <math.h>

Vehicle::Vehicle(int x, int y, int length, int width, int height) : x(x), y(y), length(length), width(width), height(height) {}

float Vehicle::getX() const { return x; }

float Vehicle::getY() const { return y; }

float Vehicle::getSpeed() const { return speed; }

int Vehicle::getLength() const { return length; }

int Vehicle::getWidth() const { return width; }

int Vehicle::getHeight() const { return height; }

float Vehicle::getMaxSpeed() const { return maxSpeed; }

float Vehicle::getMaxReverseSpeed() const { return maxReverseSpeed; }

void Vehicle::setAccelerating(bool value) { accelerating = value; }

void Vehicle::setBraking(bool value) { braking = value; }

void Vehicle::setSpeed(float value) {
    if (value < 0 && value < maxReverseSpeed) {
        speed = maxReverseSpeed;
        return;
    }

    if (value > 0 && value > maxSpeed) {
        speed = maxSpeed;
        return;
    }

    speed = value;
}

void Vehicle::update() {
    if (accelerating && speed < maxSpeed) speed += acceleration;
    if (braking && speed > maxReverseSpeed) speed -= acceleration;

    // Reduce speed by friction, to have some kind of ramp behaviour
    if (!accelerating && !braking) speed *= friction;

    // Enforce zero-speed, because vehicle will constantly "move/roll"
    // after change due to friction usage
    if (fabs(speed) < 0.1f) {
        speed = 0;
    }

    x += speed;
}
