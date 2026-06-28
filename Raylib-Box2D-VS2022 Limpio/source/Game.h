#pragma once
#include "raylib.h"
#include <box2d.h>
#include "GameObject.h"
#include "CustomContactListener.h"

enum class GameState 
{
    WAITING,
    RUNNING,
    FINISHED
};

class Game 
{
    private:
            float m_testTimer = 60.0f;

            const int screenWidth = 1200;
            const int screenHeight = 700;

            b2World* m_world;
            b2Body* m_suelo;
            b2Body* m_jugador;
            b2Body* m_sensorIzquierdo;
            b2Body* m_sensorDerecho;
            b2Body* m_paredIzquierda;
            b2Body* m_paredDerecha;

            CustomContactListener* m_contactListener;
            GameState m_currentState;

            // Estados de elementos visuales
            bool m_isIzquierdoActivo = false;
            bool m_isDerechoActivo = false;
            bool m_isParedIzqActiva = false;
            bool m_isParedDerActiva = false;

            BodyUserData m_sueloData{ ObjectType::SUELO };
            BodyUserData m_jugadorData{ ObjectType::JUGADOR };
            BodyUserData m_izqData{ ObjectType::SENSOR_IZQUIERDO };
            BodyUserData m_derData{ ObjectType::SENSOR_DERECHO };
            BodyUserData m_pIzqData{ ObjectType::PARED_IZQUIERDA };
            BodyUserData m_pDerData{ ObjectType::PARED_DERECHA };

            void InitPhysics();
            void Update();
            void Draw();
            void Reset();

    public:
            Game();
            ~Game();

            void Run();

            void SetSensorIzquierdo(bool activo) { m_isIzquierdoActivo = activo; }
            void SetSensorDerecho(bool activo) { m_isDerechoActivo = activo; }
            void SetParedIzquierdaActiva(bool activa) { m_isParedIzqActiva = activa; }
            void SetParedDerechaActiva(bool activa) { m_isParedDerActiva = activa; }
            void SetStateFinished() { m_currentState = GameState::FINISHED; }
};