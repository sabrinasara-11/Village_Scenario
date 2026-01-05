#include <windows.h>
#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159265359f;

// Animation variables
GLfloat boyPosition = -0.6f;
GLfloat cowPosition = -0.3f;
GLfloat ropeStretch = 0.0f;
GLfloat pullStrength = 0.0f;
GLfloat resistanceStrength = 0.0f;
bool isPulling = false;
bool soundPlaying = false;
bool isNightMode = false;

// Cloud animation variables
GLfloat cloud1X = -1.2f;
GLfloat cloud2X = -0.8f;
GLfloat cloud3X = 0.5f;
GLfloat cloudSpeed = 0.005f;

// Animation speed
GLfloat animationSpeed = 0.01f;

void playCowSound() {
    // Play the cow mooing sound
    PlaySound("mixkit-multiple-moo-in-the-barn-1750.wav", NULL, SND_ASYNC|SND_FILENAME|SND_LOOP);
    soundPlaying = true;
}

void stopCowSound() {
    // Stop the sound
    PlaySound(NULL, NULL, 0);
    soundPlaying = false;
}

void toggleNightMode() {
    isNightMode = !isNightMode;
}

void updateClouds() {
    // Move clouds from right to left
    cloud1X -= cloudSpeed;
    cloud2X -= cloudSpeed * 0.7f; // Slower cloud
    cloud3X -= cloudSpeed * 1.2f; // Faster cloud

    // Reset clouds when they go off screen
    if (cloud1X < -1.5f) cloud1X = 1.5f;
    if (cloud2X < -1.5f) cloud2X = 1.5f;
    if (cloud3X < -1.5f) cloud3X = 1.5f;
}

void updateAnimation(int value) {
    if (isPulling) {
        // Boy pulls forward
        if (boyPosition < -0.4f) {
            boyPosition += animationSpeed * 0.5f;
        }

        // Cow resists and moves slightly back
        if (cowPosition > -0.35f) {
            cowPosition -= animationSpeed * 0.3f;
        }

        // Rope stretches
        ropeStretch += animationSpeed * 0.2f;
        if (ropeStretch > 0.1f) ropeStretch = 0.1f;

        // Pull strength increases
        pullStrength += animationSpeed;
        if (pullStrength > 1.0f) pullStrength = 1.0f;

        // Resistance strength also increases
        resistanceStrength += animationSpeed * 0.8f;
        if (resistanceStrength > 1.0f) resistanceStrength = 1.0f;
    } else {
        // Return to original positions gradually
        if (boyPosition < -0.6f) {
            boyPosition += animationSpeed * 0.3f;
        }
        if (boyPosition > -0.6f) {
            boyPosition -= animationSpeed * 0.3f;
        }

        if (cowPosition < -0.3f) {
            cowPosition += animationSpeed * 0.2f;
        }
        if (cowPosition > -0.3f) {
            cowPosition -= animationSpeed * 0.2f;
        }

        // Rope relaxes
        if (ropeStretch > 0.0f) {
            ropeStretch -= animationSpeed * 0.3f;
        }
        if (ropeStretch < 0.0f) ropeStretch = 0.0f;

        // Strengths decrease
        if (pullStrength > 0.0f) {
            pullStrength -= animationSpeed * 0.5f;
        }
        if (pullStrength < 0.0f) pullStrength = 0.0f;

        if (resistanceStrength > 0.0f) {
            resistanceStrength -= animationSpeed * 0.4f;
        }
        if (resistanceStrength < 0.0f) resistanceStrength = 0.0f;
    }

    // Update cloud positions
    updateClouds();

    glutPostRedisplay();
    glutTimerFunc(16, updateAnimation, 0); // ~60 FPS
}

void handleKeypress(unsigned char key, int x, int y) {
    switch (key) {
        case ' ': // Spacebar to start/stop pulling
            isPulling = !isPulling;
            if (isPulling) {
                playCowSound(); // Start cow mooing sound
            } else {
                stopCowSound(); // Stop cow mooing sound
            }
            break;
        case 'r': // Reset positions
            boyPosition = -0.6f;
            cowPosition = -0.3f;
            ropeStretch = 0.0f;
            pullStrength = 0.0f;
            resistanceStrength = 0.0f;
            isPulling = false;
            stopCowSound(); // Stop sound when resetting
            break;
        case 'n': // Toggle night mode
        case 'N': // Toggle night mode
            toggleNightMode();
            break;
        case '+': // Increase cloud speed
        case '=': // Increase cloud speed
            cloudSpeed += 0.001f;
            if (cloudSpeed > 0.02f) cloudSpeed = 0.02f;
            break;
        case '-': // Decrease cloud speed
        case '_': // Decrease cloud speed
            cloudSpeed -= 0.001f;
            if (cloudSpeed < 0.001f) cloudSpeed = 0.001f;
            break;
        case 'c': // Toggle cloud movement
        case 'C': // Toggle cloud movement
            cloudSpeed = (cloudSpeed > 0.0f) ? 0.0f : 0.005f;
            break;
    }
    glutPostRedisplay();
}

