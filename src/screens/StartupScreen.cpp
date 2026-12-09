#include "screens/StartupScreen.h"
#include <cmath>
#include <iostream>
using namespace std;

void StartupScreen::centerText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

// scale background image to fill the window
void StartupScreen::fitBackground()
{
    sf::Vector2u size = bgTexture.getSize();
    float scaleX = windowW / size.x;
    float scaleY = windowH / size.y;
    float scale = scaleX;
    if (scaleY > scaleX)
    {
        scale = scaleY;
    }
    bgSprite.setScale(scale, scale);
    float drawnW = size.x * scale;
    float drawnH = size.y * scale;
    bgSprite.setPosition((windowW - drawnW) / 2.0f, (windowH - drawnH) / 2.0f);
}

// load title background, font, title text, and start button
bool StartupScreen::load()
{
    if (!bgTexture.loadFromFile("assets/backgrounds/startup_bg.png"))
    {
        cout << "Could not load startup background" << endl;
        return false;
    }
    bgTexture.setSmooth(true);
    bgSprite.setTexture(bgTexture);
    fitBackground();

    if (!font.loadFromFile("assets/fonts/BebasNeue-Regular.ttf"))
    {
        cout << "Could not load font" << endl;
        return false;
    }

    float cx = windowW / 2.0f;
    float cy = windowH / 2.0f;

    // soft dark panel behind the text block for readability
    dimPanel.setSize(sf::Vector2f(windowW * 0.52f, windowH * 0.56f));
    dimPanel.setOrigin(dimPanel.getSize().x / 2.0f, dimPanel.getSize().y / 2.0f);
    dimPanel.setPosition(cx, cy);
    dimPanel.setFillColor(sf::Color(0, 0, 0, 110));
    dimPanel.setOutlineThickness(1.0f);
    dimPanel.setOutlineColor(sf::Color(226, 30, 24, 120));

    titleText.setFont(font);
    titleText.setString("VAULT HEIST");
    titleText.setCharacterSize((unsigned int)(windowH * 0.13f));
    titleText.setLetterSpacing(4.0f);
    titleText.setFillColor(sf::Color(240, 235, 230));
    titleText.setOutlineThickness(3.0f);
    titleText.setOutlineColor(sf::Color(150, 10, 12));
    centerText(titleText, cx, cy - windowH * 0.14f);

    subtitleText.setFont(font);
    subtitleText.setString("THE ESCAPE NETWORK");
    subtitleText.setCharacterSize((unsigned int)(windowH * 0.05f));
    subtitleText.setLetterSpacing(8.0f);
    subtitleText.setFillColor(sf::Color(226, 30, 24));
    centerText(subtitleText, cx, cy - windowH * 0.03f);

    float barW = windowW * 0.30f;
    float barH = 10.0f;
    barBack.setSize(sf::Vector2f(barW, barH));
    barBack.setOrigin(barW / 2.0f, barH / 2.0f);
    barBack.setPosition(cx, cy + windowH * 0.12f);
    barBack.setFillColor(sf::Color(40, 8, 10));
    barBack.setOutlineThickness(1.0f);
    barBack.setOutlineColor(sf::Color(226, 30, 24));

    barFill.setSize(sf::Vector2f(0.0f, barH));
    barFill.setOrigin(0.0f, barH / 2.0f);
    barFill.setPosition(cx - barW / 2.0f, cy + windowH * 0.12f);
    barFill.setFillColor(sf::Color(226, 30, 24));

    loadingText.setFont(font);
    loadingText.setString("LOADING 0%");
    loadingText.setCharacterSize((unsigned int)(windowH * 0.03f));
    loadingText.setLetterSpacing(3.0f);
    loadingText.setFillColor(sf::Color(200, 190, 185));
    centerText(loadingText, cx, cy + windowH * 0.17f);

    float btnW = windowW * 0.18f;
    float btnH = windowH * 0.08f;
    button.setSize(sf::Vector2f(btnW, btnH));
    button.setOrigin(btnW / 2.0f, btnH / 2.0f);
    button.setPosition(cx, cy + windowH * 0.14f);
    button.setFillColor(sf::Color(120, 8, 10, 230));
    button.setOutlineThickness(2.0f);
    button.setOutlineColor(sf::Color(226, 30, 24));

    buttonText.setFont(font);
    buttonText.setString("START GAME");
    buttonText.setCharacterSize((unsigned int)(windowH * 0.04f));
    buttonText.setLetterSpacing(4.0f);
    buttonText.setFillColor(sf::Color(245, 240, 235));
    centerText(buttonText, cx, cy + windowH * 0.14f);

    setupBorderGlow();

    clock.restart();
    updateBorderGlow(0.0f);
    return true;
}

