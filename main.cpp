
#include <GL/glut.h>
#include <stdio.h>
#include <GL/gl.h>
#include <math.h>

// --- Animation State Variables ---
enum AnimationState { TAKEOFF, IN_FLIGHT, LANDING, STOPPED };
AnimationState currentState = TAKEOFF;

float planeX = -200.0f;
float planeY = 70.0f;
float planePitch = 0.0f;
float planeSpeed = 0.07f;
float acceleration = 0.00003f;

float cloud1X = 90.0f;
float cloud2X = 90.0f;
float miniPlaneX = 830.0f;
float utilityCarX = 880.0f;
float flagWaveTime = 0.0f;

int flightStartTime = 0;
float baseFlightY = 0.0f;
int flightShakeOffset = 0;
float rainOffsets[100];
float rainSpeeds[100];

// --- Window Configuration ---
void initEnvironment(void)
{
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f); // Dark background clear color
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1000.0, 0.0, 500.0, -1.0, 1.0); // Coordinate mapping bounds
}

// --- Helper Function: Converts 0-255 RGB to 0.0-1.0 float ---
float normalizeRGB(float intensity)
{
    float scaled = intensity / 255.0f;
    return floorf(scaled * 100.0f) / 100.0f;
}

void DrawAirplane()
{
    glPushMatrix();
    // Pivot for pitch rotation is approximately the center of the landing gears
    glTranslatef(planeX + 150, planeY + 20, 0.0f);
    glRotatef(planePitch, 0.0f, 0.0f, 1.0f);
    glTranslatef(-(planeX + 150), -(planeY + 20), 0.0f);

    // Landing Gears & Assemblies (Drawn first so struts go behind fuselage)
    glLineWidth(4);
    glBegin(GL_LINES);
    glColor3f(normalizeRGB(71), normalizeRGB(85), normalizeRGB(105));
    glVertex2f(planeX + 265, planeY + 20); glVertex2f(planeX + 265, planeY + 3);
    glVertex2f(planeX + 140, planeY + 20); glVertex2f(planeX + 140, planeY + 4);
    glVertex2f(planeX + 130, planeY + 4);  glVertex2f(planeX + 150, planeY + 4);
    glEnd();

    // Tires
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(planeX + 265, planeY + 3);
    for (int j = 0; j <= 20; j++) {
        float angle = 2.0f * 3.14159f * j / 20;
        glVertex2f(3 * cosf(angle) + planeX + 265, 3 * sinf(angle) + planeY + 3);
    }
    glEnd();
    int mainX[] = {132, 148};
    for(int i=0; i<2; i++) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(planeX + mainX[i], planeY + 4);
        for (int j = 0; j <= 20; j++) {
            float angle = 2.0f * 3.14159f * j / 20;
            glVertex2f(4 * cosf(angle) + planeX + mainX[i], 4 * sinf(angle) + planeY + 4);
        }
        glEnd();
    }

    // Fuselage
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(245), normalizeRGB(247), normalizeRGB(250)); // Bright White
    glVertex2f(planeX + 5, planeY + 40);
    glVertex2f(planeX + 40, planeY + 25);
    glVertex2f(planeX + 150, planeY + 20);
    glVertex2f(planeX + 260, planeY + 20);
    for (int i = -90; i <= 0; i += 15) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(planeX + 280 + 40 * cosf(angle), planeY + 35 + 15 * sinf(angle));
    }
    for (int i = 0; i <= 90; i += 15) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(planeX + 280 + 40 * cosf(angle), planeY + 35 + 20 * sinf(angle));
    }
    glVertex2f(planeX + 260, planeY + 55);
    glVertex2f(planeX + 150, planeY + 55);
    glVertex2f(planeX + 40, planeY + 50);
    glVertex2f(planeX + 5, planeY + 40);
    glEnd();

    // Tailfin Base (White)
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(245), normalizeRGB(247), normalizeRGB(250));
    glVertex2f(planeX + 80, planeY + 50);
    glVertex2f(planeX + 40, planeY + 120);
    glVertex2f(planeX + 10, planeY + 120);
    glVertex2f(planeX + 30, planeY + 50);
    glEnd();

    // Tailfin Livery
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 154.0f/255.0f, 68.0f/255.0f);
    glVertex2f(planeX + 45, planeY + 105); glVertex2f(planeX + 38, planeY + 118);
    glVertex2f(planeX + 12, planeY + 118); glVertex2f(planeX + 25, planeY + 105);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(252.0f/255.0f, 209.0f/255.0f, 22.0f/255.0f);
    glVertex2f(planeX + 57, planeY + 85); glVertex2f(planeX + 45, planeY + 105);
    glVertex2f(planeX + 25, planeY + 105); glVertex2f(planeX + 40, planeY + 85);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(206.0f/255.0f, 17.0f/255.0f, 38.0f/255.0f);
    glVertex2f(planeX + 68, planeY + 65); glVertex2f(planeX + 57, planeY + 85);
    glVertex2f(planeX + 40, planeY + 85); glVertex2f(planeX + 50, planeY + 65);
    glEnd();

    // Cockpit
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
    glVertex2f(planeX + 290, planeY + 48); glVertex2f(planeX + 305, planeY + 44);
    glVertex2f(planeX + 315, planeY + 38); glVertex2f(planeX + 295, planeY + 42);
    glEnd();

    // Windows
    glColor3f(0.1f, 0.1f, 0.15f);
    for(int i = 0; i < 26; i++) {
        float winX = planeX + 50 + i * 8.5f;
        if (winX > 150 + planeX && winX < 240 + planeX) continue;
        glBegin(GL_POLYGON);
        glVertex2f(winX, planeY + 38); glVertex2f(winX + 3, planeY + 38);
        glVertex2f(winX + 3, planeY + 42); glVertex2f(winX, planeY + 42);
        glEnd();
    }

    // Text (Stroke so it rotates with the plane)
    glColor3f(206.0f/255.0f, 17.0f/255.0f, 38.0f/255.0f);
    const char* textEth = "ETHIOPIAN";
    glPushMatrix();
    glTranslatef(planeX + 155.0f, planeY + 33.0f, 0.0f);
    glScalef(0.08f, 0.08f, 1.0f);
    glLineWidth(2.0f);
    for (int i = 0; textEth[i] != '\0'; i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, textEth[i]);
    }
    glPopMatrix();

    // Logo
    glColor3f(252.0f/255.0f, 209.0f/255.0f, 22.0f/255.0f);
    glBegin(GL_POLYGON);
    glVertex2f(planeX + 270, planeY + 35); glVertex2f(planeX + 275, planeY + 35);
    glVertex2f(planeX + 273, planeY + 28); glVertex2f(planeX + 268, planeY + 28);
    glEnd();

    // Wing
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(160), normalizeRGB(170), normalizeRGB(180));
    glVertex2f(planeX + 185, planeY + 25); glVertex2f(planeX + 120, planeY + 25);
    glVertex2f(planeX + 80,  planeY + 10); glVertex2f(planeX + 110, planeY + 5);
    glEnd();

    // Engine Pylon
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(148), normalizeRGB(163), normalizeRGB(184));
    glVertex2f(planeX + 175, planeY + 25); glVertex2f(planeX + 195, planeY + 25);
    glVertex2f(planeX + 185, planeY + 15); glVertex2f(planeX + 165, planeY + 15);
    glEnd();

    // Engine Nacelle
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(241), normalizeRGB(245), normalizeRGB(249));
    glVertex2f(planeX + 160, planeY + 5);  glVertex2f(planeX + 205, planeY + 5);
    for (int i = -90; i <= 90; i += 30) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(planeX + 205 + 5 * cosf(angle), planeY + 13 + 8 * sinf(angle));
    }
    glVertex2f(planeX + 160, planeY + 21);
    glEnd();

    // Engine Chevron Exhaust
    glBegin(GL_TRIANGLE_STRIP);
    glColor3f(normalizeRGB(100), normalizeRGB(110), normalizeRGB(120));
    glVertex2f(planeX + 160, planeY + 21); glVertex2f(planeX + 155, planeY + 20);
    glVertex2f(planeX + 160, planeY + 17); glVertex2f(planeX + 155, planeY + 16);
    glVertex2f(planeX + 160, planeY + 13); glVertex2f(planeX + 155, planeY + 12);
    glVertex2f(planeX + 160, planeY + 9);  glVertex2f(planeX + 155, planeY + 8);
    glVertex2f(planeX + 160, planeY + 5);
    glEnd();

    // Engine Core Exhaust
    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(planeX + 155, planeY + 18); glVertex2f(planeX + 155, planeY + 8);
    glVertex2f(planeX + 145, planeY + 13);
    glEnd();

    glPopMatrix();
}