void drawCircle(float cx, float cy, float r, int num_segments = 100) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float theta = 2.0f * PI * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawBoy(float x, float y) {

    // Add pulling animation to body position
    float pullOffset = pullStrength * 0.02f; // Slight forward lean when pulling

    //leg
     glColor3f(1.0f, 0.87f, 0.77f);
     glBegin(GL_POLYGON);
    glVertex2f(0.53702f + pullOffset, -0.74841f);
    glVertex2f(0.51649f + pullOffset, -0.75405f);
    glVertex2f(0.49596f + pullOffset, -0.76169f);
    glVertex2f(0.4698f + pullOffset, -0.78142f);
    glVertex2f(0.44972f + pullOffset, -0.79286f);
    glVertex2f(0.42667f + pullOffset, -0.8055f);
    glVertex2f(0.40064f + pullOffset, -0.81071f);
    glVertex2f(0.37759f + pullOffset, -0.8412f);
    glVertex2f(0.38651f + pullOffset, -0.85459f);
    glVertex2f(0.41626f + pullOffset, -0.8531f);
    glVertex2f(0.4527f + pullOffset, -0.84269f);
    glVertex2f(0.4817f + pullOffset, -0.81443f);
    glVertex2f(0.51591f + pullOffset, -0.81517f);
    glVertex2f(0.54416f + pullOffset, -0.80997f);
    glVertex2f(0.56499f + pullOffset, -0.79881f);
    glVertex2f(0.58209f + pullOffset, -0.77576f);
    glVertex2f(0.60886f + pullOffset, -0.77948f);
    glVertex2f(0.59834f + pullOffset, -0.71626f);
    glVertex2f(0.56864f + pullOffset, -0.72776f);
    glVertex2f(0.55352f + pullOffset, -0.73593f);
    glVertex2f(0.53702f + pullOffset, -0.74841f);

    glEnd();

     glColor3f(1.0f, 0.87f, 0.77f);
     glBegin(GL_POLYGON);
    glVertex2f(0.60032f + pullOffset, -0.83451f);
    glVertex2f(0.60277f + pullOffset, -0.85608f);
    glVertex2f(0.5964f + pullOffset, -0.87912f);
    glVertex2f(0.59108f + pullOffset, -0.90352f);
    glVertex2f(0.61227f + pullOffset, -0.9042f);
    glVertex2f(0.63141f + pullOffset, -0.89805f);
    glVertex2f(0.65f + pullOffset, -0.9f);
    glVertex2f(0.6396f + pullOffset, -0.85567f);
    glVertex2f(0.65123f + pullOffset, -0.83448f);
    glVertex2f(0.68473f + pullOffset, -0.83858f);
    glVertex2f(0.71343f + pullOffset, -0.83516f);
    glVertex2f(0.72505f + pullOffset, -0.80782f);
    glVertex2f(0.74761f + pullOffset, -0.81124f);
    glVertex2f(0.76675f + pullOffset, -0.78937f);
    glVertex2f(0.7606f + pullOffset, -0.75177f);
    glVertex2f(0.72679f + pullOffset, -0.7448f);
    glVertex2f(0.70915f + pullOffset, -0.75558f);
    glVertex2f(0.69885f + pullOffset, -0.76882f);
    glVertex2f(0.67679f + pullOffset, -0.77617f);
    glVertex2f(0.66405f + pullOffset, -0.79186f);
    glVertex2f(0.6464f + pullOffset, -0.81245f);
     glVertex2f(0.62287f + pullOffset, -0.82078f);
    glVertex2f(0.60032f + pullOffset, -0.83451f);

    glEnd();

    // Body - change color based on pulling strength
    if (isPulling) {
        glColor3f(0.0f, 0.0f, 0.8f + pullStrength * 0.2f); // Darker blue when pulling
    } else {
        glColor3f(0.0f, 0.0f, 1.0f); // Normal blue
    }
    glBegin(GL_POLYGON);
    glVertex2f(0.65867f + pullOffset, -0.68454f);
    glVertex2f(0.6f + pullOffset, -0.7f);
    glVertex2f(0.61531f + pullOffset, -0.79707f);
    glVertex2f(0.64668f + pullOffset, -0.78969f);
    glVertex2f(0.69464f + pullOffset, -0.75972f);
    glVertex2f(0.70915f + pullOffset, -0.75558f);
    glVertex2f(0.72679f + pullOffset, -0.7448f);
    glVertex2f(0.74999f + pullOffset, -0.74449f);
    glVertex2f(0.78f + pullOffset, -0.78f);
    glVertex2f(0.76982f + pullOffset, -0.7302f);
    glVertex2f(0.73154f + pullOffset, -0.72743f);
    glVertex2f(0.69833f + pullOffset, -0.74265f);
    glVertex2f(0.68311f + pullOffset, -0.73942f);
    glVertex2f(0.67804f + pullOffset, -0.70944f);
    glVertex2f(0.65867f + pullOffset, -0.68454f);

    glEnd();

     glColor3f(1.0f, 0.87f, 0.77f);//hand
     glBegin(GL_POLYGON);
    glVertex2f(0.69926f + pullOffset, -0.61068f);
    glVertex2f(0.68172f + pullOffset, -0.61769f);
    glVertex2f(0.66419f + pullOffset, -0.59866f);
    glVertex2f(0.64365f + pullOffset, -0.60467f);
    glVertex2f(0.63514f + pullOffset, -0.62771f);
    glVertex2f(0.64315f + pullOffset, -0.65276f);
    glVertex2f(0.66119f + pullOffset, -0.66628f);
    glVertex2f(0.68022f + pullOffset, -0.64474f);
    glVertex2f(0.70026f + pullOffset, -0.65676f);
    glVertex2f(0.73833f + pullOffset, -0.65276f);
    glVertex2f(0.78993f + pullOffset, -0.65125f);
    glVertex2f(0.78341f + pullOffset, -0.60517f);
    glVertex2f(0.75386f + pullOffset, -0.61068f);
    glVertex2f(0.69926f + pullOffset, -0.61068f);
   glEnd();

    glColor3f(1.0f, 0.87f, 0.77f);//hand
     glBegin(GL_POLYGON);
    glVertex2f(0.72691f + pullOffset, -0.58444f);
    glVertex2f(0.70969f + pullOffset, -0.5956f);
    glVertex2f(0.69465f + pullOffset, -0.60264f);
    glVertex2f(0.67694f + pullOffset, -0.59997f);
    glVertex2f(0.68172f + pullOffset, -0.61769f);
    glVertex2f(0.69926f + pullOffset, -0.61068f);
    glVertex2f(0.75044f + pullOffset, -0.60628f);
    glVertex2f(0.75044f + pullOffset, -0.60118f);
    glVertex2f(0.74729f + pullOffset, -0.5859f);
    glVertex2f(0.72691f + pullOffset, -0.58444f);
   glEnd();


   // Body up
 glColor3f(0.482f, 0.761f, 0.878f);
    glBegin(GL_POLYGON);
    glVertex2f(0.69497f + pullOffset, -0.65423f);
    glVertex2f(0.6831f + pullOffset, -0.67422f);
    glVertex2f(0.65867f + pullOffset, -0.68454f);
    glVertex2f(0.67804f + pullOffset, -0.70944f);
    glVertex2f(0.68311f + pullOffset, -0.73942f);
    glVertex2f(0.69759f + pullOffset, -0.74695f);
    glVertex2f(0.71401f + pullOffset, -0.73812f);
    glVertex2f(0.73154f + pullOffset, -0.72743f);
    glVertex2f(0.76916f + pullOffset, -0.72538f);
    glVertex2f(0.77941f + pullOffset, -0.76646f);
    glVertex2f(0.78713f + pullOffset, -0.76322f);
    glVertex2f(0.78962f + pullOffset, -0.7408f);
    glVertex2f(0.79485f + pullOffset, -0.70642f);
    glVertex2f(0.81595f + pullOffset, -0.69836f);
    glVertex2f(0.85021f + pullOffset, -0.67619f);
    glVertex2f(0.87539f + pullOffset, -0.64698f);
    glVertex2f(0.88748f + pullOffset, -0.61121f);
    glVertex2f(0.8764f + pullOffset, -0.57192f);
    glVertex2f(0.83661f + pullOffset, -0.58301f);
    glVertex2f(0.81797f + pullOffset, -0.5956f);
    glVertex2f(0.78573f + pullOffset, -0.59963f);
    glVertex2f(0.78422f + pullOffset, -0.62834f);
    glVertex2f(0.79329f + pullOffset, -0.65705f);
    glVertex2f(0.69497f + pullOffset, -0.65423f);

    glEnd();

     glColor3f(0.482f, 0.761f, 0.878f);
    glBegin(GL_POLYGON);
    glVertex2f(0.76822f + pullOffset, -0.57791f);
    glVertex2f(0.75385f + pullOffset, -0.57681f);
    glVertex2f(0.74795f + pullOffset, -0.58492f);
     glVertex2f(0.7402f + pullOffset, -0.5826f);
      glVertex2f(0.74681f + pullOffset, -0.60127f);
    glVertex2f(0.75145f + pullOffset, -0.60426f);
     glVertex2f(0.76202f + pullOffset, -0.6128f);
    glVertex2f(0.7614f + pullOffset, -0.60869f);
    glVertex2f(0.77135f + pullOffset, -0.60279f);
    glVertex2f(0.78573f + pullOffset, -0.59963f);
    glVertex2f(0.78462f + pullOffset, -0.59044f);
    glVertex2f(0.77651f + pullOffset, -0.58252f);
    glVertex2f(0.77517f + pullOffset, -0.5779f);
    glVertex2f(0.76822f + pullOffset, -0.57791f);
    glEnd();


    glColor3f(1.0f, 0.87f, 0.77f);
     glBegin(GL_POLYGON);
    glVertex2f(0.77744f + pullOffset, -0.48769f);
    glVertex2f(0.7717f + pullOffset, -0.50574f);
    glVertex2f(0.77293f + pullOffset, -0.52953f);
    glVertex2f(0.76596f + pullOffset, -0.57302f);
    glVertex2f(0.78401f + pullOffset, -0.58984f);
    glVertex2f(0.81797f + pullOffset, -0.5956f);
    glVertex2f(0.83661f + pullOffset, -0.58301f);
    glVertex2f(0.86f + pullOffset, -0.58f);
    glVertex2f(0.87672f + pullOffset, -0.55989f);
    glVertex2f(0.88f + pullOffset, -0.54f);
    glVertex2f(0.87877f + pullOffset, -0.52871f);
    glVertex2f(0.86318f + pullOffset, -0.53774f);
    glVertex2f(0.85375f + pullOffset, -0.5283f);
    glVertex2f(0.83488f + pullOffset, -0.52051f);
    glVertex2f(0.8238f + pullOffset, -0.50738f);
    glVertex2f(0.81108f + pullOffset, -0.4881f);
    glVertex2f(0.80452f + pullOffset, -0.47825f);
    glVertex2f(0.78975f + pullOffset, -0.48974f);
    glVertex2f(0.77744f + pullOffset, -0.48769f);

    glEnd();

    // hair
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glBegin(GL_POLYGON);
    glVertex2f(0.77744f + pullOffset, -0.48769f);
    glVertex2f(0.7717f + pullOffset, -0.50574f);
    glVertex2f(0.76261f + pullOffset, -0.50028f);
    glVertex2f(0.75597f + pullOffset, -0.48388f);
    glVertex2f(0.7622f + pullOffset, -0.46864f);
    glVertex2f(0.77003f + pullOffset, -0.45341f);
    glVertex2f(0.76769f + pullOffset, -0.43193f);
    glVertex2f(0.78057f + pullOffset, -0.42451f);
    glVertex2f(0.78018f + pullOffset, -0.40733f);
    glVertex2f(0.79424f + pullOffset, -0.40811f);
    glVertex2f(0.8083f + pullOffset, -0.39717f);
    glVertex2f(0.82392f + pullOffset, -0.39717f);
    glVertex2f(0.84619f + pullOffset, -0.39991f);
    glVertex2f(0.86f + pullOffset, -0.4f);
    glVertex2f(0.87626f + pullOffset, -0.41983f);
    glVertex2f(0.88173f + pullOffset, -0.40811f);
    glVertex2f(0.89422f + pullOffset, -0.42295f);
    glVertex2f(0.9036f + pullOffset, -0.44404f);
    glVertex2f(0.90906f + pullOffset, -0.46513f);
    glVertex2f(0.90906f + pullOffset, -0.48934f);
    glVertex2f(0.90867f + pullOffset, -0.50028f);
    glVertex2f(0.90242f + pullOffset, -0.50965f);
    glVertex2f(0.90594f + pullOffset, -0.52957f);
    glVertex2f(0.89618f + pullOffset, -0.54285f);
    glVertex2f(0.88758f + pullOffset, -0.55456f);
    glVertex2f(0.87977f + pullOffset, -0.57214f);
    glVertex2f(0.88f + pullOffset, -0.54f);
    glVertex2f(0.87877f + pullOffset, -0.52871f);
    glVertex2f(0.86318f + pullOffset, -0.53774f);
    glVertex2f(0.85375f + pullOffset, -0.5283f);
    glVertex2f(0.83488f + pullOffset, -0.52051f);
    glVertex2f(0.8238f + pullOffset, -0.50738f);
    glVertex2f(0.81108f + pullOffset, -0.4881f);
    glVertex2f(0.80452f + pullOffset, -0.47825f);
    glVertex2f(0.78975f + pullOffset, -0.48974f);
    glVertex2f(0.77744f + pullOffset, -0.48769f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Black mouth
    glBegin(GL_POLYGON);
    glVertex2f(0.79453 + pullOffset, -0.57469);
    glVertex2f(0.79135 + pullOffset, -0.57932);
    glVertex2f(0.79627 + pullOffset, -0.58944);
    glVertex2f(0.79796 + pullOffset, -0.59496);
    glVertex2f(0.81507 + pullOffset, -0.58973);
    glVertex2f(0.81189 + pullOffset, -0.577);
    glVertex2f(0.79453 + pullOffset, -0.57469);
        glEnd();

    // nose
    glBegin(GL_LINES);
    glVertex2f(0.80489f + pullOffset, -0.54471f);
    glVertex2f(0.79585f + pullOffset, -0.55304f);

   glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Black eyes
    glBegin(GL_POLYGON);
    glVertex2f(0.78352f + pullOffset, -0.53632f);
    glVertex2f(0.78491f + pullOffset, -0.54481f);
    glVertex2f(0.78837f + pullOffset, -0.54741f);
    glVertex2f(0.79045f + pullOffset, -0.53701f);
    glVertex2f(0.78508f + pullOffset, -0.5287f);
    glVertex2f(0.78352f + pullOffset, -0.53632f);

        glEnd();

         glColor3f(0.0f, 0.0f, 0.0f); // Black eyes
    glBegin(GL_POLYGON);
    glVertex2f(0.82995f + pullOffset, -0.55434f);
    glVertex2f(0.83099f + pullOffset, -0.56196f);
    glVertex2f(0.83618f + pullOffset, -0.56542f);
    glVertex2f(0.84f + pullOffset, -0.56f);
    glVertex2f(0.83757f + pullOffset, -0.55382f);
    glVertex2f(0.8373f + pullOffset, -0.54825f);
    glVertex2f(0.83354f + pullOffset, -0.54663f);
    glVertex2f(0.83149f + pullOffset, -0.54894f);
    glVertex2f(0.82995f + pullOffset, -0.55434f);

        glEnd();
}

void drawCow(float x, float y) {
    // Add resistance animation to body position
    float resistanceOffset = resistanceStrength * 0.015f; // Slight backward lean when resisting

    // Body
   glColor3f(1.0f, 0.5f, 0.0f);// black cow
    glBegin(GL_POLYGON);
    glVertex2f(-0.84861f + resistanceOffset, -0.30436f);
    glVertex2f(-0.86361f + resistanceOffset, -0.36186f);
    glVertex2f(-0.81611f + resistanceOffset, -0.51686f);
    glVertex2f(-0.74611f + resistanceOffset, -0.61186f);
    glVertex2f(-0.69361f + resistanceOffset,-0.60686f);
    glVertex2f(-0.60861f + resistanceOffset, -0.63186f);
    glVertex2f(-0.51862f + resistanceOffset, -0.59186f);
    glVertex2f(-0.4f + resistanceOffset, -0.6f);
    glVertex2f(-0.34612f + resistanceOffset, -0.48186f);
    glVertex2f(-0.34362f + resistanceOffset, -0.42936f);
    glVertex2f(-0.4f + resistanceOffset, -0.4f);
    glVertex2f(-0.43362f + resistanceOffset, -0.30436f);
    glVertex2f(-0.47612f + resistanceOffset, -0.18937f);
    glVertex2f(-0.56861f + resistanceOffset, -0.22186f);
    glVertex2f(-0.63611f + resistanceOffset, -0.13187f);
    glVertex2f(-0.73361f + resistanceOffset, -0.14187f);
    glVertex2f(-0.77111f + resistanceOffset, -0.20187f);
    glVertex2f(-0.84861f + resistanceOffset, -0.30436f);

    glEnd();


    // Head - change color based on resistance strength
    if (isPulling) {
        glColor3f(0.700f + resistanceStrength * 0.1f, 0.637f + resistanceStrength * 0.1f, 0.492f + resistanceStrength * 0.1f);
    } else {
        glColor3f(0.800f, 0.737f, 0.592f);
    }
     glBegin(GL_POLYGON);
    glVertex2f(-0.26744f + resistanceOffset, -0.38162f);
    glVertex2f(-0.29497f + resistanceOffset, -0.41604f);
    glVertex2f(-0.32113f + resistanceOffset, -0.44357f);
    glVertex2f(-0.34612f + resistanceOffset, -0.48186f);
    glVertex2f(-0.40098f + resistanceOffset, -0.4656f);
    glVertex2f(-0.44642f + resistanceOffset, -0.53994f);
    glVertex2f(-0.39823f + resistanceOffset, -0.55509f);
    //glVertex2f(-0.69361f,-0.60686f);
    glVertex2f(-0.37895f + resistanceOffset, -0.58125f);
    glVertex2f(-0.38378f + resistanceOffset, -0.61442f);
    glVertex2f(-0.4f + resistanceOffset, -0.6f);
    glVertex2f(-0.33352f + resistanceOffset, -0.64733f);
    glVertex2f(-0.26744f + resistanceOffset, -0.65146f);
    glVertex2f(-0.22063f + resistanceOffset, -0.67073f);
    glVertex2f(-0.17933f + resistanceOffset, -0.67624f);
    glVertex2f(-0.22614f + resistanceOffset, -0.63494f);
    glVertex2f(-0.2f + resistanceOffset, -0.6f);
    glVertex2f(-0.1573f + resistanceOffset, -0.61842f);
    glVertex2f(-0.14904f + resistanceOffset, -0.56197f);
    glVertex2f(-0.19034f + resistanceOffset, -0.53994f);
    glVertex2f(-0.20824f + resistanceOffset, -0.47386f);
    glVertex2f(-0.22063f + resistanceOffset, -0.43807f);
    glVertex2f(-0.23853f + resistanceOffset, -0.39676f);
    glVertex2f(-0.26744f + resistanceOffset, -0.38162f);
        glEnd();



    // Legs
   glColor3f(1.0f, 0.5f, 0.0f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.68546f + resistanceOffset, -0.47661f);
    glVertex2f(-0.71494f + resistanceOffset, -0.50609f);
    glVertex2f(-0.69774f + resistanceOffset, -0.55154f);
    glVertex2f(-0.69361f + resistanceOffset, -0.60686f);
    glVertex2f(-0.70389f + resistanceOffset, -0.65719f);
    glVertex2f(-0.70511f + resistanceOffset, -0.71983f);
    glVertex2f(-0.72477f + resistanceOffset, -0.77266f);
    glVertex2f(-0.7f + resistanceOffset, -0.8f);
    glVertex2f(-0.68914f + resistanceOffset, -0.75792f);
    glVertex2f(-0.67195f + resistanceOffset, -0.64613f);
    glVertex2f(-0.65352f + resistanceOffset, -0.60805f);
    glVertex2f(-0.61667f + resistanceOffset, -0.55031f);
    glVertex2f(-0.55893f + resistanceOffset, -0.49381f);
    glVertex2f(-0.5577f + resistanceOffset, -0.40536f);
    glVertex2f(-0.56385f + resistanceOffset, -0.35131f);
    glVertex2f(-0.68546f + resistanceOffset, -0.47661f);

    glEnd();

     glColor3f(1.0f, 0.5f, 0.0f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.81611f + resistanceOffset, -0.51686f);
    glVertex2f(-0.82612f + resistanceOffset, -0.56226f);
    glVertex2f(-0.83541f + resistanceOffset, -0.6056f);
    glVertex2f(-0.82096f + resistanceOffset, -0.62004f);
    glVertex2f(-0.80858f + resistanceOffset, -0.58393f);
    glVertex2f(-0.79929f + resistanceOffset, -0.55194f);
    glVertex2f(-0.77659f + resistanceOffset, -0.51892f);
    glVertex2f(-0.81611f + resistanceOffset, -0.51686f);
     glEnd();

       glColor3f(1.0f, 0.5f, 0.0f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.51862f + resistanceOffset, -0.59186f);
    glVertex2f(-0.5f + resistanceOffset, -0.6f);
    glVertex2f(-0.50002f + resistanceOffset, -0.62548f);
    glVertex2f(-0.49162f + resistanceOffset, -0.6441f);
    glVertex2f(-0.49042f + resistanceOffset, -0.66811f);
    glVertex2f(-0.49162f + resistanceOffset, -0.69393f);
    glVertex2f(-0.49162f + resistanceOffset, -0.73655f);
    glVertex2f(-0.47181f + resistanceOffset, -0.74436f);
     glVertex2f(-0.4532f + resistanceOffset, -0.73295f);
    glVertex2f(-0.46941f + resistanceOffset, -0.71074f);
    glVertex2f(-0.47061f + resistanceOffset, -0.68312f);
    glVertex2f(-0.46941f + resistanceOffset, -0.6537f);
    glVertex2f(-0.4652f + resistanceOffset, -0.62188f);
     glVertex2f(-0.4541f + resistanceOffset, -0.57811f);
    glVertex2f(-0.48382f + resistanceOffset, -0.57541f);
    glVertex2f(-0.51862f + resistanceOffset, -0.59186f);

     glEnd();

     glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.471f + resistanceOffset, -0.74408f);
    glVertex2f(-0.49202f + resistanceOffset, -0.73785f);
    glVertex2f(-0.49746f + resistanceOffset, -0.77132f);
    glVertex2f(-0.4889f + resistanceOffset, -0.78456f);
    glVertex2f(-0.46088f + resistanceOffset, -0.78222f);
    glVertex2f(-0.4422f + resistanceOffset, -0.76276f);
    glVertex2f(-0.42896f + resistanceOffset, -0.76198f);
    glVertex2f(-0.44842f + resistanceOffset, -0.73396f);
    glVertex2f(-0.471f + resistanceOffset, -0.74408f);
         glEnd();

     glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.70764f + resistanceOffset, -0.79312f);
    glVertex2f(-0.7201f + resistanceOffset, -0.78144f);
    glVertex2f(-0.72822f + resistanceOffset, -0.77317f);
    glVertex2f(-0.73567f + resistanceOffset, -0.80635f);
    glVertex2f(-0.73722f + resistanceOffset, -0.83282f);
    glVertex2f(-0.71698f + resistanceOffset, -0.83593f);
    glVertex2f(-0.70297f + resistanceOffset, -0.82504f);
    glVertex2f(-0.69207f + resistanceOffset, -0.83593f);
    glVertex2f(-0.68351f + resistanceOffset, -0.80947f);
    glVertex2f(-0.69052f + resistanceOffset, -0.79079f);
    glVertex2f(-0.70764f + resistanceOffset, -0.79312f);
         glEnd();

         glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.82597f + resistanceOffset, -0.61564f);
    glVertex2f(-0.83297f + resistanceOffset, -0.60318f);
    glVertex2f(-0.85088f + resistanceOffset, -0.61174f);
    glVertex2f(-0.85866f + resistanceOffset, -0.63977f);
    glVertex2f(-0.85f + resistanceOffset, -0.65f);
    glVertex2f(-0.82752f + resistanceOffset, -0.64055f);
    glVertex2f(-0.81117f + resistanceOffset, -0.64444f);
    glVertex2f(-0.80728f + resistanceOffset, -0.60863f);
    glVertex2f(-0.82597f + resistanceOffset, -0.61564f);

         glEnd();

   glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.82472f + resistanceOffset, -0.20949f);
    glVertex2f(-0.85707f + resistanceOffset, -0.20421f);
    glVertex2f(-0.87489f + resistanceOffset, -0.20091f);
    glVertex2f(-0.88744f + resistanceOffset, -0.20817f);
    glVertex2f(-0.89668f + resistanceOffset, -0.2227f);
    glVertex2f(-0.90328f + resistanceOffset, -0.23524f);
    glVertex2f(-0.90988f + resistanceOffset, -0.24778f);
    glVertex2f(-0.89338f + resistanceOffset, -0.25042f);
     glVertex2f(-0.87952f + resistanceOffset, -0.23128f);
    glVertex2f(-0.86037f + resistanceOffset, -0.21609f);
    glVertex2f(-0.83925f + resistanceOffset, -0.21147f);
    glVertex2f(-0.82142f + resistanceOffset, -0.22005f);
    glVertex2f(-0.81548f + resistanceOffset, -0.2392f);
     glVertex2f(-0.78247f + resistanceOffset, -0.21675f);
    glVertex2f(-0.82472f + resistanceOffset, -0.20949f);

     glEnd();

      glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.3318f + resistanceOffset, -0.40475f);
    glVertex2f(-0.33546f + resistanceOffset, -0.43951f);
    glVertex2f(-0.33638f + resistanceOffset, -0.45004f);
    glVertex2f(-0.31442f + resistanceOffset, -0.43723f);
    glVertex2f(-0.29566f + resistanceOffset, -0.41893f);
    glVertex2f(-0.30801f + resistanceOffset, -0.40017f);
    glVertex2f(-0.3135f + resistanceOffset, -0.37593f);
    glVertex2f(-0.32311f + resistanceOffset, -0.36312f);
     glVertex2f(-0.32631f + resistanceOffset, -0.3805f);
    glVertex2f(-0.3318f + resistanceOffset, -0.40475f);

     glEnd();

      glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.21149f + resistanceOffset, -0.41344f);
    glVertex2f(-0.22521f + resistanceOffset, -0.42488f);
    glVertex2f(-0.22887f + resistanceOffset, -0.44272f);
    glVertex2f(-0.22257f + resistanceOffset, -0.44714f);
    glVertex2f(-0.21854f + resistanceOffset, -0.4518f);
    glVertex2f(-0.21058f + resistanceOffset, -0.46239f);
    glVertex2f(-0.20371f + resistanceOffset, -0.44821f);
    glVertex2f(-0.20005f + resistanceOffset, -0.43585f);
    glVertex2f(-0.1996f + resistanceOffset, -0.42259f);
    glVertex2f(-0.19914f + resistanceOffset, -0.40383f);
    glVertex2f(-0.20875f + resistanceOffset, -0.39514f);
    glVertex2f(-0.21149f + resistanceOffset, -0.41344f);

     glEnd();

      glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.26001f + resistanceOffset, -0.52856f);
    glVertex2f(-0.2607f + resistanceOffset, -0.53701f);
    glVertex2f(-0.25522f + resistanceOffset, -0.53975f);
    glVertex2f(-0.24837f + resistanceOffset, -0.53907f);
    glVertex2f(-0.24882f + resistanceOffset, -0.52925f);
    glVertex2f(-0.25065f + resistanceOffset, -0.52331f);
    glVertex2f(-0.25636f + resistanceOffset, -0.52308f);
    glVertex2f(-0.26001f + resistanceOffset, -0.52856f);
   glEnd();

    glColor3f(0.302f, 0.278f, 0.184f);
   glBegin(GL_POLYGON);

    glVertex2f(-0.19035f + resistanceOffset, -0.58715f);
    glVertex2f(-0.19008f + resistanceOffset, -0.59837f);
    glVertex2f(-0.1857f + resistanceOffset, -0.60767f);
    glVertex2f(-0.17421f + resistanceOffset, -0.6074f);
    glVertex2f(-0.166f + resistanceOffset, -0.60685f);
    glVertex2f(-0.16f + resistanceOffset, -0.6f);
    glVertex2f(-0.14957f + resistanceOffset, -0.59974f);
    glVertex2f(-0.14629f + resistanceOffset, -0.58742f);
    glVertex2f(-0.14957f + resistanceOffset, -0.571f);
    glVertex2f(-0.15477f + resistanceOffset, -0.55868f);
    glVertex2f(-0.16736f + resistanceOffset, -0.55129f);
    glVertex2f(-0.17995f + resistanceOffset, -0.55075f);
    glVertex2f(-0.19008f + resistanceOffset, -0.55403f);
    glVertex2f(-0.19364f + resistanceOffset, -0.571f);
    glVertex2f(-0.19391f + resistanceOffset, -0.57812f);
    glVertex2f(-0.19035f + resistanceOffset, -0.58715f);

     glEnd();

    glColor3f(0.902f, 0.859f, 0.675f);
     glBegin(GL_POLYGON);
    glVertex2f(-0.20859f + resistanceOffset, -0.57007f);
    glVertex2f(-0.22187f + resistanceOffset, -0.57734f);
    glVertex2f(-0.23389f + resistanceOffset, -0.59379f);
    glVertex2f(-0.24338f + resistanceOffset, -0.60738f);
    glVertex2f(-0.25603f + resistanceOffset, -0.61814f);
    glVertex2f(-0.26172f + resistanceOffset, -0.63521f);
    glVertex2f(-0.26709f + resistanceOffset, -0.65166f);
    glVertex2f(-0.26172f + resistanceOffset, -0.66272f);
    glVertex2f(-0.24f + resistanceOffset, -0.66f);
    glVertex2f(-0.22883f + resistanceOffset, -0.66715f);
    glVertex2f(-0.21302f + resistanceOffset, -0.67632f);
    glVertex2f(-0.19531f + resistanceOffset, -0.68012f);
    glVertex2f(-0.17792f + resistanceOffset, -0.67664f);
    glVertex2f(-0.16748f + resistanceOffset, -0.6583f);
    glVertex2f(-0.17317f + resistanceOffset, -0.64375f);
    glVertex2f(-0.19341f + resistanceOffset, -0.64913f);
    glVertex2f(-0.21144f + resistanceOffset, -0.64691f);
    glVertex2f(-0.22377f + resistanceOffset, -0.64312f);
    glVertex2f(-0.21618f + resistanceOffset, -0.62193f);
    glVertex2f(-0.2048f + resistanceOffset, -0.6058f);
    glVertex2f(-0.19151f + resistanceOffset, -0.61592f);
    glVertex2f(-0.17159f + resistanceOffset, -0.61845f);
    glVertex2f(-0.1504f + resistanceOffset, -0.6175f);
    glVertex2f(-0.14914f + resistanceOffset, -0.60138f);
    glVertex2f(-0.21144f + resistanceOffset, -0.64691f);
    glVertex2f(-0.15736f + resistanceOffset, -0.59695f);
    glVertex2f(-0.16653f + resistanceOffset, -0.6058f);
    glVertex2f(-0.17918f + resistanceOffset, -0.60422f);
    glVertex2f(-0.19057f + resistanceOffset, -0.59663f);
    glVertex2f(-0.19404f + resistanceOffset, -0.57797f);
    glVertex2f(-0.20859f + resistanceOffset, -0.57007f);
        glEnd();
}

