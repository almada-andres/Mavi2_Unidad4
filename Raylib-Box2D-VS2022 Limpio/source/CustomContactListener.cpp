#include "CustomContactListener.h"
#include "GameObject.h"
#include "Game.h"

CustomContactListener::CustomContactListener(Game * game) : m_game(game) {}

void CustomContactListener::BeginContact(b2Contact* contact) 
{
    b2Body* bodyA = contact->GetFixtureA()->GetBody();
    b2Body* bodyB = contact->GetFixtureB()->GetBody();

    BodyUserData* dataA = reinterpret_cast<BodyUserData*>(bodyA->GetUserData().pointer);
    BodyUserData* dataB = reinterpret_cast<BodyUserData*>(bodyB->GetUserData().pointer);

    if (!dataA || !dataB) return;

    // Sensores
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::SENSOR_IZQUIERDO) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::SENSOR_IZQUIERDO)) 
    {
        m_game->SetSensorIzquierdo(true);
    }
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::SENSOR_DERECHO) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::SENSOR_DERECHO)) 
    {
        m_game->SetSensorDerecho(true);
    }

    // Paredes
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::PARED_IZQUIERDA) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::PARED_IZQUIERDA)) 
    {
        m_game->SetParedIzquierdaActiva(true);
    }
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::PARED_DERECHA) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::PARED_DERECHA)) 
    {
        m_game->SetParedDerechaActiva(true);
    }
}

void CustomContactListener::EndContact(b2Contact* contact) 
{
    b2Body* bodyA = contact->GetFixtureA()->GetBody();
    b2Body* bodyB = contact->GetFixtureB()->GetBody();

    BodyUserData* dataA = reinterpret_cast<BodyUserData*>(bodyA->GetUserData().pointer);
    BodyUserData* dataB = reinterpret_cast<BodyUserData*>(bodyB->GetUserData().pointer);

    if (!dataA || !dataB) return;

    // Sensores
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::SENSOR_IZQUIERDO) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::SENSOR_IZQUIERDO)) 
    {
        m_game->SetSensorIzquierdo(false);
    }
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::SENSOR_DERECHO) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::SENSOR_DERECHO)) 
    {
        m_game->SetSensorDerecho(false);
    }

    // Paredes
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::PARED_IZQUIERDA) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::PARED_IZQUIERDA)) 
    {
        m_game->SetParedIzquierdaActiva(false);
    }
    if ((dataA->type == ObjectType::JUGADOR && dataB->type == ObjectType::PARED_DERECHA) ||
        (dataB->type == ObjectType::JUGADOR && dataA->type == ObjectType::PARED_DERECHA)) 
    {
        m_game->SetParedDerechaActiva(false);
    }
}