void DrawAirport(bool isSunny)
{
    // --- Sky Gradient ---
    glBegin(GL_POLYGON);
    if (isSunny) {
        glColor3f(normalizeRGB(135), normalizeRGB(206), normalizeRGB(235)); // Light Blue Horizon
        glVertex2i(0, 100); glVertex2i(1000, 100);
        glColor3f(normalizeRGB(0), normalizeRGB(119), normalizeRGB(190));   // Deep Blue Top
        glVertex2i(1000, 500); glVertex2i(0, 500);
    } else {
        glColor3f(normalizeRGB(253), normalizeRGB(94), normalizeRGB(83));   // Fiery Orange Horizon
        glVertex2i(0, 100); glVertex2i(1000, 100);
        glColor3f(normalizeRGB(24), normalizeRGB(14), normalizeRGB(46));    // Deep Twilight Indigo Top
        glVertex2i(1000, 500); glVertex2i(0, 500);
    }
    glEnd();

    // Sunny Sun (Drawn behind clouds and jet)
    if (isSunny) {
        glColor3f(normalizeRGB(255), normalizeRGB(223), normalizeRGB(0));
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(850, 400);
        for (int i = 0; i <= 30; i++) {
            float angle = 2.0f * 3.14159f * i / 30;
            glVertex2f(35 * cosf(angle) + 850, 35 * sinf(angle) + 400);
        }
        glEnd();
    }

    // --- Atmospheric Clouds ---
    if (isSunny) {
        glColor3f(0.95f, 0.95f, 0.95f);
    } else {
        glColor3f(0.85f, 0.58f, 0.68f);
    }

    // Cloud 1
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cloud1X, 400);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(20 * cosf(angle) + cloud1X, 20 * sinf(angle) + 400);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cloud1X + 30, 410);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(20 * cosf(angle) + cloud1X + 30, 20 * sinf(angle) + 410);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cloud1X + 60, 400);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(20 * cosf(angle) + cloud1X + 60, 20 * sinf(angle) + 400);
    }
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2i(cloud1X, 380); glVertex2i(cloud1X + 60, 380); glVertex2i(cloud1X + 60, 400); glVertex2i(cloud1X, 400);
    glEnd();

    // Cloud 2
    if (isSunny) {
        glColor3f(0.9f, 0.9f, 0.9f);
    } else {
        glColor3f(0.78f, 0.52f, 0.65f);
    }
    int miniCloudOffsetsX[] = {530, 550, 540, 570, 560};
    int miniCloudOffsetsY[] = {470, 470, 480, 470, 480};
    for(int i=0; i<5; i++) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cloud2X + miniCloudOffsetsX[i], miniCloudOffsetsY[i]);
        for (int j = 0; j <= 100; j++) {
            float angle = 2.0f * 3.14159f * j / 100;
            glVertex2f(15 * cosf(angle) + cloud2X + miniCloudOffsetsX[i], 15 * sinf(angle) + miniCloudOffsetsY[i]);
        }
        glEnd();
    }

    // --- Distant Passing Plane ---
    // Tail
    glBegin(GL_POLYGON);
    if (!isSunny) glColor3f(normalizeRGB(220), normalizeRGB(38), normalizeRGB(38)); // Red tail (Ethiopia)
    else glColor3f(60.0f/255.0f, 59.0f/255.0f, 110.0f/255.0f); // Blue tail (USA)
    glVertex2i(miniPlaneX + 70, 440); glVertex2i(miniPlaneX + 100, 440); glVertex2i(miniPlaneX + 100, 460);
    glVertex2i(miniPlaneX + 90, 450); glVertex2i(miniPlaneX + 80, 450); glVertex2i(miniPlaneX + 80, 450);
    glEnd();
    // Body
    glBegin(GL_POLYGON);
    if (!isSunny) glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59)); // Dark Body
    else glColor3f(normalizeRGB(240), normalizeRGB(240), normalizeRGB(245)); // White Body
    glVertex2i(miniPlaneX, 420); glVertex2i(miniPlaneX + 80, 420); glVertex2i(miniPlaneX + 100, 440);
    glVertex2i(miniPlaneX + 30, 440); glVertex2i(miniPlaneX + 30, 430); glVertex2i(miniPlaneX + 10, 430);
    glEnd();
    // Cockpit
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(254), normalizeRGB(243), normalizeRGB(199));
    glVertex2i(miniPlaneX + 20, 430); glVertex2i(miniPlaneX + 30, 430); glVertex2i(miniPlaneX + 30, 440);
    glEnd();
    // --- Skywriting Jetstream (Ethiopian Flag Colors) ---
    float trailStartX = miniPlaneX + 80;
    float trailLength = 900.0f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    int numSegments = 60;
    float segmentWidth = trailLength / numSegments;

    for (int colorIdx = 0; colorIdx < 3; colorIdx++) {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= numSegments; i++) {
            float x = trailStartX + i * segmentWidth;
            float distanceBehind = x - trailStartX;

            float alpha = 1.0f - (distanceBehind / trailLength);
            if (alpha < 0.0f) alpha = 0.0f;

            if (!isSunny) { // Ethiopian Flag Colors
                if (colorIdx == 0)      glColor4f(0.0f, 154.0f/255.0f, 68.0f/255.0f, alpha);
                else if (colorIdx == 1) glColor4f(252.0f/255.0f, 209.0f/255.0f, 22.0f/255.0f, alpha);
                else                    glColor4f(206.0f/255.0f, 17.0f/255.0f, 38.0f/255.0f, alpha);
            } else { // USA Colors
                if (colorIdx == 0)      glColor4f(60.0f/255.0f, 59.0f/255.0f, 110.0f/255.0f, alpha);
                else if (colorIdx == 1) glColor4f(1.0f, 1.0f, 1.0f, alpha);
                else                    glColor4f(178.0f/255.0f, 34.0f/255.0f, 52.0f/255.0f, alpha);
            }

            float wave = sinf(x * 0.03f + flagWaveTime * 2.0f) * (distanceBehind * 0.005f);
            float totalThickness = 8.0f + distanceBehind * 0.005f;
            float stripeHeight = totalThickness / 3.0f;

            float trailTopY = 440.0f + wave + totalThickness / 2.0f;
            float stripeTopY = trailTopY - colorIdx * stripeHeight;
            float stripeBottomY = trailTopY - (colorIdx + 1) * stripeHeight;

            glVertex2f(x, stripeBottomY);
            glVertex2f(x, stripeTopY);
        }
        glEnd();
    }
    glDisable(GL_BLEND);

    // Engines
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
    glVertex2i(miniPlaneX + 40, 410); glVertex2i(miniPlaneX + 60, 410); glVertex2i(miniPlaneX + 70, 420);
    glVertex2i(miniPlaneX + 60, 430); glVertex2i(miniPlaneX + 40, 430);
    glEnd();


    // --- Waving Flag in Background (Changes based on destination) ---
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_POLYGON);
    glVertex2f(200, 100); glVertex2f(206, 100); glVertex2f(206, 350); glVertex2f(200, 350);
    glEnd();

    int slices = 30;
    float flagWidth = 80.0f;
    float sliceWidth = flagWidth / slices;
    float flagTop = 340.0f;
    float flagBottom = 280.0f;

    if (!isSunny) {
        // Ethiopian Flag
        float stripeHeight = (flagTop - flagBottom) / 3.0f;
        for (int i = 0; i < slices; i++) {
            float x1 = 206.0f + i * sliceWidth;
            float x2 = 206.0f + (i + 1) * sliceWidth;
            float yOffset1 = sin(flagWaveTime + i * 0.3f) * 4.0f;
            float yOffset2 = sin(flagWaveTime + (i + 1) * 0.3f) * 4.0f;

            glColor3f(0.0f, 154.0f/255.0f, 68.0f/255.0f);
            glBegin(GL_POLYGON);
            glVertex2f(x1, flagBottom + 2 * stripeHeight + yOffset1);
            glVertex2f(x2, flagBottom + 2 * stripeHeight + yOffset2);
            glVertex2f(x2, flagTop + yOffset2); glVertex2f(x1, flagTop + yOffset1);
            glEnd();

            glColor3f(252.0f/255.0f, 209.0f/255.0f, 22.0f/255.0f);
            glBegin(GL_POLYGON);
            glVertex2f(x1, flagBottom + stripeHeight + yOffset1);
            glVertex2f(x2, flagBottom + stripeHeight + yOffset2);
            glVertex2f(x2, flagBottom + 2 * stripeHeight + yOffset2);
            glVertex2f(x1, flagBottom + 2 * stripeHeight + yOffset1);
            glEnd();

            glColor3f(206.0f/255.0f, 17.0f/255.0f, 38.0f/255.0f);
            glBegin(GL_POLYGON);
            glVertex2f(x1, flagBottom + yOffset1); glVertex2f(x2, flagBottom + yOffset2);
            glVertex2f(x2, flagBottom + stripeHeight + yOffset2); glVertex2f(x1, flagBottom + stripeHeight + yOffset1);
            glEnd();
        }

        float centerX = 206.0f + flagWidth / 2.0f;
        float centerY = flagBottom + 1.5f * stripeHeight + sin(flagWaveTime + (slices / 2.0f) * 0.3f) * 4.0f;
        glColor3f(15.0f/255.0f, 71.0f/255.0f, 175.0f/255.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(centerX, centerY);
        for (int i = 0; i <= 20; i++) {
            float angle = 2.0f * 3.14159f * i / 20;
            glVertex2f(8 * cosf(angle) + centerX, 8 * sinf(angle) + centerY);
        }
        glEnd();

        glColor3f(252.0f/255.0f, 209.0f/255.0f, 22.0f/255.0f);
        glBegin(GL_LINE_LOOP);
        float starRadius = 6.0f;
        float starPoints[5][2];
        for(int i=0; i<5; i++) {
            float angle = -3.14159f / 2.0f + i * 2.0f * 3.14159f / 5.0f;
            starPoints[i][0] = centerX + starRadius * cos(angle);
            starPoints[i][1] = centerY + starRadius * sin(angle);
        }
        for(int i=0; i<5; i++) {
            glVertex2f(starPoints[(i*2)%5][0], starPoints[(i*2)%5][1]);
        }
        glEnd();
    } else {
        // USA Flag
        float stripeHeight = (flagTop - flagBottom) / 13.0f;
        for (int i = 0; i < slices; i++) {
            float x1 = 206.0f + i * sliceWidth;
            float x2 = 206.0f + (i + 1) * sliceWidth;
            float yOffset1 = sin(flagWaveTime + i * 0.3f) * 4.0f;
            float yOffset2 = sin(flagWaveTime + (i + 1) * 0.3f) * 4.0f;

            // Draw 13 stripes
            for(int s=0; s<13; s++) {
                if(s % 2 == 0) glColor3f(178.0f/255.0f, 34.0f/255.0f, 52.0f/255.0f); // Old Glory Red
                else glColor3f(1.0f, 1.0f, 1.0f); // White

                float bottomY1 = flagTop - (s + 1) * stripeHeight + yOffset1;
                float bottomY2 = flagTop - (s + 1) * stripeHeight + yOffset2;
                float topY1 = flagTop - s * stripeHeight + yOffset1;
                float topY2 = flagTop - s * stripeHeight + yOffset2;

                glBegin(GL_POLYGON);
                glVertex2f(x1, bottomY1); glVertex2f(x2, bottomY2);
                glVertex2f(x2, topY2); glVertex2f(x1, topY1);
                glEnd();
            }

            // Draw Blue Canton
            if (i < slices * 0.45f) {
                glColor3f(60.0f/255.0f, 59.0f/255.0f, 110.0f/255.0f); // Old Glory Blue
                float bottomY1 = flagTop - 7 * stripeHeight + yOffset1;
                float bottomY2 = flagTop - 7 * stripeHeight + yOffset2;
                float topY1 = flagTop + yOffset1;
                float topY2 = flagTop + yOffset2;

                glBegin(GL_POLYGON);
                glVertex2f(x1, bottomY1); glVertex2f(x2, bottomY2);
                glVertex2f(x2, topY2); glVertex2f(x1, topY1);
                glEnd();

                // Add some little white dots for stars
                glColor3f(1.0f, 1.0f, 1.0f);
                glPointSize(1.5f);
                glBegin(GL_POINTS);
                if (i % 2 == 0) { // sparse out the stars
                    glVertex2f((x1+x2)/2.0f, topY1 - 2.0f);
                    glVertex2f((x1+x2)/2.0f, topY1 - 8.0f);
                    glVertex2f((x1+x2)/2.0f, topY1 - 14.0f);
                    glVertex2f((x1+x2)/2.0f, topY1 - 20.0f);
                }
                glEnd();
            }
        }
    }

    // --- People watching the plane (Silhouettes) ---
    glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42)); // Dark silhouette
    glLineWidth(2);

    int peopleX[] = {120, 150, 170}; // X positions to the left of the flag
    for (int i = 0; i < 3; i++) {
        float px = peopleX[i];
        float py = 100; // Standing on the background grass line

        // Head
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(px, py + 16);
        for (int a = 0; a <= 12; a++) {
            float angle = 2.0f * 3.14159f * a / 12;
            glVertex2f(2.0f * cosf(angle) + px, 2.0f * sinf(angle) + py + 16);
        }
        glEnd();

        // Body and limbs
        glBegin(GL_LINES);
        // Body spine
        glVertex2f(px, py + 14);
        glVertex2f(px, py + 7);

        // Legs
        glVertex2f(px, py + 7); glVertex2f(px - 3, py);
        glVertex2f(px, py + 7); glVertex2f(px + 3, py);

        // Arms
        if (i == 2) {
            // Pointing at plane
            glVertex2f(px, py + 12); glVertex2f(px + 6, py + 14);
            // Resting arm
            glVertex2f(px, py + 12); glVertex2f(px - 3, py + 8);
        } else if (i == 1) {
            // Waving arm
            glVertex2f(px, py + 12); glVertex2f(px + 4, py + 16);
            // Resting arm
            glVertex2f(px, py + 12); glVertex2f(px - 3, py + 8);
        } else {
            // Standing with hands down
            glVertex2f(px, py + 12); glVertex2f(px - 3, py + 6);
            glVertex2f(px, py + 12); glVertex2f(px + 3, py + 6);
        }
        glEnd();
    }

    if (!isSunny) {
        // --- Modern Airport Terminal Architecture (Ethiopia) ---
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glVertex2i(500, 100); glVertex2i(650, 100); glVertex2i(650, 180); glVertex2i(500, 150);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
        glVertex2i(650, 100); glVertex2i(850, 100); glVertex2i(850, 250); glVertex2i(650, 250);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glVertex2i(850, 100); glVertex2i(950, 100); glVertex2i(950, 180); glVertex2i(850, 220);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(71), normalizeRGB(85), normalizeRGB(105));
        glVertex2i(480, 140); glVertex2i(480, 150); glVertex2i(650, 190); glVertex2i(850, 260);
        glVertex2i(970, 190); glVertex2i(970, 180); glVertex2i(850, 250); glVertex2i(650, 180);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(249), normalizeRGB(115), normalizeRGB(22));
        glVertex2i(650, 245); glVertex2i(850, 245); glVertex2i(850, 250); glVertex2i(650, 250);
        glEnd();

        glColor3f(normalizeRGB(254), normalizeRGB(243), normalizeRGB(199)); // Glow
        for (int i = 520; i < 630; i += 30) {
            glBegin(GL_POLYGON);
            glVertex2i(i, 110); glVertex2i(i + 20, 110); glVertex2i(i + 20, 140); glVertex2i(i, 140);
            glEnd();
        }
        for (int i = 670; i < 830; i += 40) {
            glBegin(GL_POLYGON);
            glVertex2i(i, 110); glVertex2i(i + 30, 110); glVertex2i(i + 30, 230); glVertex2i(i, 230);
            glEnd();
        }
        for (int i = 870; i < 940; i += 30) {
            glBegin(GL_POLYGON);
            glVertex2i(i, 110); glVertex2i(i + 20, 110); glVertex2i(i + 20, 170); glVertex2i(i, 170);
            glEnd();
        }

        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glLineWidth(3);
        for (int i = 670; i < 830; i += 40) {
            for (int y = 130; y < 230; y += 20) {
                glBegin(GL_LINES);
                glVertex2i(i, y); glVertex2i(i + 30, y);
                glEnd();
            }
            glBegin(GL_LINES);
            glVertex2i(i + 15, 110); glVertex2i(i + 15, 230);
            glEnd();
        }

        // --- Control Tower ---
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glVertex2i(450, 100); glVertex2i(480, 100); glVertex2i(480, 240); glVertex2i(450, 240);
        glEnd();
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(217), normalizeRGB(119), normalizeRGB(6));
        glVertex2i(440, 240); glVertex2i(490, 240); glVertex2i(490, 250); glVertex2i(440, 250);
        glEnd();
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(71), normalizeRGB(85), normalizeRGB(105));
        glVertex2i(450, 250); glVertex2i(480, 250); glVertex2i(500, 290); glVertex2i(430, 290);
        glEnd();
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
        glVertex2i(430, 290); glVertex2i(500, 290); glVertex2i(500, 310); glVertex2i(430, 310);
        glEnd();

        glLineWidth(10);
        glBegin(GL_LINES);
        glColor3f(normalizeRGB(251), normalizeRGB(191), normalizeRGB(36));
        glVertex2f(440, 300); glVertex2f(490, 300);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glVertex2i(430, 310); glVertex2i(500, 310); glVertex2i(480, 320); glVertex2i(450, 320);
        glEnd();
        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
        glVertex2i(450, 320); glVertex2i(480, 320); glVertex2i(480, 330); glVertex2i(450, 330);
        glEnd();

        glLineWidth(5);
        glBegin(GL_LINES);
        glColor3f(normalizeRGB(71), normalizeRGB(85), normalizeRGB(105));
        glVertex2f(460, 380); glVertex2f(460, 410);
        glVertex2f(470, 380); glVertex2f(470, 430);
        glEnd();

        // Radar dish
        glColor3f(normalizeRGB(30), normalizeRGB(41), normalizeRGB(59));
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(465, 360);
        for (int i = 0; i <= 100; i++) {
            float angle = 2.0f * 3.14159f * i / 100;
            glVertex2f(20 * cosf(angle) + 465, 20 * sinf(angle) + 360);
        }
        glEnd();

        // Red Flashing Obstruction Light
        if ((glutGet(GLUT_ELAPSED_TIME) / 500) % 2 == 0) glColor3f(1.0f, 0.1f, 0.1f);
        else glColor3f(0.2f, 0.0f, 0.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(470, 430);
        for (int i = 0; i <= 100; i++) {
            float angle = 2.0f * 3.14159f * i / 100;
            glVertex2f(5 * cosf(angle) + 470, 5 * sinf(angle) + 430);
        }
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(normalizeRGB(51), normalizeRGB(65), normalizeRGB(85));
        glVertex2i(450, 330); glVertex2i(480, 330); glVertex2i(490, 350); glVertex2i(440, 350);
        glEnd();
    } else {
        // --- White House (USA) ---
        // Main Building Body
        glColor3f(0.95f, 0.95f, 0.95f);
        glBegin(GL_POLYGON);
        glVertex2i(450, 100); glVertex2i(750, 100); glVertex2i(750, 180); glVertex2i(450, 180);
        glEnd();

        // Central Portico
        glBegin(GL_POLYGON);
        glVertex2i(550, 100); glVertex2i(650, 100); glVertex2i(650, 200); glVertex2i(550, 200);
        glEnd();

        // Triangle Roof (Pediment)
        glColor3f(0.9f, 0.9f, 0.9f);
        glBegin(GL_TRIANGLES);
        glVertex2i(540, 200); glVertex2i(660, 200); glVertex2i(600, 240);
        glEnd();

        // Columns
        glColor3f(0.85f, 0.85f, 0.85f);
        for(int cx = 560; cx < 650; cx += 20) {
            glBegin(GL_POLYGON);
            glVertex2i(cx, 100); glVertex2i(cx + 10, 100); glVertex2i(cx + 10, 200); glVertex2i(cx, 200);
            glEnd();
        }

        // Windows for wings
        glColor3f(0.2f, 0.3f, 0.4f);

        for(int wy = 120; wy <= 150; wy += 30) {
            for(int wx = 470; wx < 540; wx += 25) {
                glBegin(GL_POLYGON);
                glVertex2i(wx, wy); glVertex2i(wx+15, wy); glVertex2i(wx+15, wy+20); glVertex2i(wx, wy+20);
                glEnd();
            }
            for(int wx = 670; wx < 740; wx += 25) {
                glBegin(GL_POLYGON);
                glVertex2i(wx, wy); glVertex2i(wx+15, wy); glVertex2i(wx+15, wy+20); glVertex2i(wx, wy+20);
                glEnd();
            }
        }

        // Roof base lines
        glColor3f(0.8f, 0.8f, 0.8f);
        glBegin(GL_POLYGON);
        glVertex2i(445, 180); glVertex2i(755, 180); glVertex2i(755, 185); glVertex2i(445, 185);
        glEnd();

        // Flag on White House
        glColor3f(0.5f, 0.5f, 0.5f);
        glLineWidth(2);
        glBegin(GL_LINES);
        glVertex2i(600, 240); glVertex2i(600, 280);
        glEnd();
        // American Flag details
        // White background
        glBegin(GL_POLYGON);
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2i(600, 265); glVertex2i(625, 265); glVertex2i(625, 280); glVertex2i(600, 280);
        glEnd();

        // Red Stripes
        glColor3f(178.0f/255.0f, 34.0f/255.0f, 52.0f/255.0f); // Old Glory Red
        for (int y = 265; y <= 278; y += 3) {
            glBegin(GL_POLYGON);
            glVertex2i(600, y); glVertex2i(625, y); glVertex2i(625, y+1); glVertex2i(600, y+1);
            glEnd();
        }

        // Blue Canton
        glBegin(GL_POLYGON);
        glColor3f(60.0f/255.0f, 59.0f/255.0f, 110.0f/255.0f); // Old Glory Blue
        glVertex2i(600, 271); glVertex2i(611, 271); glVertex2i(611, 280); glVertex2i(600, 280);
        glEnd();

        // --- Statue of Liberty (USA) ---
        // Base structure
        glColor3f(normalizeRGB(160), normalizeRGB(140), normalizeRGB(110)); // Darker base
        glBegin(GL_POLYGON);
        glVertex2i(820, 100); glVertex2i(900, 100); glVertex2i(890, 120); glVertex2i(830, 120);
        glEnd();

        // Pedestal
        glColor3f(normalizeRGB(210), normalizeRGB(180), normalizeRGB(140)); // Tan
        glBegin(GL_POLYGON);
        glVertex2i(830, 120); glVertex2i(890, 120); glVertex2i(880, 160); glVertex2i(840, 160);
        glEnd();
        glBegin(GL_POLYGON);
        glVertex2i(840, 160); glVertex2i(880, 160); glVertex2i(870, 200); glVertex2i(850, 200);
        glEnd();

        // Statue Body (Copper Green)
        glColor3f(normalizeRGB(110), normalizeRGB(185), normalizeRGB(155));
        glBegin(GL_POLYGON);
        glVertex2i(850, 200); glVertex2i(870, 200); glVertex2i(865, 300); glVertex2i(855, 300);
        glEnd();

        // Robe folds (lines)
        glColor3f(normalizeRGB(90), normalizeRGB(160), normalizeRGB(130));
        glLineWidth(2);
        glBegin(GL_LINES);
        glVertex2i(855, 210); glVertex2i(860, 280);
        glVertex2i(862, 210); glVertex2i(863, 290);
        glVertex2i(866, 210); glVertex2i(865, 270);
        glEnd();

        // Arm holding torch
        glLineWidth(6);
        glColor3f(normalizeRGB(110), normalizeRGB(185), normalizeRGB(155));
        glBegin(GL_LINES);
        glVertex2i(865, 270); glVertex2i(885, 320);
        glEnd();

        // Torch handle
        glLineWidth(3);
        glColor3f(normalizeRGB(90), normalizeRGB(160), normalizeRGB(130));
        glBegin(GL_LINES);
        glVertex2i(885, 320); glVertex2i(885, 335);
        glEnd();

        // Torch Flame
        glColor3f(1.0f, 0.7f, 0.1f); // bright yellow/orange
        glBegin(GL_TRIANGLES);
        glVertex2i(880, 335); glVertex2i(890, 335); glVertex2i(885, 350);
        glEnd();
        glColor3f(1.0f, 0.3f, 0.0f); // orange center
        glBegin(GL_TRIANGLES);
        glVertex2i(882, 335); glVertex2i(888, 335); glVertex2i(885, 345);
        glEnd();

        // Tablet in left arm
        glColor3f(normalizeRGB(100), normalizeRGB(175), normalizeRGB(145));
        glBegin(GL_POLYGON);
        glVertex2i(845, 250); glVertex2i(855, 250); glVertex2i(853, 270); glVertex2i(843, 270);
        glEnd();

        // Head
        glColor3f(normalizeRGB(110), normalizeRGB(185), normalizeRGB(155));
        glBegin(GL_POLYGON);
        glVertex2i(855, 300); glVertex2i(865, 300); glVertex2i(865, 315); glVertex2i(855, 315);
        glEnd();

        // Crown Spikes
        glColor3f(normalizeRGB(110), normalizeRGB(185), normalizeRGB(155));
        glLineWidth(2);
        glBegin(GL_LINES);
        glVertex2i(860, 315); glVertex2i(860, 325);
        glVertex2i(857, 313); glVertex2i(852, 320);
        glVertex2i(863, 313); glVertex2i(868, 320);
        glVertex2i(855, 310); glVertex2i(845, 310);
        glVertex2i(865, 310); glVertex2i(875, 310);
        glEnd();
    }

    // --- Grass ---
    if (isSunny) glColor3f(normalizeRGB(34), normalizeRGB(139), normalizeRGB(34)); // Bright Green
    else glColor3f(normalizeRGB(20), normalizeRGB(80), normalizeRGB(30));
    glBegin(GL_POLYGON);
    glVertex2i(0, 0); glVertex2i(1000, 0); glVertex2i(1000, 20); glVertex2i(0, 20);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2i(0, 80); glVertex2i(1000, 80); glVertex2i(1000, 100); glVertex2i(0, 100);
    glEnd();

    // --- Runway ---
    glLineWidth(7);
    glBegin(GL_LINES);
    glColor3f(0.9f, 0.9f, 0.9f);
    for(int x = 0; x <= 900; x += 100) {
        glVertex2f(x, 50); glVertex2f(x + 50, 50);
    }
    glEnd();

    glColor3f(normalizeRGB(250), normalizeRGB(204), normalizeRGB(21));
    int lightOffsetsX[] = {70, 170, 270, 370, 890, 950};
    for(int i = 0; i < 6; i++) {
        glBegin(GL_POLYGON);
        glVertex2i(lightOffsetsX[i], 100); glVertex2i(lightOffsetsX[i] + 20, 100);
        glVertex2i(lightOffsetsX[i] + 20, 110); glVertex2i(lightOffsetsX[i], 110);
        glEnd();
    }

    // --- Ground Service Vehicle ---
    // Cab Glass
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(14), normalizeRGB(165), normalizeRGB(233));
    glVertex2i(utilityCarX, 110); glVertex2i(utilityCarX + 20, 110); glVertex2i(utilityCarX + 20, 130);
    glEnd();
    // Utility Flatbed Body
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(249), normalizeRGB(115), normalizeRGB(22)); // Airport Safety Orange
    glVertex2i(utilityCarX + 20, 110); glVertex2i(utilityCarX + 40, 110); glVertex2i(utilityCarX + 40, 120); glVertex2i(utilityCarX + 20, 120);
    glEnd();
    // Top warning beacon
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(234), normalizeRGB(179), normalizeRGB(8));
    glVertex2i(utilityCarX, 130); glVertex2i(utilityCarX + 20, 130); glVertex2i(utilityCarX + 20, 140); glVertex2i(utilityCarX, 140);
    glEnd();
    // Front panel assembly
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(15), normalizeRGB(23), normalizeRGB(42));
    glVertex2i(utilityCarX + 50, 110); glVertex2i(utilityCarX + 60, 110); glVertex2i(utilityCarX + 60, 120); glVertex2i(utilityCarX + 50, 120); glVertex2i(utilityCarX + 20, 140); glVertex2i(utilityCarX + 20, 130);
    glEnd();

    // Industrial Wheels
    glColor3f(0.1f, 0.1f, 0.12f);
    int wheelOffsetsX[] = {10, 40};
    for(int i=0; i<2; i++) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(utilityCarX + wheelOffsetsX[i], 100);
        for (int j = 0; j <= 100; j++) {
            float angle = 2.0f * 3.14159f * j / 100;
            glVertex2f(5 * cosf(angle) + utilityCarX + wheelOffsetsX[i], 5 * sinf(angle) + 100);
        }
        glEnd();
    }
}

