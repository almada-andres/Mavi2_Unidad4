#pragma once
#include <box2d.h>

class Game;

class CustomContactListener : public b2ContactListener 
{
    private:
            Game* m_game;

    public:
            CustomContactListener(Game* game);

            //Se ejecuta al ENTRAR en un sensor
            void BeginContact(b2Contact* contact) override;

            //Se ejecuta al SALIR de un sensor
            void EndContact(b2Contact* contact) override;
};