#include <GL/freeglut.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <deque>
#include <random>
#include <string>
#include <vector>

struct Cell
{
    int x = 0;
    int z = 0;
};

static bool operator==(const Cell &a, const Cell &b) { return a.x == b.x && a.z == b.z; }
static bool operator!=(const Cell &a, const Cell &b) { return !(a == b); }

struct Game
{
    int gridW = 20;
    int gridH = 20;

    std::deque<Cell> snake;
    Cell dir{1, 0};
    Cell nextDir{1, 0};

    Cell food{5, 5};
    int score = 0;
    bool paused = false;
};

static Game g;
static std::mt19937 rng{std::random_device{}()};

static int winW = 1280;
static int winH = 720;

static float cameraYawDeg = 45.0f;
static float cameraHeight = 18.0f;

static bool snakeContains(const Cell &c)
{
    for (const auto &s : g.snake)
    {
        if (s == c)
            return true;
    }
    return false;
}

static Cell randomFreeCell()
{
    std::uniform_int_distribution<int> dx(0, g.gridW - 1);
    std::uniform_int_distribution<int> dz(0, g.gridH - 1);

    for (int tries = 0; tries < 10'000; ++tries)
    {
        Cell c{dx(rng), dz(rng)};
        if (!snakeContains(c))
            return c;
    }

    return {0, 0};
}

static bool isOpposite(const Cell &a, const Cell &b) { return a.x == -b.x && a.z == -b.z; }

static void resetGame()
{
    g.score = 0;
    g.paused = false;

    g.snake.clear();
    g.snake.push_back({2, g.gridH / 2});
    g.snake.push_back({1, g.gridH / 2});
    g.snake.push_back({0, g.gridH / 2});

    g.dir = {1, 0};
    g.nextDir = {1, 0};
    g.food = randomFreeCell();
}

static void updateWindowTitle()
{
    std::string title = "Snake 3D — score: " + std::to_string(g.score);
    if (g.paused)
        title += " (paused)";
    glutSetWindowTitle(title.c_str());
}

static void stepGame()
{
    if (g.paused)
        return;

    if (!isOpposite(g.nextDir, g.dir))
        g.dir = g.nextDir;

    const Cell head = g.snake.front();
    const Cell newHead{head.x + g.dir.x, head.z + g.dir.z};

    const bool ate = (newHead == g.food);

    const bool hitWall = (newHead.x < 0 || newHead.x >= g.gridW || newHead.z < 0 || newHead.z >= g.gridH);
    bool hitSelf = false;
    for (size_t i = 0; i < g.snake.size(); ++i)
    {
        if (!ate && i + 1 == g.snake.size())
            continue; // tail will move away
        if (g.snake[i] == newHead)
        {
            hitSelf = true;
            break;
        }
    }
    if (hitWall || hitSelf)
    {
        resetGame();
        updateWindowTitle();
        return;
    }

    g.snake.push_front(newHead);

    if (ate)
    {
        g.score += 1;
        g.food = randomFreeCell();
    }
    else
    {
        g.snake.pop_back();
    }

    updateWindowTitle();
}

static void setupLights()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    const GLfloat ambient[] = {0.25f, 0.25f, 0.25f, 1.0f};
    const GLfloat diffuse[] = {0.85f, 0.85f, 0.85f, 1.0f};
    const GLfloat specular[] = {0.10f, 0.10f, 0.10f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
}

static void applyCamera()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    const float aspect = (winH == 0) ? 1.0f : static_cast<float>(winW) / static_cast<float>(winH);
    gluPerspective(60.0, aspect, 0.1, 200.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const float centerX = g.gridW * 0.5f;
    const float centerZ = g.gridH * 0.5f;
    const float radius = std::max(g.gridW, g.gridH) * 1.2f;

    const float yawRad = cameraYawDeg * 3.1415926f / 180.0f;
    const float camX = centerX + radius * std::cos(yawRad);
    const float camZ = centerZ + radius * std::sin(yawRad);
    const float camY = cameraHeight;

    gluLookAt(camX, camY, camZ, centerX, 0.0, centerZ, 0.0, 1.0, 0.0);

    const GLfloat lightPos[] = {camX, camY, camZ, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
}

static void drawFloor()
{
    glPushMatrix();
    glTranslatef(g.gridW * 0.5f, -0.02f, g.gridH * 0.5f);
    glScalef(static_cast<float>(g.gridW), 0.02f, static_cast<float>(g.gridH));
    glColor3f(0.10f, 0.12f, 0.14f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

static void drawGridLines()
{
    glDisable(GL_LIGHTING);
    glLineWidth(1.0f);
    glColor3f(0.20f, 0.22f, 0.25f);

    glBegin(GL_LINES);
    const float y = 0.001f;
    for (int x = 0; x <= g.gridW; ++x)
    {
        glVertex3f(static_cast<float>(x), y, 0.0f);
        glVertex3f(static_cast<float>(x), y, static_cast<float>(g.gridH));
    }
    for (int z = 0; z <= g.gridH; ++z)
    {
        glVertex3f(0.0f, y, static_cast<float>(z));
        glVertex3f(static_cast<float>(g.gridW), y, static_cast<float>(z));
    }
    glEnd();

    glEnable(GL_LIGHTING);
}

static void drawCubeAtCell(const Cell &c, float r, float gCol, float b, float y)
{
    glPushMatrix();
    glTranslatef(c.x + 0.5f, y, c.z + 0.5f);
    glColor3f(r, gCol, b);
    glutSolidCube(1.0f);
    glPopMatrix();
}

static void display()
{
    glClearColor(0.06f, 0.06f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    applyCamera();
    drawFloor();
    drawGridLines();

    // Food
    drawCubeAtCell(g.food, 0.85f, 0.20f, 0.25f, 0.5f);

    // Snake
    for (size_t i = 0; i < g.snake.size(); ++i)
    {
        const bool isHead = (i == 0);
        if (isHead)
        {
            drawCubeAtCell(g.snake[i], 0.20f, 0.85f, 0.35f, 0.5f);
        }
        else
        {
            drawCubeAtCell(g.snake[i], 0.15f, 0.65f, 0.25f, 0.5f);
        }
    }

    glutSwapBuffers();
}

static void reshape(int w, int h)
{
    winW = (w > 1) ? w : 1;
    winH = (h > 1) ? h : 1;
    glViewport(0, 0, winW, winH);
}

static void setNextDir(int dx, int dz) { g.nextDir = {dx, dz}; }

static void keyboard(unsigned char key, int, int)
{
    switch (key)
    {
    case 27: // ESC
        std::exit(0);
    case 'p':
    case 'P':
        g.paused = !g.paused;
        updateWindowTitle();
        break;
    case 'r':
    case 'R':
        resetGame();
        updateWindowTitle();
        break;
    case 'w':
    case 'W':
        setNextDir(0, -1);
        break;
    case 's':
    case 'S':
        setNextDir(0, 1);
        break;
    case 'a':
    case 'A':
        setNextDir(-1, 0);
        break;
    case 'd':
    case 'D':
        setNextDir(1, 0);
        break;
    case 'j':
    case 'J':
        cameraYawDeg -= 5.0f;
        break;
    case 'l':
    case 'L':
        cameraYawDeg += 5.0f;
        break;
    default:
        break;
    }

    glutPostRedisplay();
}

static void specialKeys(int key, int, int)
{
    switch (key)
    {
    case GLUT_KEY_UP:
        setNextDir(0, -1);
        break;
    case GLUT_KEY_DOWN:
        setNextDir(0, 1);
        break;
    case GLUT_KEY_LEFT:
        setNextDir(-1, 0);
        break;
    case GLUT_KEY_RIGHT:
        setNextDir(1, 0);
        break;
    default:
        break;
    }
    glutPostRedisplay();
}

static void gameTimer(int)
{
    stepGame();

    const int baseMs = 150;
    const int speedBonus = g.score * 3;
    const int stepMs = std::max(60, baseMs - speedBonus);

    glutTimerFunc(stepMs, gameTimer, 0);
}

static void frameTimer(int)
{
    glutPostRedisplay();
    glutTimerFunc(16, frameTimer, 0);
}

int main(int argc, char **argv)
{
    resetGame();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Snake 3D");

    setupLights();
    updateWindowTitle();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutTimerFunc(0, gameTimer, 0);
    glutTimerFunc(0, frameTimer, 0);

    glutMainLoop();
    return 0;
}