// build perimeter path for the glowing red border
void StartupScreen::setupBorderGlow()
{
    borderTrack.setSize(sf::Vector2f(windowW - 2.0f * borderPad, windowH - 2.0f * borderPad));
    borderTrack.setPosition(borderPad, borderPad);
    borderTrack.setFillColor(sf::Color::Transparent);
    borderTrack.setOutlineThickness(1.5f);
    borderTrack.setOutlineColor(sf::Color(160, 16, 18, 95));

    float headRadii[BORDER_HEAD_RINGS] = { 24.0f, 17.0f, 12.0f, 8.0f, 4.5f, 2.2f };
    sf::Color headColors[BORDER_HEAD_RINGS] =
    {
        sf::Color(210, 12, 16, 22),
        sf::Color(235, 18, 20, 38),
        sf::Color(255, 28, 24, 62),
        sf::Color(255, 55, 38, 105),
        sf::Color(255, 145, 120, 175),
        sf::Color(255, 235, 225, 235)
    };

    for (int i = 0; i < BORDER_HEAD_RINGS; i++)
    {
        borderHeadGlow[i].setRadius(headRadii[i]);
        borderHeadGlow[i].setOrigin(headRadii[i], headRadii[i]);
        borderHeadGlow[i].setFillColor(headColors[i]);
    }
}

int StartupScreen::getBorderEdge(float dist)
{
    float rectW = windowW - 2.0f * borderPad;
    float rectH = windowH - 2.0f * borderPad;

    if (dist < rectW)
    {
        return 0;
    }
    if (dist < rectW + rectH)
    {
        return 1;
    }
    if (dist < 2.0f * rectW + rectH)
    {
        return 2;
    }
    return 3;
}

void StartupScreen::getBorderPoint(float dist, float halfThick, sf::Vector2f& outerPt, sf::Vector2f& innerPt)
{
    float L = borderPad;
    float T = borderPad;
    float R = windowW - borderPad;
    float B = windowH - borderPad;
    float rectW = R - L;
    float rectH = B - T;

    if (dist < rectW)
    {
        float x = L + dist;
        outerPt = sf::Vector2f(x, T - halfThick);
        innerPt = sf::Vector2f(x, T + halfThick);
    }
    else if (dist < rectW + rectH)
    {
        float y = T + (dist - rectW);
        outerPt = sf::Vector2f(R + halfThick, y);
        innerPt = sf::Vector2f(R - halfThick, y);
    }
    else if (dist < 2.0f * rectW + rectH)
    {
        float x = R - (dist - rectW - rectH);
        outerPt = sf::Vector2f(x, B + halfThick);
        innerPt = sf::Vector2f(x, B - halfThick);
    }
    else
    {
        float y = B - (dist - 2.0f * rectW - rectH);
        outerPt = sf::Vector2f(L - halfThick, y);
        innerPt = sf::Vector2f(L + halfThick, y);
    }
}

