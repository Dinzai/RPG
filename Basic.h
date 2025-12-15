#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "SceneManager.h"
#include <math.h>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

struct LoadAssets
{

	sf::Texture LoadTexture(std::string fileLocation)
	{
		tempTexture.loadFromFile(fileLocation);
		return tempTexture;
	}

	sf::Font LoadFont()
	{
		tempFont.loadFromFile("Assets/tilt.ttf");
		return tempFont;
	}
	
	void LoadDialoug() 
	{
		file = new std::ifstream ("Assets/demo.txt");
		
		if (file->is_open()) 
		{
			std::string line;
			while (std::getline(*file, line))
			{			
				size_t pos = 0;
				while ((pos = line.find("\\n", pos)) != std::string::npos) 
				{
					line.replace(pos, 2, "\n");
					pos += 1; 
				}

				allWords.push_back(line);
			}
		}
	}


	std::vector<std::string> allWords;
private:
	sf::Texture tempTexture;
	std::ifstream* file;
	
	sf::Font tempFont;
};

class BasicEntity
{
public:

	void Init()
	{
		basicTexture = imageLoader.LoadTexture(fileLocation);
		basicSprite.setTexture(basicTexture);
		basicSprite.setScale(4, 4);
		basicSprite.setPosition(position);
	}

	virtual void Update(sf::Time& deltaTime)
	{

	}

	void Drawable(sf::RenderWindow& window)
	{
		if (isAlive == true)
		{
			window.draw(basicSprite);
		}

	}

	bool BasicCollision(sf::Sprite collidedSprite) 
	{
		if (basicSprite.getGlobalBounds().intersects(collidedSprite.getGlobalBounds()))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	bool ComplexCollision(sf::Sprite collidedSprite, sf::Vector2f offset)
	{
		sf::FloatRect futureBounds = basicSprite.getGlobalBounds();
		futureBounds.left += offset.x;
		futureBounds.top += offset.y;

		return futureBounds.intersects(collidedSprite.getGlobalBounds());

	}

	sf::Vector2f CalculateOffset(sf::Time deltaTime)
	{
		sf::Vector2f offset(0.0f, 0.0f);

		if (isMoveUp)
		{
			offset.y -= movementSpeed * deltaTime.asSeconds();
		}

		if (isMoveDown)
		{
			offset.y += movementSpeed * deltaTime.asSeconds();
		}

		if (isMoveLeft)
		{
			offset.x -= movementSpeed * deltaTime.asSeconds();
		}

		if (isMoveRight)
		{
			offset.x += movementSpeed * deltaTime.asSeconds();
		}

		return offset;
	}

	

public:

	//Attributes
	LoadAssets imageLoader;
	sf::Texture basicTexture;
	sf::Sprite basicSprite;
	sf::Vector2f position;
	std::string fileLocation;

	bool collided = false;

	float movementSpeed = 0;
	bool isAlive = false;

	bool isMoveRight = false;
	bool isMoveLeft = false;
	bool isMoveUp = false;
	bool isMoveDown = false;


};

class Button
{
public:

	Button() 
	{

	}

	Button(sf::Text& text)
	{
		tempText = &text;
	}

	Button(sf::Sprite& sprite)
	{
		tempSprite = &sprite;
	}

	virtual void CheckCollision(sf::Vector2f mousePosition)
	{

		if (tempText->getGlobalBounds().contains(mousePosition))
		{
			tempText->setFillColor(sf::Color::Green);
		}
		else
		{
			tempText->setFillColor(sf::Color::Black);
		}
	}

	virtual void CheckSpriteCollision(sf::Vector2f mousePosition)
	{

		if (tempSprite->getGlobalBounds().contains(mousePosition))
		{
			tempSprite->setColor(sf::Color::Green);
		}
		else
		{
			tempSprite->setColor(sf::Color::White);
		}
	}

	virtual bool CanClick(sf::Vector2f mousePosition)
	{

		if (tempText->getGlobalBounds().contains(mousePosition))
		{
			if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
			{
				return true;
			}
		}
		else
		{
			return false;
		}

	}

	virtual bool CanClickSprite(sf::Vector2f mousePosition)
	{

		if (tempSprite->getGlobalBounds().contains(mousePosition))
		{
			if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
			{
				return true;
			}
		}
		else
		{
			return false;
		}

	}

	bool isPressed;

protected:

	sf::Text* tempText = nullptr;
	sf::Sprite* tempSprite = nullptr;
};

class DialougSystem : public Button
{

public:

	void load()
	{

		speechTexture.loadFromFile("Assets/talkBubble.png");
		dialougBoxTexture.loadFromFile("Assets/dialougBox.png");

		theFont = asset.LoadFont();
		dialougText.setFont(theFont);
		dialougText.setCharacterSize(30);

		speechSprite.setTexture(speechTexture);
		speechSprite.setScale(4, 4);

		dialougBoxSprite.setTexture(dialougBoxTexture);
		dialougBoxSprite.setScale(6, 2);

	}

	DialougSystem(sf::Sprite& sprite)
	{
		load();
		tempSprite = &sprite;
	}

	void Reset()
	{
		speechSprite.setColor(sf::Color::Transparent);
		dialougBoxSprite.setColor(sf::Color::Transparent);
		dialougText.setFillColor(sf::Color::Transparent);
		conversationState = 0;
	}

	void CheckSpriteCollision(sf::Vector2f mousePosition) override
	{

		if (tempSprite->getGlobalBounds().contains(mousePosition))
		{
			speechSprite.setColor(sf::Color::White);
			speechSprite.setPosition(tempSprite->getPosition() + sf::Vector2f(40, -40));

		}
		else
		{
			Reset();
		}
	}

	void Drawable(sf::RenderWindow& window)
	{
		window.draw(speechSprite);
		window.draw(dialougBoxSprite);
		window.draw(dialougText);
	}

	void setDialoug(std::string& words)
	{

		dialougText.setString(words);


	}

	bool CanClickSprite(sf::Vector2f mousePosition) override
	{
		if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
		{
			if (tempSprite->getGlobalBounds().contains(mousePosition))
			{
				conversationState++;
				speechSprite.setColor(sf::Color::Transparent);
				dialougBoxSprite.setPosition(tempSprite->getPosition() + sf::Vector2f(5, -110));
				dialougText.setPosition(tempSprite->getPosition() + sf::Vector2f(10, -110));
				dialougText.setFillColor(sf::Color::Black);
				dialougBoxSprite.setColor(sf::Color::White);
				return true;

			}
			else
			{
				return false;
			}

		}


	}

	enum ConversationStates
	{
		Start = 1,
		Middle,
		End,
		Close
	};

	int conversationState = 0;

	LoadAssets asset;

	sf::Font theFont;
	sf::Text dialougText;

	sf::Texture speechTexture;
	sf::Sprite speechSprite;

	sf::Texture dialougBoxTexture;
	sf::Sprite dialougBoxSprite;


};