void drawRope(float x1, float y1, float x2, float y2) {
    // Change rope color based on tension
    if (isPulling) {
        glColor3f(0.4f + ropeStretch * 2.0f, 0.25f + ropeStretch * 1.0f, 0.03f + ropeStretch * 1.0f); // Darker when stretched
    } else {
        glColor3f(0.5f, 0.35f, 0.05f); // Normal brown rope
    }

    glLineWidth(2.0f + ropeStretch * 5.0f); // Thicker when stretched

    glBegin(GL_LINE_STRIP);
    // Adjust rope path based on stretching
    float stretchOffset = ropeStretch * 0.1f;
    glVertex2f(-0.21058f + stretchOffset, -0.46239f);
    glVertex2f(-0.10313f + stretchOffset * 0.8f, -0.52057f);
    glVertex2f(0.67931f + stretchOffset * 0.6f, -0.59396f);
    glVertex2f(0.63694f + stretchOffset * 0.4f, -0.60739f);
    glVertex2f(-0.10313f + stretchOffset * 0.2f, -0.53814f);
    glVertex2f(-0.19364f, -0.571f);
    glVertex2f(-0.11183f - stretchOffset * 0.2f, -0.52863f);
    glVertex2f(-0.21058f - stretchOffset * 0.4f, -0.46239f);
    glEnd();

    glLineWidth(1.0f); // Reset line width
}