void StartupScreen::getCornerPoint(int cornerIndex, float halfThick, sf::Vector2f& outerPt, sf::Vector2f& innerPt)
{
    float L = borderPad;
    float T = borderPad;
    float R = windowW - borderPad;
    float B = windowH - borderPad;

    if (cornerIndex == 0)
    {
        outerPt = sf::Vector2f(L - halfThick, T - halfThick);
        innerPt = sf::Vector2f(L + halfThick, T + halfThick);
    }
    else if (cornerIndex == 1)
    {
        outerPt = sf::Vector2f(R + halfThick, T - halfThick);
        innerPt = sf::Vector2f(R - halfThick, T + halfThick);
    }
    else if (cornerIndex == 2)
    {
        outerPt = sf::Vector2f(R + halfThick, B + halfThick);
        innerPt = sf::Vector2f(R - halfThick, B - halfThick);
    }
    else
    {
        outerPt = sf::Vector2f(L - halfThick, B + halfThick);
        innerPt = sf::Vector2f(L + halfThick, B - halfThick);
    }
}

// animate the red glow moving around the title box
void StartupScreen::updateBorderGlow(float t)
{
    float rectW = windowW - 2.0f * borderPad;
    float rectH = windowH - 2.0f * borderPad;
    float perimeter = 2.0f * (rectW + rectH);

    // full lap around the border every 5.8 seconds
    float lapSeconds = 5.8f;
    float headRaw = fmod(t * (perimeter / lapSeconds), perimeter);
    float beamLen = perimeter * 0.28f;
    float tailRaw = headRaw - beamLen;
    float stepDist = beamLen / (float)BORDER_BEAM_STEPS;

    // subtle breathing pulse on the outer aura
    float breathe = 0.85f + 0.15f * sin(t * 4.0f);

    float halfWidths[BORDER_GLOW_LAYERS] = { 13.0f, 7.0f, 3.2f, 1.3f };
    float maxAlphas[BORDER_GLOW_LAYERS] = { 34.0f * breathe, 75.0f * breathe, 160.0f, 245.0f };

    for (int layer = 0; layer < BORDER_GLOW_LAYERS; layer++)
    {
        int count = 0;
        float ht = halfWidths[layer];
        float prevRaw = tailRaw;
        float prevD = fmod(prevRaw, perimeter);
        if (prevD < 0.0f)
        {
            prevD += perimeter;
        }
        int prevEdge = getBorderEdge(prevD);

        for (int s = 0; s <= BORDER_BEAM_STEPS; s++)
        {
            float currRaw = tailRaw + stepDist * (float)s;
            float currD = fmod(currRaw, perimeter);
            if (currD < 0.0f)
            {
                currD += perimeter;
            }
            int currEdge = getBorderEdge(currD);

            if (s > 0 && currEdge != prevEdge && count + 2 <= BORDER_MAX_VERTS)
            {
                float distToCorner = 0.0f;
                if (prevEdge == 0)
                {
                    distToCorner = rectW - prevD;
                }
                else if (prevEdge == 1)
                {
                    distToCorner = (rectW + rectH) - prevD;
                }
                else if (prevEdge == 2)
                {
                    distToCorner = (2.0f * rectW + rectH) - prevD;
                }
                else
                {
                    distToCorner = perimeter - prevD;
                }

                float cRatio = ((prevRaw + distToCorner) - tailRaw) / beamLen;
                if (cRatio < 0.0f) cRatio = 0.0f;
                if (cRatio > 1.0f) cRatio = 1.0f;
                float cGlow = cRatio * cRatio;

                sf::Color cCol;
                if (layer == BORDER_GLOW_LAYERS - 1)
                {
                    int hot = (int)(185.0f * cRatio * cRatio * cRatio);
                    cCol = sf::Color(255, 65 + hot, 55 + hot, (sf::Uint8)(maxAlphas[layer] * cGlow));
                }
                else if (layer == BORDER_GLOW_LAYERS - 2)
                {
                    cCol = sf::Color(255, 34, 26, (sf::Uint8)(maxAlphas[layer] * cGlow));
                }
                else
                {
                    cCol = sf::Color(226, 20, 18, (sf::Uint8)(maxAlphas[layer] * cGlow));
                }

                sf::Vector2f cOuter;
                sf::Vector2f cInner;
                getCornerPoint((prevEdge + 1) % 4, ht, cOuter, cInner);
                borderStrips[layer][count++] = sf::Vertex(cOuter, cCol);
                borderStrips[layer][count++] = sf::Vertex(cInner, cCol);
            }

            if (count + 2 <= BORDER_MAX_VERTS)
            {
                float ratio = (float)s / (float)BORDER_BEAM_STEPS;
                float glow = ratio * ratio;

                sf::Color col;
                if (layer == BORDER_GLOW_LAYERS - 1)
                {
                    int hot = (int)(185.0f * ratio * ratio * ratio);
                    col = sf::Color(255, 65 + hot, 55 + hot, (sf::Uint8)(maxAlphas[layer] * glow));
                }
                else if (layer == BORDER_GLOW_LAYERS - 2)
                {
                    col = sf::Color(255, 34, 26, (sf::Uint8)(maxAlphas[layer] * glow));
                }
                else
                {
                    col = sf::Color(226, 20, 18, (sf::Uint8)(maxAlphas[layer] * glow));
                }

                sf::Vector2f outerPt;
                sf::Vector2f innerPt;
                getBorderPoint(currD, ht, outerPt, innerPt);
                borderStrips[layer][count++] = sf::Vertex(outerPt, col);
                borderStrips[layer][count++] = sf::Vertex(innerPt, col);
            }

            prevRaw = currRaw;
            prevD = currD;
            prevEdge = currEdge;
        }

        borderVertCounts[layer] = count;
    }

    // position the glowing tip flare at the leading edge of the boundary line
    sf::Vector2f headOuter;
    sf::Vector2f headInner;
    getBorderPoint(headRaw, 0.0f, headOuter, headInner);
    for (int i = 0; i < BORDER_HEAD_RINGS; i++)
    {
        borderHeadGlow[i].setPosition(headOuter);
    }
}

