#include <raylib.h>
#include <vector>
#include <cmath>
#include <string>

using namespace std;

const float G = 6.67430e-2f; 

const Color StarColors[] = {WHITE, LIGHTGRAY, GRAY, DARKBLUE, DARKPURPLE};
class Star {
    public:
        Star(Vector2 p, Color scolor = WHITE) {
            position = p;
            starcolor = scolor;
        }
        Vector2 getPos() {
            return position;
        }
        Color getColor() {
            return starcolor;
        }
    private:
        Vector2 position;
        Color starcolor;
};

vector<Star> GenStarField(const int dimx, const int dimy, const int amt) {
    vector<Star> result;
    for (int i = 0; i < amt; i++) {
        result.emplace_back(Vector2{(float)GetRandomValue(0, dimx), (float)GetRandomValue(0, dimy)}, StarColors[GetRandomValue(0, 4)]);
    }
    return result;
}

void RenderStarFiled(vector<Star> starmap) {
    for(Star current: starmap) {
        DrawPixel((int)current.getPos().x, (int)current.getPos().y, current.getColor());
    }
}

class CelestialBody {
    public:
        CelestialBody(float m, float posX, float posY, float vX = 0, float vY = 0, float r = 50, Color C = WHITE) {
            mass = m;
            x = posX;
            y = posY;
            vx = vX;
            vy = vY;
            radius = r;
            color = C;
        }
        void draw_self() const {
            DrawCircle(x, y, radius, color);
            DrawLine(x, y, x + vx * 0.1f, y + vy * 0.1f, GREEN);
        }

        float getX() const { return x; }
        float getY() const { return y; }
        float getMass() const { return mass; }
        float getVx() const { return vx; }
        float getVy() const { return vy; }

        void setPosition(float pX, float pY) {x = pX; y = pY;}
        void setMass(float newmass) {mass = newmass;}
        void setVelocity(float VelX, float VelY) { vx = VelX; vy = VelY;}
        void addVelocity(float deltaVx, float deltaVy) {vx += deltaVx; vy += deltaVy;}

    private:
        float mass;
        float x, y;
        float vx, vy;
        float radius;
        Color color;
};

class SpaceSimulation {
    public:
        SpaceSimulation(vector<CelestialBody>& planets, float time) : bodies(planets), timeScale(time) {}  // Store reference
        
        void update(float delta) {
            const float softening = 100.0f;
            float deltatime = delta * timeScale;
            
            vector<float> accX(bodies.size(), 0);
            vector<float> accY(bodies.size(), 0);
            
            for(size_t i = 0; i < bodies.size(); i++) {
                for (size_t j = i + 1; j < bodies.size(); j++) {
                    float dx = bodies[j].getX() - bodies[i].getX();
                    float dy = bodies[j].getY() - bodies[i].getY();
                    
                    float distanceSq = dx * dx + dy * dy + softening;
                    float invDist = 1.0f / sqrt(distanceSq);
                    float invDist3 = invDist * invDist * invDist;
                    
                    float force = G * bodies[i].getMass() * bodies[j].getMass() * invDist3;
                    
                    float fx = force * dx;
                    float fy = force * dy;
                    
                    accX[i] += fx / bodies[i].getMass();
                    accY[i] += fy / bodies[i].getMass();
                    accX[j] -= fx / bodies[j].getMass();
                    accY[j] -= fy / bodies[j].getMass();
                }
            }
            
            for (size_t i = 0; i < bodies.size(); i++) {
                bodies[i].addVelocity(accX[i] * deltatime, accY[i] * deltatime);
                bodies[i].setPosition(
                    bodies[i].getX() + bodies[i].getVx() * deltatime,
                    bodies[i].getY() + bodies[i].getVy() * deltatime
                );
            }
        }
        
    private:
        vector<CelestialBody>& bodies;  
        float timeScale;
};



int main() {
    const int screenwidth = 1200;
    const int screenheight = 800;
    InitWindow(screenwidth, screenheight, "test");
    SetTargetFPS(100);
    vector<Star> starmap = GenStarField(screenwidth, screenheight, 200);
    vector<CelestialBody> bodies;
    bodies.emplace_back(1.0e8f, (float)screenwidth / 2.0, (float)screenheight / 2.0, 0.0f, 0.0f, 30.0f, ORANGE);    // Central body
    bodies.emplace_back(1.0e4f, (float)screenwidth / 2.0, (float)screenheight / 2.0 + 200, 170.0f, 0.0f, 10.0f, BLUE); // Orbiting body
    bodies.emplace_back(1.0e4f, 500.0f, 800.0f, 85.0f, -50.0f, 5.0f, GREEN); // Another orbiting body
    bodies.emplace_back(1.0e5f, 390.0f, 400.0f, 110.0f, -160.0f, 30.0f, DARKGREEN);
    
    SpaceSimulation simulation(bodies, 1.0f);
    
    while (!WindowShouldClose()){
        float deltatime = GetFrameTime();
        
        BeginDrawing();
        ClearBackground(BLACK);
        RenderStarFiled(starmap);
        simulation.update(deltatime);
        for (auto& body : bodies) {
            body.draw_self();
        }
        DrawFPS(10, 10);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}