#include "Game.h"

Game::Game() 
{
    InitWindow(screenWidth, screenHeight, "Unidad 4 - El mundo empieza a tener sentido");
    SetTargetFPS(60);

    b2Vec2 gravity(0.0f, 400.0f);
    m_world = new b2World(gravity);

    m_contactListener = new CustomContactListener(this);
    m_world->SetContactListener(m_contactListener);

    m_currentState = GameState::WAITING;

    InitPhysics();
}

Game::~Game() 
{
    delete m_world;
    delete m_contactListener;
    CloseWindow();
}

void Game::InitPhysics() 
{
    float grosorPared = 20.0f;

    //Suelo
    b2BodyDef sueloDef;
    sueloDef.type = b2_staticBody;
    sueloDef.position.Set(screenWidth / 2.0f, screenHeight - (grosorPared / 2.0f));
    m_suelo = m_world->CreateBody(&sueloDef);
    b2PolygonShape sueloShape;
    sueloShape.SetAsBox(screenWidth / 2.0f, grosorPared / 2.0f);
    m_suelo->CreateFixture(&sueloShape, 0.0f);
    m_suelo->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_sueloData);

    //Pared izquierda
    b2BodyDef pIzqDef;
    pIzqDef.type = b2_staticBody;
    pIzqDef.position.Set(grosorPared / 2.0f, screenHeight / 2.0f);
    m_paredIzquierda = m_world->CreateBody(&pIzqDef);
    b2PolygonShape pIzqShape;
    pIzqShape.SetAsBox(grosorPared / 2.0f, screenHeight / 2.0f);
    m_paredIzquierda->CreateFixture(&pIzqShape, 0.0f);
    m_paredIzquierda->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_pIzqData);

    //Pared derecha
    b2BodyDef pDerDef;
    pDerDef.type = b2_staticBody;
    pDerDef.position.Set(screenWidth - (grosorPared / 2.0f), screenHeight / 2.0f);
    m_paredDerecha = m_world->CreateBody(&pDerDef);
    b2PolygonShape pDerShape;
    pDerShape.SetAsBox(grosorPared / 2.0f, screenHeight / 2.0f);
    m_paredDerecha->CreateFixture(&pDerShape, 0.0f);
    m_paredDerecha->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_pDerData);

    //Jugador
    b2BodyDef jugadorDef;
    jugadorDef.type = b2_dynamicBody;
    jugadorDef.position.Set(screenWidth / 2.0f, 150.0f);
    m_jugador = m_world->CreateBody(&jugadorDef);
    b2CircleShape circleShape;
    circleShape.m_radius = 25.0f;
    b2FixtureDef jugadorFixture;
    jugadorFixture.shape = &circleShape;
    jugadorFixture.density = 1.0f;
    jugadorFixture.restitution = 0.5f;
    m_jugador->CreateFixture(&jugadorFixture);
    m_jugador->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_jugadorData);

    //Sensor izquierdo Azul
    b2BodyDef izqDef;
    izqDef.type = b2_staticBody;
    izqDef.position.Set(250.0f, screenHeight - grosorPared - 40.0f);
    m_sensorIzquierdo = m_world->CreateBody(&izqDef);
    b2PolygonShape izqShape;
    izqShape.SetAsBox(70.0f, 40.0f);
    b2FixtureDef izqFixture;
    izqFixture.shape = &izqShape;
    izqFixture.isSensor = true;
    m_sensorIzquierdo->CreateFixture(&izqFixture);
    m_sensorIzquierdo->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_izqData);

    //Sensor derecho Verde
    b2BodyDef derDef;
    derDef.type = b2_staticBody;
    derDef.position.Set(screenWidth - 250.0f, screenHeight - grosorPared - 40.0f);
    m_sensorDerecho = m_world->CreateBody(&derDef);
    b2PolygonShape derShape;
    derShape.SetAsBox(70.0f, 40.0f);
    b2FixtureDef derFixture;
    derFixture.shape = &derShape;
    derFixture.isSensor = true;
    m_sensorDerecho->CreateFixture(&derFixture);
    m_sensorDerecho->GetUserData().pointer = reinterpret_cast<uintptr_t>(&m_derData);
}

void Game::Update() 
{
    switch (m_currentState) 
    {
        case GameState::WAITING:
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) 
            {
                m_currentState = GameState::RUNNING;
                m_testTimer = 60.0f;
            }
            break;

        case GameState::RUNNING:
            m_world->Step(1.0f / 60.0f, 6, 2);

            //Para resetear el tiempo frame a frame
            m_testTimer -= GetFrameTime();

            if (m_testTimer <= 0.0f) 
            {
                m_testTimer = 0.0f;
                m_currentState = GameState::FINISHED;
            }

            // Controles con fuerzas continuas
            if (IsKeyDown(KEY_LEFT)) m_jugador->ApplyForceToCenter(b2Vec2(-65000.0f, 0.0f), true);
            if (IsKeyDown(KEY_RIGHT)) m_jugador->ApplyForceToCenter(b2Vec2(65000.0f, 0.0f), true);

            if (IsKeyPressed(KEY_R)) 
            {
                b2Vec2 posInicial(screenWidth / 2.0f, 150.0f);
                m_jugador->SetTransform(posInicial, 0.0f);
                m_jugador->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
                m_jugador->SetAngularVelocity(0.0f);
            }
            break;

        case GameState::FINISHED:
     
            if (IsKeyPressed(KEY_R)) 
            {
                Reset();
            }
            break;
    }
}