// handle start button hover, click, and enter/space
void StartupScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (stage != STAGE_READY)
    {
        return;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        hovering = button.getGlobalBounds().contains(mouse);
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        if (button.getGlobalBounds().contains(mouse))
        {
            startPressed = true;
        }
    }
    else if (event.type == sf::Event::KeyPressed && (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space))
    {
        startPressed = true;
    }
}

void StartupScreen::update()
{
    float t = clock.getElapsedTime().asSeconds();
    updateBorderGlow(t);

    if (stage == STAGE_LOADING)
    {
        progress = t / loadTime;
        if (progress >= 1.0f)
        {
            progress = 1.0f;
            stage = STAGE_READY;
        }
        barFill.setSize(sf::Vector2f(barBack.getSize().x * progress, barBack.getSize().y));

        int percent = (int)(progress * 100.0f);
        loadingText.setString("LOADING " + to_string(percent) + "%");
        centerText(loadingText, windowW / 2.0f, windowH / 2.0f + windowH * 0.17f);
    }
    else
    {
        // gentle pulse on the button outline once ready
        float pulse = (sin(t * 3.0f) + 1.0f) / 2.0f;
        int glow = 140 + (int)(115 * pulse);
        button.setOutlineColor(sf::Color(255, glow / 4, glow / 5));
        if (hovering)
        {
            button.setFillColor(sf::Color(190, 14, 16, 245));
        }
        else
        {
            button.setFillColor(sf::Color(120, 8, 10, 230));
        }
    }
}

// draw startup background, title card, glow border, and start button
void StartupScreen::draw(sf::RenderWindow& window)
{
    window.draw(bgSprite);
    window.draw(dimPanel);
    window.draw(titleText);
    window.draw(subtitleText);

    if (stage == STAGE_LOADING)
    {
        window.draw(barBack);
        window.draw(barFill);
        window.draw(loadingText);
    }
    else
    {
        window.draw(button);
        window.draw(buttonText);
    }

    window.draw(borderTrack);
    sf::RenderStates glowState(sf::BlendAdd);
    for (int layer = 0; layer < BORDER_GLOW_LAYERS; layer++)
    {
        if (borderVertCounts[layer] >= 4)
        {
            window.draw(borderStrips[layer], borderVertCounts[layer], sf::TriangleStrip, glowState);
        }
    }
    for (int i = 0; i < BORDER_HEAD_RINGS; i++)
    {
        window.draw(borderHeadGlow[i], glowState);
    }
}