void drawTree2() {
    // same tree but moved to a different position
    glBegin(GL_TRIANGLES);
    if (isNightMode) {
        glColor3f(0.0f, 0.3f, 0.0f); // Darker green at night
    } else {
        glColor3f(0.0f, 0.5f, 0.0f); // Normal green during day
    }
    glVertex2f(0.7f, 0.0f);   // Adjusted X position
    glVertex2f(0.8f, 0.2f);
    glVertex2f(0.9f, 0.0f);
    glEnd();

    if (isNightMode) {
        glColor3f(0.3f, 0.15f, 0.0f); // Darker brown trunk at night
    } else {
        glColor3f(0.5f, 0.25f, 0.0f); // Normal brown trunk during day
    }
    glBegin(GL_QUADS);
    glVertex2f(0.78f, -0.2f);
    glVertex2f(0.82f, -0.2f);
    glVertex2f(0.82f, 0.0f);
    glVertex2f(0.78f, 0.0f);
    glEnd();
}

void drawCloud(float x, float y, float size) {
    // Cloud color based on day/night mode
    if (isNightMode) {
        glColor3f(0.3f, 0.3f, 0.4f); // Darker clouds at night
    } else {
        glColor3f(1.0f, 1.0f, 1.0f); // White clouds during day
    }

    // Draw multiple circles to form a cloud shape
    drawCircle(x, y, size * 0.3f);
    drawCircle(x + size * 0.25f, y, size * 0.25f);
    drawCircle(x - size * 0.25f, y, size * 0.25f);
    drawCircle(x + size * 0.1f, y + size * 0.15f, size * 0.2f);
    drawCircle(x - size * 0.1f, y + size * 0.15f, size * 0.2f);
    drawCircle(x, y + size * 0.2f, size * 0.15f);
}