void Game::Draw() 
{
    BeginDrawing();
    ClearBackground(BLACK);

    float grosorPared = 20.0f;

    if (m_currentState == GameState::WAITING) 
    {
        DrawText("Unidad 4 - El mundo empieza a tener sentido", screenWidth / 2 - 320, screenHeight / 2 - 80, 28, LIGHTGRAY);
        DrawText("Presioná ESPACIO o ENTER para iniciar la prueba", screenWidth / 2 - 250, screenHeight / 2 - 20, 20, RAYWHITE);
        DrawText("Controles: FLECHAS para moverte. Las paredes y zonas detectan eventos.", screenWidth / 2 - 320, screenHeight / 2 + 30, 18, GRAY);
    }
    else 
    {
        //Suelo
        DrawRectangle(0, screenHeight - grosorPared, screenWidth, grosorPared, DARKGRAY);

        //Pared izquierda
        Color colorParedIzq = m_isParedIzqActiva ? WHITE : CLITERAL(Color) { 50, 50, 50, 255 };
        DrawRectangle(0, 0, grosorPared, screenHeight, colorParedIzq);

        //Pared derecha
        Color colorParedDer = m_isParedDerActiva ? WHITE : CLITERAL(Color) { 50, 50, 50, 255 };
        DrawRectangle(screenWidth - grosorPared, 0, grosorPared, screenHeight, colorParedDer);

        //Sensor Izquierdo Azul
        b2Vec2 posIzq = m_sensorIzquierdo->GetPosition();
        if (m_isIzquierdoActivo) 
        {
            DrawRectangle(posIzq.x - 70, posIzq.y - 40, 140, 80, BLUE);
            DrawText("¡EVENTO: SENSOR AZUL!", screenWidth / 2 - 130, 80, 22, BLUE);
        }
        else 
        {
            DrawRectangle(posIzq.x - 70, posIzq.y - 40, 140, 80, CLITERAL(Color){ 0, 121, 241, 50 });
            DrawRectangleLines(posIzq.x - 70, posIzq.y - 40, 140, 80, BLUE);
        }

        //Sensor derecho Verde
        b2Vec2 posDer = m_sensorDerecho->GetPosition();
        if (m_isDerechoActivo) 
        {
            DrawRectangle(posDer.x - 70, posDer.y - 40, 140, 80, GREEN);
            DrawText("¡EVENTO: SENSOR VERDE!", screenWidth / 2 - 130, 120, 22, GREEN);
        }
        else 
        {
            DrawRectangle(posDer.x - 70, posDer.y - 40, 140, 80, CLITERAL(Color){ 0, 228, 48, 50 });
            DrawRectangleLines(posDer.x - 70, posDer.y - 40, 140, 80, GREEN);
        }

        //Jugador Circulo Rojo
        b2Vec2 posJugador = m_jugador->GetPosition();
        DrawCircle(posJugador.x, posJugador.y, 25.0f, RED);

        //Subcapas exclusivas de cada estado
        if (m_currentState == GameState::RUNNING) 
        {
            if (m_isParedIzqActiva) DrawText("¡COLISION DETECTADA: PARED IZQUIERDA!", grosorPared + 20, 50, 16, ORANGE);
            if (m_isParedDerActiva) DrawText("¡COLISION DETECTADA: PARED DERECHA!", grosorPared + 20, 50, 16, ORANGE);

            //Tiempo restante arriba a la derecha
            DrawText(TextFormat("Tiempo de prueba: %.1fs", m_testTimer), screenWidth - 280, 20, 20, RED);
        }
        else if (m_currentState == GameState::FINISHED) 
        {
            // Cartel de fin de simulación superpuesto
            DrawRectangle(0, 0, screenWidth, screenHeight, CLITERAL(Color){ 0, 0, 0, 200 });
            DrawText("TIEMPO DE SIMULACION AGOTADO", screenWidth / 2 - 250, screenHeight / 2 - 40, 28, RED);
            DrawText("Presiona 'R' para reiniciar la simulacion.", screenWidth / 2 - 230, screenHeight / 2 + 50, 18, WHITE);
        }
    }

    EndDrawing();
}

void Game::Reset() 
{
    m_world->DestroyBody(m_jugador);
    m_world->DestroyBody(m_sensorIzquierdo);
    m_world->DestroyBody(m_sensorDerecho);
    m_world->DestroyBody(m_paredIzquierda);
    m_world->DestroyBody(m_paredDerecha);
    m_world->DestroyBody(m_suelo);

    m_isIzquierdoActivo = false;
    m_isDerechoActivo = false;
    m_isParedIzqActiva = false;
    m_isParedDerActiva = false;

    InitPhysics();
    m_currentState = GameState::WAITING;
}

void Game::Run()
{
    while (!WindowShouldClose())
    {
        Update();
        Draw();
    }
}