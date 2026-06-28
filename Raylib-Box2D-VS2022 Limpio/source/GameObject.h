#pragma once

enum class ObjectType 
{
    SUELO,
    JUGADOR,
    SENSOR_IZQUIERDO,
    SENSOR_DERECHO,
    PARED_IZQUIERDA,
    PARED_DERECHA
};

struct BodyUserData 
{
    ObjectType type;
};