void DrawRainySky()
{
    // Dark Stormy Sky
    glBegin(GL_POLYGON);
    glColor3f(normalizeRGB(30), normalizeRGB(40), normalizeRGB(50));
    glVertex2i(0, 0); glVertex2i(1000, 0);
    glColor3f(normalizeRGB(10), normalizeRGB(15), normalizeRGB(25));
    glVertex2i(1000, 500); glVertex2i(0, 500);
    glEnd();

    // Falling Rain Lines
    glColor3f(0.5f, 0.6f, 0.8f);
    glLineWidth(2);
    glBegin(GL_LINES);
    for(int i = 0; i < 100; i++) {
        float rx = (i * 10) + (i % 5) * 5;
        float ry = rainOffsets[i];
        glVertex2f(rx, ry);
        glVertex2f(rx - 5, ry + 20); // Slant indicates speed
    }
    glEnd();
}

void RenderScene(void)
{
    // -------------------------------------------------------------
    // 1. ANIMATION STATE MACHINE UPDATE
    // -------------------------------------------------------------
    if (currentState == TAKEOFF) {
        if (planeX < 150) { // Take off much earlier
            planeX += planeSpeed;
            planeSpeed += acceleration; // Speed up on runway
        } else {
            planeX += planeSpeed;
            if (planePitch < 12.0f) planePitch += 0.03f; // Pitch nose up slowly
            planeY += (planeSpeed * (planePitch / 12.0f) * 0.35f); // Smooth climb based on pitch
        }

        if (planeX > 1200) {
            currentState = IN_FLIGHT;
            flightStartTime = glutGet(GLUT_ELAPSED_TIME);
            planeX = -300.0f; // Start off-screen left
            planeY = 120.0f; // Start higher so it reaches the middle
            planePitch = 12.0f; // Maintain takeoff pitch
            // Initialize rain positions
            for(int i=0; i<100; i++) {
                rainOffsets[i] = rand() % 500;
                rainSpeeds[i] = 10.0f + (rand() % 10);
            }
        }
    }
    else if (currentState == IN_FLIGHT) {
        // Update rain
        for(int i=0; i<100; i++) {
            rainOffsets[i] -= rainSpeeds[i];
            if (rainOffsets[i] < -20) rainOffsets[i] = 520;
        }

        long elapsedTime = glutGet(GLUT_ELAPSED_TIME) - flightStartTime;

        if (planeX < 400.0f) {
            planeX += planeSpeed; // fly into screen
            planeY += (planeSpeed * (planePitch / 12.0f) * 0.25f); // climb diagonally (more gently)
            if (planeX > 150.0f && planePitch > 0.0f) {
                 planePitch -= 0.03f; // start leveling out as it nears center
            }
            // Constantly update the base height and shake timer while moving into position
            baseFlightY = planeY;
            flightShakeOffset = glutGet(GLUT_ELAPSED_TIME);
        } else {
            if (elapsedTime > 6000) {
                // Last 2 seconds of flight: resume forward movement and point nose down
                planeX += planeSpeed; // Resume flying forward so it descends diagonally!
                if (planePitch > -6.0f) planePitch -= 0.05f;
                baseFlightY += (planeSpeed * (planePitch / 6.0f) * 0.8f);
            } else {
                // Level out completely
                if (planePitch > 0.0f) planePitch -= 0.03f;
                if (planePitch < 0.0f) planePitch = 0.0f;
            }

            // Add turbulence to the exact height we reached, starting the sine wave exactly at 0
            planeY = baseFlightY + sin((glutGet(GLUT_ELAPSED_TIME) - flightShakeOffset) * 0.015f) * 4.0f;
        }

        // 8 seconds of flight (Longer duration in the storm)
        if (elapsedTime > 8000) {
            currentState = LANDING;
            planeX = -300.0f; // Start at left edge of the screen
            planeY = 300.0f;  // Reset height so it has enough room to land on-screen
            planePitch = -6.0f; // Reset pitch for the landing approach
            planeSpeed = 0.15f; // Approach speed
        }
    }
    else if (currentState == LANDING) {
        planeX += planeSpeed;

        if (planeY > 70.0f) {
            planeY -= (planeSpeed * 0.35f); // Descend steeply so we land on screen
            if (planePitch < 0.0f && planeY < 120.0f) planePitch += 0.02f; // Level out before touching

            if (planeY <= 70.0f) {
                planeY = 70.0f;
                planePitch = 0.0f; // Touch down perfectly horizontal
            }
        } else {
            // Rolling out on runway
            if (planePitch > 0.0f) planePitch = 0.0f;
            if (planeSpeed > 0.0f) {
                planeSpeed -= 0.0001f; // Apply brakes very gently to roll out further
            } else {
                planeSpeed = 0.0f;
                currentState = STOPPED;
            }
        }
    }

    // Update background elements
    if (cloud1X <= 1000) cloud1X += 0.01f; else cloud1X = -50.0f;
    if (cloud2X <= 1000) cloud2X += 0.01f; else cloud2X = -500.0f;
    if (miniPlaneX >= -1200) miniPlaneX -= 0.1f; else miniPlaneX = 2000.0f;
    if (utilityCarX >= -100) utilityCarX -= 0.02f; else utilityCarX = 2000.0f;
    flagWaveTime += 0.015f;

    glutPostRedisplay();

    // -------------------------------------------------------------
    // 2. RENDERING GRAPHICS ELEMENTS
    // -------------------------------------------------------------
    glClear(GL_COLOR_BUFFER_BIT);

    if (currentState == TAKEOFF) {
        DrawAirport(false); // Sunset
        DrawAirplane();
    } else if (currentState == IN_FLIGHT) {
        DrawRainySky();
        DrawAirplane();
    } else if (currentState == LANDING || currentState == STOPPED) {
        DrawAirport(true); // Sunny Day
        DrawAirplane();
    }

    glutSwapBuffers();
}

// --- Entry Point Application Setup ---
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(1400, 680);
    glutCreateWindow("Airport Management Simulation - Ethiopian Airlines Edition");

    initEnvironment();
    glutDisplayFunc(RenderScene);
    glutMainLoop();

    return 0;
}