void display() {
	// Set background color based on day/night mode
	if (isNightMode) {
		glClearColor(0.05f, 0.05f, 0.15f, 1.0f); // Dark blue night sky
	} else {
		glClearColor(0.529f, 0.808f, 0.922f, 1.0f); // Light blue day sky
	}
	glClear(GL_COLOR_BUFFER_BIT);

	// Apply night mode lighting adjustment
	if (isNightMode) {
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glColor4f(0.3f, 0.3f, 0.5f, 0.7f); // Dark overlay for night effect
		glBegin(GL_QUADS);
		glVertex2f(-1.0f, -1.0f);
		glVertex2f(1.0f, -1.0f);
		glVertex2f(1.0f, 1.0f);
		glVertex2f(-1.0f, 1.0f);
		glEnd();
		glDisable(GL_BLEND);
	}

    glBegin(GL_QUADS);
    // Adjust ground color for night mode
    if (isNightMode) {
        glColor3ub(100, 70, 20); // Darker brown ground at night
    } else {
        glColor3ub(189, 125, 6); // Normal brown ground during day
    }
    glVertex2f(-1.0f, -0.06f);
    glVertex2f(1.0f, -0.0630639874101f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();

    // Draw clouds behind the tree
    drawCloud(cloud1X, 0.8f, 0.5f);
    drawCloud(cloud2X, 0.6f, 0.4f);
    drawCloud(cloud3X, 0.3f, 0.3f);


   glBegin(GL_POLYGON); // picher gach (shifted up by 0.1)
glColor3ub(46, 171, 133);
glVertex2f(-0.892010804803f, 0.0171193168885f);
glVertex2f(-0.8774967772434f, 0.0326009462854f);
glVertex2f(-0.8397603055883f, 0.0316333444481f);
glVertex2f(-0.8097646486318f, 0.0151841132139f);
glVertex2f(-0.801056232096f, -0.0119087382308f);
glVertex2f(-0.7700929733022f, -0.0090059327188f);
glVertex2f(-0.7517085383933f, -0.0390015896754f);
glVertex2f(-0.7691253714649f, -0.0680296447946f);
glVertex2f(-1.0f, -0.0723717717467f);
glVertex2f(-1.0f, -0.02f);
glVertex2f(-0.9742569609741f, -0.0254551639531f);
glVertex2f(-0.967483748113f, -0.0090059327188f);
glVertex2f(-0.9413584985057f, -0.0090059327188f);
glVertex2f(-0.9413584985057f, 0.0113137058646f);
glVertex2f(-0.9239416654341f, 0.0267953352616f);
glVertex2f(-0.892010804803f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 0.2)
glColor3ub(46, 171, 133);
glVertex2f(-0.692010804803f, 0.0171193168885f);
glVertex2f(-0.6774967772434f, 0.0326009462854f);
glVertex2f(-0.6397603055883f, 0.0316333444481f);
glVertex2f(-0.6097646486318f, 0.0151841132139f);
glVertex2f(-0.601056232096f, -0.0119087382308f);
glVertex2f(-0.5700929733022f, -0.0090059327188f);
glVertex2f(-0.5517085383933f, -0.0390015896754f);
glVertex2f(-0.5691253714649f, -0.0680296447946f);
glVertex2f(-0.8f, -0.0723717717467f);
glVertex2f(-0.8f, -0.02f);
glVertex2f(-0.7742569609741f, -0.0254551639531f);
glVertex2f(-0.767483748113f, -0.0090059327188f);
glVertex2f(-0.7413584985057f, -0.0090059327188f);
glVertex2f(-0.7413584985057f, 0.0113137058646f);
glVertex2f(-0.7239416654341f, 0.0267953352616f);
glVertex2f(-0.692010804803f, 0.0171193168885f);
glEnd();


 glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 0.4 total)
glColor3ub(46, 171, 133);
glVertex2f(-0.492010804803f, 0.0171193168885f);
glVertex2f(-0.4774967772434f, 0.0326009462854f);
glVertex2f(-0.4397603055883f, 0.0316333444481f);
glVertex2f(-0.4097646486318f, 0.0151841132139f);
glVertex2f(-0.401056232096f, -0.0119087382308f);
glVertex2f(-0.3700929733022f, -0.0090059327188f);
glVertex2f(-0.3517085383933f, -0.0390015896754f);
glVertex2f(-0.3691253714649f, -0.0680296447946f);
glVertex2f(-0.6f, -0.0723717717467f);
glVertex2f(-0.6f, -0.02f);
glVertex2f(-0.5742569609741f, -0.0254551639531f);
glVertex2f(-0.567483748113f, -0.0090059327188f);
glVertex2f(-0.5413584985057f, -0.0090059327188f);
glVertex2f(-0.5413584985057f, 0.0113137058646f);
glVertex2f(-0.5239416654341f, 0.0267953352616f);
glVertex2f(-0.492010804803f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 0.6 total)
glColor3ub(46, 171, 133);
glVertex2f(-0.292010804803f, 0.0171193168885f);
glVertex2f(-0.2774967772434f, 0.0326009462854f);
glVertex2f(-0.2397603055883f, 0.0316333444481f);
glVertex2f(-0.2097646486318f, 0.0151841132139f);
glVertex2f(-0.201056232096f, -0.0119087382308f);
glVertex2f(-0.1700929733022f, -0.0090059327188f);
glVertex2f(-0.1517085383933f, -0.0390015896754f);
glVertex2f(-0.1691253714649f, -0.0680296447946f);
glVertex2f(-0.4f, -0.0723717717467f);
glVertex2f(-0.4f, -0.02f);
glVertex2f(-0.3742569609741f, -0.0254551639531f);
glVertex2f(-0.367483748113f, -0.0090059327188f);
glVertex2f(-0.3413584985057f, -0.0090059327188f);
glVertex2f(-0.3413584985057f, 0.0113137058646f);
glVertex2f(-0.3239416654341f, 0.0267953352616f);
glVertex2f(-0.292010804803f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 0.8 total)
glColor3ub(46, 171, 133);
glVertex2f(-0.092010804803f, 0.0171193168885f);
glVertex2f(-0.0774967772434f, 0.0326009462854f);
glVertex2f(-0.0397603055883f, 0.0316333444481f);
glVertex2f(-0.0097646486318f, 0.0151841132139f);
glVertex2f(-0.001056232096f, -0.0119087382308f);
glVertex2f(0.0299070266978f, -0.0090059327188f);
glVertex2f(0.0482914616067f, -0.0390015896754f);
glVertex2f(0.0308746285351f, -0.0680296447946f);
glVertex2f(-0.2f, -0.0723717717467f);
glVertex2f(-0.2f, -0.02f);
glVertex2f(-0.1742569609741f, -0.0254551639531f);
glVertex2f(-0.167483748113f, -0.0090059327188f);
glVertex2f(-0.1413584985057f, -0.0090059327188f);
glVertex2f(-0.1413584985057f, 0.0113137058646f);
glVertex2f(-0.1239416654341f, 0.0267953352616f);
glVertex2f(-0.092010804803f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 1.0 total)
glColor3ub(46, 171, 133);
glVertex2f(0.107989195197f, 0.0171193168885f);
glVertex2f(0.1225032227566f, 0.0326009462854f);
glVertex2f(0.1602396944117f, 0.0316333444481f);
glVertex2f(0.1902353513682f, 0.0151841132139f);
glVertex2f(0.198943767904f, -0.0119087382308f);
glVertex2f(0.2299070266978f, -0.0090059327188f);
glVertex2f(0.2482914616067f, -0.0390015896754f);
glVertex2f(0.2308746285351f, -0.0680296447946f);
glVertex2f(0.0f, -0.0723717717467f);
glVertex2f(0.0f, -0.02f);
glVertex2f(0.0257430390259f, -0.0254551639531f);
glVertex2f(0.032516251887f, -0.0090059327188f);
glVertex2f(0.0586415014943f, -0.0090059327188f);
glVertex2f(0.0586415014943f, 0.0113137058646f);
glVertex2f(0.0760583345659f, 0.0267953352616f);
glVertex2f(0.107989195197f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted up by 0.1 and right by 1.2 total)
glColor3ub(46, 171, 133);
glVertex2f(0.307989195197f, 0.0171193168885f);
glVertex2f(0.3225032227566f, 0.0326009462854f);
glVertex2f(0.3602396944117f, 0.0316333444481f);
glVertex2f(0.3902353513682f, 0.0151841132139f);
glVertex2f(0.398943767904f, -0.0119087382308f);
glVertex2f(0.4299070266978f, -0.0090059327188f);
glVertex2f(0.4482914616067f, -0.0390015896754f);
glVertex2f(0.4308746285351f, -0.0680296447946f);
glVertex2f(0.2f, -0.0723717717467f);
glVertex2f(0.2f, -0.02f);
glVertex2f(0.2257430390259f, -0.0254551639531f);
glVertex2f(0.232516251887f, -0.0090059327188f);
glVertex2f(0.2586415014943f, -0.0090059327188f);
glVertex2f(0.2586415014943f, 0.0113137058646f);
glVertex2f(0.2760583345659f, 0.0267953352616f);
glVertex2f(0.307989195197f, 0.0171193168885f);
glEnd();

glBegin(GL_POLYGON); // picher gach (shifted right by 0.2)
glColor3ub(46, 171, 133);
glVertex2f(0.507989195197f, 0.0171193168885f);
glVertex2f(0.5225032227566f, 0.0326009462854f);
glVertex2f(0.5602396944117f, 0.0316333444481f);
glVertex2f(0.5902353513682f, 0.0151841132139f);
glVertex2f(0.598943767904f, -0.0119087382308f);
glVertex2f(0.6299070266978f, -0.0090059327188f);
glVertex2f(0.6482914616067f, -0.0390015896754f);
glVertex2f(0.6308746285351f, -0.0680296447946f);
glVertex2f(0.4f, -0.0723717717467f);
glVertex2f(0.4f, -0.02f);
glVertex2f(0.4257430390259f, -0.0254551639531f);
glVertex2f(0.432516251887f, -0.0090059327188f);
glVertex2f(0.4586415014943f, -0.0090059327188f);
glVertex2f(0.4586415014943f, 0.0113137058646f);
glVertex2f(0.4760583345659f, 0.0267953352616f);
glVertex2f(0.507989195197f, 0.0171193168885f);
glEnd();


glBegin(GL_POLYGON); // picher gach (shifted right by 0.4 total)
glColor3ub(46, 171, 133);
glVertex2f(0.707989195197f, 0.0171193168885f);
glVertex2f(0.7225032227566f, 0.0326009462854f);
glVertex2f(0.7602396944117f, 0.0316333444481f);
glVertex2f(0.7902353513682f, 0.0151841132139f);
glVertex2f(0.798943767904f, -0.0119087382308f);
glVertex2f(0.8299070266978f, -0.0090059327188f);
glVertex2f(0.8482914616067f, -0.0390015896754f);
glVertex2f(0.8308746285351f, -0.0680296447946f);
glVertex2f(0.6f, -0.0723717717467f);
glVertex2f(0.6f, -0.02f);
glVertex2f(0.6257430390259f, -0.0254551639531f);
glVertex2f(0.632516251887f, -0.0090059327188f);
glVertex2f(0.6586415014943f, -0.0090059327188f);
glVertex2f(0.6586415014943f, 0.0113137058646f);
glVertex2f(0.6760583345659f, 0.0267953352616f);
glVertex2f(0.707989195197f, 0.0171193168885f);
glEnd();

glBegin(GL_POLYGON); // picher gach (shifted right by 0.6 total)
glColor3ub(46, 171, 133);
glVertex2f(0.907989195197f, 0.0171193168885f);
glVertex2f(0.9225032227566f, 0.0326009462854f);
glVertex2f(0.9602396944117f, 0.0316333444481f);
glVertex2f(0.9902353513682f, 0.0151841132139f);
glVertex2f(0.998943767904f, -0.0119087382308f);
glVertex2f(1.0299070266978f, -0.0090059327188f);
glVertex2f(1.0482914616067f, -0.0390015896754f);
glVertex2f(1.0308746285351f, -0.0680296447946f);
glVertex2f(0.8f, -0.0723717717467f);
glVertex2f(0.8f, -0.02f);
glVertex2f(0.8257430390259f, -0.0254551639531f);
glVertex2f(0.832516251887f, -0.0090059327188f);
glVertex2f(0.8586415014943f, -0.0090059327188f);
glVertex2f(0.8586415014943f, 0.0113137058646f);
glVertex2f(0.8760583345659f, 0.0267953352616f);
glVertex2f(0.907989195197f, 0.0171193168885f);
glEnd();



    glBegin(GL_POLYGON); //bamer math
    glColor3ub(23, 135, 25);
    glVertex2f(-1.00f, -0.23307f);
    glVertex2f(-1.00f, -0.74274f);
    glVertex2f(-1.00f, -0.80739f);
    glVertex2f(-0.74842f, -0.62022f);
    glVertex2f(-0.0017f, -0.26375f);
    glVertex2f(-1.00f, -0.23307f);

     glEnd();

    glBegin(GL_POLYGON); //daner math
    glColor3ub(23, 135, 25);
    glVertex2f(-0.0135909769658f, -0.229637627401f);
    glVertex2f(0.3473912856522f, -0.6104298922359f);
    glVertex2f(1.0f, -0.6f);
    glVertex2f(1.0f, -0.1592020639634f);
    glVertex2f(-1.0f, -0.1658053980356f);
    glVertex2f(-1.0f, -0.2f);
    glVertex2f(-0.0135909769658f, -0.229637627401f);

    glEnd();


    glBegin(GL_POLYGON); //nicher pata
    glColor3ub(23, 135, 25);
    glVertex2f(0.1886224326575f, 0.1365019630637f);
    glVertex2f(0.2453221670488f, 0.0798022286725f);
    glVertex2f(0.2311472334509f, 0.0063503000292f);
    glVertex2f(0.2633629916278f, -0.0219995671664f);
    glVertex2f(0.3303717686356f, 0.0011957787209f);
    glVertex2f(0.3909373940081f, -0.0194223065122f);
    glVertex2f(0.4862960382116f, 0.0140820819917f);
    glVertex2f(0.5370989130158f, -0.002510199745f);
    glVertex2f(0.5925355621099f, 0.0064492586944f);
    glVertex2f(0.65f, 0.0f);
    glVertex2f(0.6994890972307f, 0.0260480740307f);
    glVertex2f(0.6233337004954f, 0.0652457047033f);
     glVertex2f(0.6110144451412f, 0.1122828615104f);
    glVertex2f(0.5953353928722f, 0.1363614060664f);
    glVertex2f(0.6205338697331f, 0.1637997475372f);
    glVertex2f(0.6423725496793f, 0.134681507609f);
    glVertex2f(0.7185279464145f, 0.1414011014386f);
    glVertex2f(0.7610853740019f, 0.1542803229453f);
    glVertex2f(0.8025228692843f, 0.1436409660484f);
    glVertex2f(0.8277213461452f, 0.1850784613308f);
    glVertex2f(0.7906182585014f, 0.1970234215937f);
    glVertex2f(0.7608028854628f, 0.2037166686023f);
    glVertex2f(0.7358553284306f, 0.2286642256346f);
    glVertex2f(0.7072569093936f, 0.2505693976629f);
     glVertex2f(0.7437655294408f, 0.2663897996833f);
    glVertex2f(0.7711469944762f, 0.2962051727219f);
    glVertex2f(0.8f, 0.3f);
    glVertex2f(0.797864221556f, 0.2790270154266f);
    glVertex2f(0.8574896695543f, 0.3135162451511f);
    glVertex2f(.9422513358264f, 0.3263766358959f);
    glVertex2f(0.8995782210825f, 0.3743108195808f);
    glVertex2f(0.9562808530025f, 0.4134765550307f);
    glVertex2f(0.8896406464161f, 0.4532268536962f);
    glVertex2f(0.7206354496711f, 0.4368590836574f);
    glVertex2f(0.65f, 0.35f);
    glVertex2f(0.5377829027414f, 0.3498926284104f);
     glVertex2f(0.5340663875599f, 0.3030645371236f);
    glVertex2f(0.4233142351513f, 0.2986047189058f);
    glVertex2f(0.3891222954815f, 0.2406270820744f);
    glVertex2f(0.3124736141851f, 0.2289349103512f);
    glVertex2f(0.2358249328886f, 0.2821992482013f);
    glVertex2f(0.1487832100605f, 0.2523192537976f);
    glVertex2f(0.0114105324918f, 0.2353035623523f);
    glVertex2f(-0.0816420416345f, 0.1933643740137f);
    glVertex2f(-0.1766605152142f, 0.2241634654499f);
    glVertex2f(-0.2728145865074f, 0.1800059492711f);
    glVertex2f(-0.3709222850806f, 0.1717953723498f);
    glVertex2f(-0.45f, 0.2f);
     glVertex2f(-0.4911243451005f, 0.1852189526566f);
    glVertex2f(-0.55234000541f, 0.1390792237179f);
    glVertex2f(-0.5020834226541f, 0.1326360720825f);
    glVertex2f(-0.464713143169f, 0.1107293565222f);
    glVertex2f(-0.4350746456463f, 0.0823794893266f);
    glVertex2f(-0.3526023047136f, 0.1029975745598f);
    glVertex2f(-0.3f, 0.1f);
    glVertex2f(-0.2533777695289f, 0.055318252458f);
    glVertex2f(-0.1721940589232f, 0.0450092098415f);
    glVertex2f(-0.1425555614005f, 0.0140820819917f);
    glVertex2f(-0.1670395376149f, -0.0219995671664f);
    glVertex2f(-0.1180715851861f, -0.0232881974935f);
    glVertex2f(-0.1142056942049f, -0.0838538228659f);
     glVertex2f(-0.0562173294865f, -0.050349434362f);
    glVertex2f(-0.0175584196743f, -0.0774106712306f);
    glVertex2f(0.0082141868671f, -0.0348858704371f);
    glVertex2f(0.0468730966794f, -0.0207109368393f);
    glVertex2f(0.0442958360252f, 0.0231024942812f);
    glVertex2f(0.0971296794353f, -0.0219995671664f);
    glVertex2f(0.1344999589204f, 0.002484409048f);
    glVertex2f(0.1757361293868f, -0.0271540884747f);
    glVertex2f(0.1886224326575f, 0.1365019630637f);

glEnd();


    glBegin(GL_POLYGON); //pataaaa
    glColor3ub(17, 125, 17);
    glVertex2f(0.2429038626651f, 0.2559729300468f); //o3
    glVertex2f(0.3873840585313f, 0.2148295630121f);
    glVertex2f(0.5078301363967f, 0.2744244834804f);
    glVertex2f(0.5746273387536f, 0.3349200629735f);
    glVertex2f(0.6641103834204f, 0.3147548698092f);
    glVertex2f(0.6968788223125f, 0.3739901247295f);
    glVertex2f(0.782580893261f, 0.3903743441755f);
    glVertex2f(0.8506384201907f, 0.3651678527201f);
    glVertex2f(0.9300388682754f, 0.3676885018656f);
     glVertex2f(0.965327956313f, 0.4105395373399f);
    glVertex2f(0.9388611402848f, 0.4458286253775f);
    glVertex2f(0.8884481573739f, 0.4659938185418f);
    glVertex2f(0.9401214648575f, 0.5126258277344f);
    glVertex2f(0.9029017965735f, 0.5364791027108f);
    glVertex2f(0.8496661046314f, 0.5635809095177f);
    glVertex2f(0.7857832743008f, 0.5277678076657f);
    glVertex2f(0.7509380941205f, 0.5606771445026f);
    glVertex2f(0.7848153526291f, 0.5974581680263f);
     glVertex2f(0.8283718278545f, 0.6100411497581f);
    glVertex2f(0.8370831228996f, 0.642950486595f);
    glVertex2f(0.7925587260025f, 0.6836031968054f);
    glVertex2f(0.7364192690454f, 0.705865395254f);
    glVertex2f(0.6889911071333f, 0.6874748834921f);
    glVertex2f(0.65f, 0.7f);
    glVertex2f(0.6609213786547f, 0.7165125336424f);
    glVertex2f(0.7199646006269f, 0.7397426537626f);
    glVertex2f(0.7577135458222f, 0.7687803039129f);
     glVertex2f(0.7189966789552f, 0.7997537974065f);
    glVertex2f(0.6618893003264f, 0.8133047008099f);
    glVertex2f(0.618332825101f, 0.8617007843937f);
    glVertex2f(0.5844555665923f, 0.8433102726319f);
    glVertex2f(0.5273481879635f, 0.8307272909001f);
    glVertex2f(0.4712087310063f, 0.7958821107198f);
    glVertex2f(0.475080417693f, 0.8471819593186f);
    glVertex2f(0.4305560207959f, 0.8433102726319f);
    glVertex2f(0.4324918641393f, 0.8810592178272f);
     glVertex2f(0.3869995455705f, 0.9159043980075f);
    glVertex2f(0.3521543653902f, 0.8684762360954f);
    glVertex2f(0.3134374985232f, 0.9071931029624f);
    glVertex2f(0.2689131016261f, 0.9081610246341f);
    glVertex2f(0.2272924697441f, 0.9275194580676f);
    glVertex2f(0.1808322295037f, 0.9062251812908f);
    glVertex2f(0.1305003025766f, 0.9071931029624f);
    glVertex2f(0.0801683756494f, 0.9371986747844f);
    glVertex2f(0.05f, 0.9f);
     glVertex2f(-0.005008731458f, 0.8742837661255f);
    glVertex2f(-0.0398539116383f, 0.8829950611706f);
    glVertex2f(-0.0727632484753f, 0.8791233744839f);
    glVertex2f(-0.0765447894996f, 0.8470625585286f);
    glVertex2f(-0.1f, 0.8f);
    glVertex2f(-0.1397142302717f, 0.8000904102622f);
    glVertex2f(-0.2065988059278f, 0.8161581885832f);
    glVertex2f(-0.2145860212898f, 0.7602476810494f);
    glVertex2f(-0.259846908341f, 0.7522604656874f);
     glVertex2f(-0.2625093134617f, 0.6990123632742f);
    glVertex2f(-0.3343942517195f, 0.6839254009238f);
    glVertex2f(-0.2882458962947f, 0.6608512232114f);
    glVertex2f(-0.3352817200931f, 0.6324522352577f);
    glVertex2f(-0.375217796903f, 0.6679509701998f);
    glVertex2f(-0.4471027351608f, 0.6395519822461f);
    glVertex2f(-0.4053917216038f, 0.6244650198957f);
    glVertex2f(-0.4134927144689f, 0.5909565258176f);
    glVertex2f(-0.4812833934955f, 0.5952835904363f);
     glVertex2f(-0.4726292642581f, 0.5548976539949f);
    glVertex2f(-0.427916263198f, 0.5318199760284f);
    glVertex2f(-0.4610904252748f, 0.4871069749683f);
    glVertex2f(-0.5303234591744f, 0.5000881688245f);
    glVertex2f(-0.5433046530305f, 0.461144587256f);
    glVertex2f(-0.5029187165891f, 0.4236433605604f);
    glVertex2f(-0.5808058797261f, 0.4005656825939f);
    glVertex2f(-0.5317658140473f, 0.3731609400087f);
    glVertex2f(-0.5937870735823f, 0.3443138425506f);
     glVertex2f(-0.5433046530305f, 0.3197938097111f);
    glVertex2f(-0.5029187165891f, 0.2837349378885f);
    glVertex2f(-0.4394551021812f, 0.2837349378885f);
    glVertex2f(-0.3788761975192f, 0.2923890671259f);
    glVertex2f(-0.3442596805694f, 0.2620996147949f);
    glVertex2f(-0.4192621339605f, 0.24479135632f);
    glVertex2f(-0.4f, 0.2f);
    glVertex2f(-0.5f, 0.2f);
    glVertex2f(-0.4798410386226f, 0.1755583224205f);
     glVertex2f(-0.5173422653182f, 0.1697889029289f);
    glVertex2f(-0.5505164273951f, 0.1394994505978f);
    glVertex2f(-0.5f, 0.1f);
    glVertex2f(-0.4545603731732f, 0.1251052241017f);
    glVertex2f(-0.3885437370873f, 0.1436724030009f);
    glVertex2f(-0.3f, 0.15f);
    glVertex2f(-0.1790548550632f, 0.2062181606095f);
    glVertex2f(-0.0364883041754f, 0.1995204031852f);
    glVertex2f(0.1500920812147f, 0.2157863855013f);
     glVertex2f(0.2429038626651f, 0.2559729300468f);

       glEnd();

    glBegin(GL_POLYGON); //main dal
    glColor3ub(140, 89, 13);
    glVertex2f(0.1560088418295f, -0.1846597164734f); //E
     glVertex2f(0.1757241918052f, -0.1468040901497f); //f
     glVertex2f(0.18f, 0.1f); //g
     glVertex2f(0.1952746735066f, 0.1366778945214f); //h
     glVertex2f(0.2417070675476f, 0.0804702596297f); //i
     glVertex2f(0.2331537318032f, -0.0576050173868f); //j
     glVertex2f(0.246594687973f, -0.2641069803584f); //k
     glVertex2f(0.253926118611f, -0.4791622790744f); //l
     glVertex2f(0.2648478817698f, -0.647614150739f); //m
     glVertex2f(0.1594098224702f, -0.6444069093915f); //n
     glVertex2f(0.1595897846019f, -0.3713493259212f); //o
     glVertex2f(0.1490345896925f, -0.2719406336478f); //p
     glVertex2f(0.1344274685189f, -0.2325014064791f); //q
     glVertex2f(0.0584704384162f, -0.1412068991441f); //r
     glVertex2f(0.0307169081863f, -0.1061498083274f); //s
     glVertex2f(0.0153794309541f, -0.0689016493347f); //t
     glVertex2f(0.0080758703673f, -0.0542945281611f); //u
     glVertex2f(0.0044240900739f, -0.0287320661073f); //v
     glVertex2f(0.0256044157756f, -0.0542945281611f); //w
     glVertex2f(0.0248740597169f, -0.0192374373445f); //z
     glVertex2f(0.0372901127145f, -0.0316534903421f); //a1
     glVertex2f(0.0526275899467f, -0.0776659220389f); //b1
     glVertex2f(0.1139774988759f, -0.1594658006111f); //c1
     glVertex2f(0.1560088418295f, -0.1846597164734f); //e

     glEnd();

      glBegin(GL_LINES);
     glColor3ub(112, 60, 18);
     glVertex2f(0.2066786502674f, -0.0251716986743f);
     glVertex2f(0.2076171008312f, -0.0720942268678f);

     glEnd();

     glBegin(GL_LINES);
     glColor3ub(112, 60, 18);
     glVertex2f(0.1669171369767f, -0.3132117665866f);
     glVertex2f(0.1737561447103f, -0.4162787265659f);

     glEnd();

      glBegin(GL_LINES);
     glColor3ub(112, 60, 18);
     glVertex2f(0.2290111490213f, -0.232967101552f);
     glVertex2f(0.2281893376502f, -0.3332280888356f);

     glEnd();

     glBegin(GL_LINES);
     glColor3ub(112, 60, 18);
     glVertex2f(0.2208004168773f, -0.4305984284112f);
     glVertex2f(0.2241964980929f, -0.5058782286906f);

     glEnd();

     glBegin(GL_POLYGON); //ghash
    glColor3ub(23, 135, 25);
    glVertex2f(0.2f, -0.65f);
    glVertex2f(0.2257621602304f, -0.611583293655f);
    glVertex2f(0.2289219188466f, -0.6479205177417f);
    glVertex2f(0.2534100481225f, -0.6123732333091f);
    glVertex2f(0.25f, -0.65f);
    glVertex2f(0.286587513593f, -0.6123732333091f);
    glVertex2f(0.2802679963605f, -0.6400211212011f);
    glVertex2f(0.3276643756041f, -0.6258022074281f);
    glVertex2f(0.3110756428689f, -0.6566098539364f);
    glVertex2f(0.35f, -0.65f);
    glVertex2f(0.313445461831f, -0.6763583452879f);
    glVertex2f(0.2952768497877f, -0.7071659917962f);
    glVertex2f(0.1191203069323f, -0.7024263538719f);
    glVertex2f(0.0740937466509f, -0.6542400349742f);
    glVertex2f(0.1238599448567f, -0.6652991901311f);
    glVertex2f(0.0851529018078f, -0.6313317850065f);
    glVertex2f(0.1436084362082f, -0.651080276358f);
    glVertex2f(0.128599582781f, -0.6123732333091f);
    glVertex2f(0.1783657809868f, -0.6479205177417f);
    glVertex2f(0.1728362034084f, -0.6044738367685f);
   glVertex2f(0.2f, -0.65f);

    glEnd();

      glBegin(GL_POLYGON); //dal
    glColor3ub(140, 89, 13);
    glVertex2f(0.1656897260413f, 0.5962473096796f);
    glVertex2f(0.1808584423282f, 0.6731021388669f);
    glVertex2f(0.1808584423282f, 0.7388332427772f);
    glVertex2f(0.2101846271497f, 0.729732013005f);
    glVertex2f(0.1990609018726f, 0.671079643362f);
    glVertex2f(0.188948424348f, 0.6245622467486f);
    glVertex2f(0.1859146810906f, 0.5638873816007f);
    glVertex2f(0.1616447350314f, 0.5739998591254f);
    glVertex2f(0.1373747889722f, 0.5982698051845f);
    glVertex2f(0.1120935951606f, 0.6286072377585f);
    glVertex2f(0.1333297979624f, 0.6326522287683f);
    glVertex2f(0.1656897260413f, 0.5962473096796f);

    glEnd();


    glBegin(GL_POLYGON);    //dal
    glColor3ub(140, 89, 13);
    glVertex2f(0.05f, 0.55f);
    glVertex2f(0.0678266874807f, 0.576525544526f);
    glVertex2f(0.0832483808157f, 0.5718990365255f);
    glVertex2f(0.0701399414809f, 0.5318026338544f);
    glVertex2f(0.0793929574819f, 0.498645993184f);
    glVertex2f(0.0593447561464f, 0.4940194851835f);
    glVertex2f(0.0462363168116f, 0.5302604645209f);
    glVertex2f(0.007682083474f, 0.5865496451938f);
    glVertex2f(0.0153929301415f, 0.6081400158629f);
    glVertex2f(0.05f, 0.55f);
      glEnd();


    glBegin(GL_POLYGON);    //dal
    glColor3ub(140, 89, 13);
    glVertex2f(0.4701298485842f, 0.459032920718f);
    glVertex2f(0.493042145736f, 0.4734852927676f);
    glVertex2f(0.5124294740952f, 0.4995700618327f);
    glVertex2f(0.5180694241633f, 0.4886426585757f);
    glVertex2f(0.4986820958041f, 0.4629103863899f);
    glVertex2f(0.463079910999f, 0.4347106360492f);
    glVertex2f(0.4415776013642f, 0.4117983388974f);
    glVertex2f(0.4278302230732f, 0.4283656922226f);
    glVertex2f(0.4563824702931f, 0.4491630080988f);
    glVertex2f(0.4556774765346f, 0.4713703114921f);
    glVertex2f(0.4680148673086f, 0.4960450930402f);
    glVertex2f(0.4814097487204f, 0.5249498371394f);
    glVertex2f(0.4919846550982f, 0.5104974650898f);
    glVertex2f(0.474007314256f, 0.4833552053869f);
   glVertex2f(0.4701298485842f, 0.459032920718f);
glEnd();

  glBegin(GL_POLYGON); //dal
    glColor3ub(140, 89, 13);
    glVertex2f(-0.2282576792598f, 0.335112976882f);
    glVertex2f(-0.2509659569971f, 0.3676615083055f);
    glVertex2f(-0.2365840477635f, 0.3797725897654f);
    glVertex2f(-0.2108479996612f, 0.329057436152f);
    glVertex2f(-0.1652120243304f, 0.2804840595547f);
    glVertex2f(-0.1867711274045f, 0.2843699269329f);
    glVertex2f(-0.2282576792598f, 0.3161894121008f);
    glVertex2f(-0.2600492680921f, 0.3283004935607f);
    glVertex2f(-0.2282576792598f, 0.335112976882f);

        glEnd();



drawBoy(boyPosition, -0.5f);    // Boy standing on the left
drawCow(cowPosition, -0.5f);    // Cow on the right side
drawRope(-0.51f, -0.41f, -0.18f, -0.42f); // Rope from boy's hand to cow's head
drawTree2();   // Second tree

    glFlush();
}



	int main(int argc, char** argv) {
	glutInit(&argc, argv);                 // Initialize GLUT
	glutCreateWindow("Boy Pulling Cow Animation"); // Create a window with the given title
	glutInitWindowSize(1920, 1080);   // Set the window's initial width & height
	glutDisplayFunc(display);
	glutKeyboardFunc(handleKeypress); // Register keyboard handler
	glutTimerFunc(16, updateAnimation, 0); // Start animation timer

	 // Register display callback handler for window re-paint
	glutMainLoop();           // Enter the event-processing loop
	return 0;
}

