// Timber.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <SFML/Graphics.hpp>

using namespace sf;

int main()
{
    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Timber!", Style::Default);
    
    Texture textureBackground;
    textureBackground.loadFromFile("graphics/background.png");
    Sprite spriteBackground;
    spriteBackground.setTexture(textureBackground);
    spriteBackground.setPosition(0, 0);

    Texture textureTree;
    textureTree.loadFromFile("graphics/tree.png");
    Sprite spriteTree;
    spriteTree.setTexture(textureTree);
    const float TREE_HORIZONTAL_POSITION = 810;
    const float TREE_VERTICAL_POSITION = 0;
    spriteTree.setPosition(TREE_HORIZONTAL_POSITION, TREE_VERTICAL_POSITION);

    Texture textureBee;
    textureBee.loadFromFile("graphics/bee.png");
    Sprite spriteBee;
    spriteBee.setTexture(textureBee);
    const float BEE_HORIZONTAL_POSITION = 0;
    const float BEE_VERTICAL_POSITION = 800;
    spriteBee.setPosition(BEE_HORIZONTAL_POSITION, BEE_VERTICAL_POSITION);
    bool beeActive = false;
    float beeSpeed = 0, beeVerticalSpeed = 0;

    Texture textureCloud;
    textureCloud.loadFromFile("graphics/cloud.png");
    Sprite spriteCloud1, spriteCloud2, spriteCloud3;
    spriteCloud1.setTexture(textureCloud);
    spriteCloud2.setTexture(textureCloud);
    spriteCloud3.setTexture(textureCloud);
    spriteCloud1.setPosition(0, 0);
    spriteCloud2.setPosition(0, 150);
    spriteCloud3.setPosition(0, 300);
    bool cloud1Active = false, cloud2Active = false, cloud3Active = false;
    float cloud1Speed = 0, cloud2Speed = 0, cloud3Speed = 0;

    Clock clock;
    bool paused = true;

    while (window.isOpen()) 
    {
        if (Keyboard::isKeyPressed(Keyboard::Escape)) 
        {
            window.close();
        }
        else if (Keyboard::isKeyPressed(Keyboard::Enter))
        {
            paused = false;
        }
        window.clear();
        if (!paused) 
        {

        }
        //  измеряем время
        Time dt = clock.restart();
        //  начальное условие
        if (!beeActive) 
        {
            srand((int)time(0));
            beeSpeed = (rand() % 200) + 200;
            beeVerticalSpeed = (rand() % 100) + 100;
            srand((int)time(0) * 10);
            float height = (rand() % 1350) + 500;
            spriteBee.setPosition(2000, height);
            beeActive = true;

        }
        //  когда пчела начала движение (основная ветка)
        else 
        {
            if (spriteBee.getPosition().y < 100 || spriteBee.getPosition().y > 880)
            {
                beeVerticalSpeed *= -1;
            }
            spriteBee.setPosition(spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()), spriteBee.getPosition().y + (beeVerticalSpeed * dt.asSeconds()));
            //spriteBee.setPosition(spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()), spriteBee.getPosition().y);
            if (spriteBee.getPosition().x < -100)
            {
                beeActive = false;
            }
        }
        //  1 облако
        const int LEFT_LIMIT = -300;
        if (!cloud1Active)
        {
            srand((int)time(0) * 10);
            cloud1Speed = (rand() % 200);
            srand((int)time(0) * 10);
            float height = (rand() % 150);
            spriteCloud1.setPosition(LEFT_LIMIT, height);
            cloud1Active = true;
        }
        else 
        {
            spriteCloud1.setPosition(spriteCloud1.getPosition().x + (cloud1Speed * dt.asSeconds()), spriteCloud1.getPosition().y);
            if (spriteCloud1.getPosition().x > 1920)
            {
                cloud1Active = false;
            }
        }
        //  2 облако
        if (!cloud2Active)
        {
            srand((int)time(0) * 20);
            cloud2Speed = (rand() % 200);
            srand((int)time(0) * 20);
            float height = (rand() % 300) - 150;
            spriteCloud2.setPosition(LEFT_LIMIT, height);
            cloud2Active = true;
        }
        else
        {
            spriteCloud2.setPosition(spriteCloud2.getPosition().x + (cloud2Speed * dt.asSeconds()), spriteCloud2.getPosition().y);
            if (spriteCloud2.getPosition().x > 1920)
            {
                cloud2Active = false;
            }
        }
        //  3 облако
        if (!cloud3Active)
        {
            srand((int)time(0) * 30);
            cloud3Speed = (rand() % 200);
            srand((int)time(0) * 30);
            float height = (rand() % 450) - 150;
            spriteCloud3.setPosition(LEFT_LIMIT, height);
            cloud3Active = true;
        }
        else
        {
            spriteCloud3.setPosition(spriteCloud3.getPosition().x + (cloud3Speed * dt.asSeconds()), spriteCloud3.getPosition().y);
            if (spriteCloud3.getPosition().x > 1920)
            {
                cloud3Active = false;
            }
        }
        window.draw(spriteBackground);
        
        window.draw(spriteCloud1);
        window.draw(spriteCloud2);
        window.draw(spriteCloud3);
        
        window.draw(spriteTree);
        window.draw(spriteBee);
        
        window.display();
    }
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
