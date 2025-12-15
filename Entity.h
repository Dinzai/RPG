#include "Basic.h"

struct Camera
{

	void Update(sf::RenderWindow& window, sf::Sprite& sprite)
	{
		cameraView.setCenter(sprite.getPosition());
		window.setView(cameraView);
	}

private:

	sf::View cameraView;
};

struct Animation
{

	void Init(sf::Sprite& sprite)
	{
		spriteSheet.height = 16;
		spriteSheet.width = 16;
		spriteSheet.top = 0;
		spriteSheet.left = 0;
		sprite.setTextureRect(spriteSheet);

	
		

	}

	void Update(sf::Sprite& sprite)
	{
		if (isWalkUp)
		{
			isMoving = true;
			if (animClock.getElapsedTime().asSeconds() > 0.15f)
			{
				if (spriteSheet.top == 0 || spriteSheet.top == 16 || spriteSheet.top == 48)
				{
					spriteSheet.top = 32;
				}
				else if (spriteSheet.left == 0)
				{
					spriteSheet.left = 16;
				}
				else if (spriteSheet.left == 16)
				{
					spriteSheet.left = 32;
				}
				else if (spriteSheet.left == 32)
				{
					spriteSheet.left = 48;
				}
				else if (spriteSheet.left == 48)
				{
					spriteSheet.left = 0;
				}

				sprite.setTextureRect(spriteSheet);
				animClock.restart();
			}
		}

		if (isWalkDown)//if monster this is players 
		{
			isMoving = true;
			if (animClock.getElapsedTime().asSeconds() > 0.15f)
			{
				if (spriteSheet.top == 16 || spriteSheet.top == 32 || spriteSheet.top == 48)
				{
					spriteSheet.top = 0;
				}
				else if (spriteSheet.left == 0)
				{
					spriteSheet.left = 16;
				}
				else if (spriteSheet.left == 16)
				{
					spriteSheet.left = 32;
				}
				else if (spriteSheet.left == 32)
				{
					spriteSheet.left = 48;
				}
				else if (spriteSheet.left == 48)
				{
					spriteSheet.left = 0;
				}

				sprite.setTextureRect(spriteSheet);
				animClock.restart();
			}
		}


		if (isWalkLeft)
		{
			isMoving = true;
			if (animClock.getElapsedTime().asSeconds() > 0.15f)
			{
				if (spriteSheet.top == 0 || spriteSheet.top == 16 || spriteSheet.top == 32)
				{
					spriteSheet.top = 48;
				}
				else if (spriteSheet.left == 0)
				{
					spriteSheet.left = 16;
				}
				else if (spriteSheet.left == 16)
				{
					spriteSheet.left = 32;
				}
				else if (spriteSheet.left == 32)
				{
					spriteSheet.left = 48;
				}
				else if (spriteSheet.left == 48)
				{
					spriteSheet.left = 0;
				}

				sprite.setTextureRect(spriteSheet);
				animClock.restart();
			}
		}

		if (isWalkRight)//if monster this is enemies
		{
			isMoving = true;
			if (animClock.getElapsedTime().asSeconds() > 0.15f)
			{
				if (spriteSheet.top == 0 || spriteSheet.top == 32 || spriteSheet.top == 48)
				{
					spriteSheet.top = 16;
				}
				else if (spriteSheet.left == 0)
				{
					spriteSheet.left = 16;
				}
				else if (spriteSheet.left == 16)
				{
					spriteSheet.left = 32;
				}
				else if (spriteSheet.left == 32)
				{
					spriteSheet.left = 48;
				}
				else if (spriteSheet.left == 48)
				{
					spriteSheet.left = 0;
				}

				sprite.setTextureRect(spriteSheet);
				animClock.restart();
			}
		}


		if (!isWalkUp || !isWalkDown || !isWalkLeft || !isWalkRight)
		{
			isMoving = false;
			if (animClock.getElapsedTime().asSeconds() > 0.15f)
			{
				spriteSheet.left = 0;

				sprite.setTextureRect(spriteSheet);
				animClock.restart();

			}
		}



	}

	bool isWalkUp = false;
	bool isWalkDown = false;
	bool isWalkLeft = false;
	bool isWalkRight = false;

	bool isMoving = false;

private:
	sf::Clock animClock;
	sf::IntRect spriteSheet;
};

struct Sound
{
	void Init(std::string fileLocation, int volume)
	{
		buffer.loadFromFile(fileLocation);
		soundEffect.setBuffer(buffer);
		soundEffect.setVolume(volume);
	}

	void PlaySound()
	{
		isPlying = true;
		if (isPlying)
		{
			soundEffect.play();
			isPlying = false;
		}
		else
		{
			soundEffect.stop();
		}


	}

private:

	sf::SoundBuffer buffer;
	sf::Sound soundEffect;
	bool isPlying = false;

};

enum class FormatTypes //types of monsters, rock paper siccors
{
	Corrupt,
	Memory,
	Encryption

	// Memory > Encryption
	// Corrupt > Memory
	// Encrpytion > Corrupt
};

struct Stats
{

	void Init()
	{
		maxHealth = health;
	}

	void DrawableHealth(sf::Vector2f healthPosition, sf::RenderWindow& window)
	{


		sf::VertexArray HealthBar(sf::Quads, 8);

		sf::Vector2f healthBarPositionCorner1(-214, -240);
		healthBarPositionCorner1 += healthPosition;

		sf::Vector2f healthBarPositionCorner2(-214, -220);
		healthBarPositionCorner2 += healthPosition;

		sf::Vector2f healthBarPositionCorner3(-280, -220);
		healthBarPositionCorner3 += healthPosition;

		sf::Vector2f healthBarPositionCorner4(-280, -240);
		healthBarPositionCorner4 += healthPosition;

		sf::Vector2f healthBarPositionCorner5(-280, -240);
		healthBarPositionCorner5 += healthPosition;

		sf::Vector2f healthBarPositionCorner6(-280, -220);
		healthBarPositionCorner6 += healthPosition;

		sf::Vector2f healthBarPositionCorner7(-400, -220);
		healthBarPositionCorner7 += healthPosition;

		sf::Vector2f healthBarPositionCorner8(-400, -240);
		healthBarPositionCorner8 += healthPosition;

		theFont = asset.LoadFont();
		std::stringstream hp;
		hp << health;
		HpText.setFont(theFont);
		HpText.setString(hp.str().c_str());
		HpText.setPosition(healthPosition + sf::Vector2f(-250, -300));
		HpText.setCharacterSize(50);
		HpText.setFillColor(sf::Color::Black);
		HpText.setStyle(sf::Text::Italic);

		std::stringstream lvl;
		lvl << level;
		levelText.setFont(theFont);
		levelText.setString(lvl.str().c_str());
		levelText.setPosition(healthPosition + sf::Vector2f(-400, -300));
		levelText.setCharacterSize(50);
		levelText.setFillColor(sf::Color::Black);
		levelText.setStyle(sf::Text::Bold);

		window.draw(HpText);
		window.draw(levelText);

		if (health == maxHealth)
		{
			HealthBar[0].position = healthBarPositionCorner1;
			HealthBar[1].position = healthBarPositionCorner2;
			HealthBar[2].position = healthBarPositionCorner3;
			HealthBar[3].position = healthBarPositionCorner4;
			HealthBar[4].position = healthBarPositionCorner5;
			HealthBar[5].position = healthBarPositionCorner6;
			HealthBar[6].position = healthBarPositionCorner7;
			HealthBar[7].position = healthBarPositionCorner8;

			HealthBar[0].color = sf::Color::Green;
			HealthBar[1].color = sf::Color::Green;
			HealthBar[2].color = sf::Color::Green;
			HealthBar[3].color = sf::Color::Green;
			HealthBar[4].color = sf::Color::Green;
			HealthBar[5].color = sf::Color::Green;
			HealthBar[6].color = sf::Color::Green;
			HealthBar[7].color = sf::Color::Green;

			window.draw(HealthBar);
		}
		else if (health <= threeQuaterHealth && health > halfHealthHealth)
		{
			HealthBar[0].position = healthBarPositionCorner1;
			HealthBar[1].position = healthBarPositionCorner2;
			HealthBar[2].position = healthBarPositionCorner3;
			HealthBar[3].position = healthBarPositionCorner4;
			HealthBar[4].position = healthBarPositionCorner5;
			HealthBar[5].position = healthBarPositionCorner6;
			HealthBar[6].position = healthBarPositionCorner7;
			HealthBar[7].position = healthBarPositionCorner8;

			HealthBar[0].color = sf::Color::Red;
			HealthBar[1].color = sf::Color::Red;
			HealthBar[2].color = sf::Color::Green;
			HealthBar[3].color = sf::Color::Green;
			HealthBar[4].color = sf::Color::Green;
			HealthBar[5].color = sf::Color::Green;
			HealthBar[6].color = sf::Color::Green;
			HealthBar[7].color = sf::Color::Green;

			window.draw(HealthBar);
		}
		else if (health <= halfHealthHealth && health > quaterHealth)
		{
			HealthBar[0].position = healthBarPositionCorner1;
			HealthBar[1].position = healthBarPositionCorner2;
			HealthBar[2].position = healthBarPositionCorner3;
			HealthBar[3].position = healthBarPositionCorner4;
			HealthBar[4].position = healthBarPositionCorner5;
			HealthBar[5].position = healthBarPositionCorner6;
			HealthBar[6].position = healthBarPositionCorner7;
			HealthBar[7].position = healthBarPositionCorner8;

			HealthBar[0].color = sf::Color::Red;
			HealthBar[1].color = sf::Color::Red;
			HealthBar[2].color = sf::Color::Red;
			HealthBar[3].color = sf::Color::Red;
			HealthBar[4].color = sf::Color::Green;
			HealthBar[5].color = sf::Color::Green;
			HealthBar[6].color = sf::Color::Green;
			HealthBar[7].color = sf::Color::Green;

			window.draw(HealthBar);
		}
		else if (health <= quaterHealth && health > 0)
		{
			HealthBar[0].position = healthBarPositionCorner1;
			HealthBar[1].position = healthBarPositionCorner2;
			HealthBar[2].position = healthBarPositionCorner3;
			HealthBar[3].position = healthBarPositionCorner4;
			HealthBar[4].position = healthBarPositionCorner5;
			HealthBar[5].position = healthBarPositionCorner6;
			HealthBar[6].position = healthBarPositionCorner7;
			HealthBar[7].position = healthBarPositionCorner8;

			HealthBar[0].color = sf::Color::Red;
			HealthBar[1].color = sf::Color::Red;
			HealthBar[2].color = sf::Color::Red;
			HealthBar[3].color = sf::Color::Red;
			HealthBar[4].color = sf::Color::Red;
			HealthBar[5].color = sf::Color::Red;
			HealthBar[6].color = sf::Color::Green;
			HealthBar[7].color = sf::Color::Green;

			window.draw(HealthBar);
		}
		else if (health <= 0)
		{
			health = 0;
			HealthBar[0].position = healthBarPositionCorner1;
			HealthBar[1].position = healthBarPositionCorner2;
			HealthBar[2].position = healthBarPositionCorner3;
			HealthBar[3].position = healthBarPositionCorner4;
			HealthBar[4].position = healthBarPositionCorner5;
			HealthBar[5].position = healthBarPositionCorner6;
			HealthBar[6].position = healthBarPositionCorner7;
			HealthBar[7].position = healthBarPositionCorner8;

			HealthBar[0].color = sf::Color::Red;
			HealthBar[1].color = sf::Color::Red;
			HealthBar[2].color = sf::Color::Red;
			HealthBar[3].color = sf::Color::Red;
			HealthBar[4].color = sf::Color::Red;
			HealthBar[5].color = sf::Color::Red;
			HealthBar[6].color = sf::Color::Red;
			HealthBar[7].color = sf::Color::Red;

			window.draw(HealthBar);
		}

	}

	int maxHealth = 0;
	float threeQuaterHealth = 0;
	float halfHealthHealth = 0;
	float quaterHealth = 0;

	int health = 0;
	int physicalDamage = 0;
	int magicDamage = 0;
	int defence = 0;
	int speed = 0;
	int level = 0;

	float exp = 0;

	sf::Text HpText;
	sf::Text levelText;

private:
	sf::Font theFont;
	LoadAssets asset;

};

struct Attacks
{


	void Init()
	{
		theFont = asset.LoadFont();
		attackText.setFont(theFont);
		attackText.setCharacterSize(40);
		attackText.setString(name);
		attackButton = new Button(attackText);
	}

	void LateUpdate(sf::Vector2f& mousePos)
	{
		attackButton->CheckCollision(mousePos);
	}

	void FixedUpdate(sf::Vector2f& mousePos)
	{
		attackButton->isPressed = attackButton->CanClick(mousePos);
	}

	void Drawable(sf::RenderWindow& window)
	{
		if (isAttackActive)
		{
			window.draw(attackText);
		}
	}

	std::string name;
	int basePower = 0;
	float accuracy = 0;
	bool isAttackActive = false;

	Button* attackButton = nullptr;
	sf::Text attackText;
	sf::Font theFont;

private:

	LoadAssets asset;

};

class Entity : public BasicEntity
{
public:

	Entity()
	{

	}

	Entity(std::string imageFile, sf::Vector2f worldPosition)
	{
		isAlive = true;
		fileLocation = imageFile;
		position = worldPosition;

	}

public:

	Camera camera;
	Animation animation;
	Sound sound;

};

class Item : public Entity
{
public:


	Item()
	{

	}

	Item(std::string filePath, sf::Vector2f thePosition) : Entity(filePath, thePosition)
	{
		theFont = assets.LoadFont();
		itemText.setFont(theFont);
		itemText.setCharacterSize(40);
		itemButton = new Button(itemText);

		awardText.setFont(theFont);
		awardText.setCharacterSize(55);
		awardText.setFillColor(sf::Color::Black);
		awardText.setStyle(sf::Text::Bold);
		awardText.setString("Obtained the NetCard!\n\n\nClick Item to continue");

		Init();
	}

	void LateUpdate(sf::Vector2f& mousePos)
	{
		itemButton->CheckCollision(mousePos);
	}

	void FixedUpdate(sf::Vector2f& mousePos)
	{
		itemButton->isPressed = itemButton->CanClick(mousePos);
	}

	void SetPosition(sf::Vector2f position)
	{
		basicSprite.setPosition(position);
	}

	void SetText(sf::Vector2f position, std::string itemDescription)
	{
		itemText.setPosition(position);
		itemText.setString(itemDescription);
	}

	void SetImageButton(sf::Vector2f position) 
	{
		basicSprite.setScale(6, 6);
		awardText.setPosition(position + sf::Vector2f(-100, -90));
		basicSprite.setPosition(position);
		imageButton = new Button(basicSprite);
	}

	void LateAwardUpdate(sf::Vector2f& mousePos)
	{
		imageButton->CheckSpriteCollision(mousePos);
	}

	void FixedAwardUpdate(sf::Vector2f& mousePos)
	{
		imageButton->isPressed = imageButton->CanClickSprite(mousePos);
	}

	void AwardItem(sf::RenderWindow& window)
	{
		if (hasItem)
		{
			
			window.draw(itemText);

			if (itemButton->isPressed)
			{
				imageButton = nullptr;
				basicSprite.setColor(sf::Color::White);
				basicSprite.setScale(4, 4);
				window.draw(basicSprite);
			}

		}
		if (isAwarded)
		{
			window.draw(awardText);
			window.draw(basicSprite);
		}
		
	}

	sf::Text awardText;

	sf::Text itemText;
	sf::Font theFont;

	Button* itemButton;

	Button* imageButton; 

	bool hasItem = false;
	bool isAwarded = false;

private:
	LoadAssets assets;

};

class MonsterTrees : public BasicEntity
{
public:

	MonsterTrees(std::string imageFile, sf::Vector2f worldPosition)
	{
		fileLocation = imageFile;
		position = worldPosition;
		isAlive = true;
		treeButton = new Button(basicSprite);
	}

	void InitBattle(States& state) 
	{
		state.IncrimentGameState();
		state.IncrimentGameState();
		state.IncrimentGameState();
		state.IncrimentGameState();
		state.DebugWindowState();
	}

	void LateUpdate(sf::Vector2f& mousePos, States& state) 
	{
		treeButton->CheckSpriteCollision(mousePos);
		if (treeButton->isPressed) 
		{
			InitBattle(state);
		}
	}

	void FixedUpdate(sf::Vector2f& mousePos)
	{
		treeButton->isPressed = treeButton->CanClickSprite(mousePos);
	}

	Button* treeButton;

};

class AllAttacks
{

public:

	void Init()
	{

		attackOne->name = "Trickle";
		attackOne->basePower = 30;
		attackOne->accuracy = 100;
		attackOne->Init();


		attackTwo->name = "Decode";
		attackTwo->basePower = 30;
		attackTwo->accuracy = 100;
		attackTwo->Init();


		attackThree->name = "Zip";
		attackThree->basePower = 30;
		attackThree->accuracy = 100;
		attackThree->Init();

	}

	Attacks* attackOne = new Attacks();

	Attacks* attackTwo = new Attacks();
	Attacks* attackThree = new Attacks();

};

class Monster : public Entity
{

public:
	Monster()
	{

	}

	Monster(std::string filePath, sf::Vector2f thePosition) : Entity(filePath, thePosition)
	{

		Init();
		basicSprite.setScale(8, 8);
		attack.Init();
	}

	void MonsterInit()
	{
		animation.Init(basicSprite);
		theFont = assets.LoadFont();

		monsterNameText.setFont(theFont);
		monsterNameText.setCharacterSize(40);
		monsterNameText.setFillColor(sf::Color::Black);
		monsterNameText.setString(monsterName);
		monsterNameText.setStyle(sf::Text::Bold);

		stats.maxHealth = stats.health;
		stats.threeQuaterHealth = stats.health * 0.98f;
		stats.halfHealthHealth = stats.health * 0.75f;
		stats.quaterHealth = stats.health * 0.35f;

	}

	void Update(sf::Time& deltaTime) override
	{

		animation.Update(basicSprite);
		if (isPlayers)
		{
			animation.isWalkDown = true;
		}
		else if (!isPlayers)
		{
			animation.isWalkRight = true;
		}

	}

	void DrawableHealth(sf::Vector2f position, sf::RenderWindow& window)
	{
		if (isPlayers)
		{
			monsterNameText.setPosition(position + sf::Vector2f(-340, -300));
		}
		if (!isPlayers)
		{
			monsterNameText.setPosition(position + sf::Vector2f(-340, -290));
		}



		stats.DrawableHealth(position, window);
		window.draw(monsterNameText);
	}

	std::string monsterName;
	sf::Text monsterNameText;
	sf::Font theFont;

	LoadAssets assets;

	FormatTypes type;
	Attacks attack;
	Stats stats;

	bool isPlayers = false;

};

class AllMonsters
{
public:
	void Init()
	{
		attacks.Init();

		basicMemoryMonster = new Monster("Assets/monster001.png", sf::Vector2f(0, 0));
		basicMemoryMonster->attack = *attacks.attackOne;
		basicMemoryMonster->stats.level = 5;
		basicMemoryMonster->stats.health = 10;
		basicMemoryMonster->stats.physicalDamage = 12;
		basicMemoryMonster->stats.defence = 10;
		basicMemoryMonster->stats.magicDamage = 8;
		basicMemoryMonster->stats.speed = 9;
		basicMemoryMonster->monsterName = "Mu";
		basicMemoryMonster->isPlayers = false;
		basicMemoryMonster->MonsterInit();

		basicEncrpytionMonster = new Monster("Assets/monster002.png", sf::Vector2f(0, 0));
		basicEncrpytionMonster->attack = *attacks.attackTwo;
		basicEncrpytionMonster->stats.level = 5;
		basicEncrpytionMonster->stats.health = 10;
		basicEncrpytionMonster->stats.physicalDamage = 8;
		basicEncrpytionMonster->stats.defence = 10;
		basicEncrpytionMonster->stats.magicDamage = 12;
		basicEncrpytionMonster->stats.speed = 9;
		basicEncrpytionMonster->monsterName = "Du";
		basicEncrpytionMonster->isPlayers = false;
		basicEncrpytionMonster->MonsterInit();

		basicCorruptionMonster = new Monster("Assets/monster003.png", sf::Vector2f(0, 0));
		basicCorruptionMonster->attack = *attacks.attackThree;
		basicCorruptionMonster->stats.level = 5;
		basicCorruptionMonster->stats.health = 12;
		basicCorruptionMonster->stats.physicalDamage = 9;
		basicCorruptionMonster->stats.defence = 13;
		basicCorruptionMonster->stats.magicDamage = 9;
		basicCorruptionMonster->stats.speed = 7;
		basicCorruptionMonster->monsterName = "Zu";
		basicCorruptionMonster->isPlayers = false;
		basicCorruptionMonster->MonsterInit();

	}

	Monster* basicMemoryMonster = nullptr;
	Monster* basicEncrpytionMonster = nullptr;
	Monster* basicCorruptionMonster = nullptr;

	AllAttacks attacks;

};

struct Player : public Entity
{

	Player(std::string filePath, sf::Vector2f thePosition) : Entity(filePath, thePosition)
	{
		animation.Init(basicSprite);
		sound.Init("Assets/walk.wav", 100);
		movementSpeed = 200.0f;
	}

	void KeyPress()
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
		{
			isMoveUp = true;

		}
		else
		{
			animation.isWalkUp = false;
			isMoveUp = false;

		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
		{

			isMoveDown = true;
		}
		else
		{
			animation.isWalkDown = false;
			isMoveDown = false;

		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
		{

			isMoveLeft = true;
		}
		else
		{
			animation.isWalkLeft = false;
			isMoveLeft = false;

		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
		{

			isMoveRight = true;
		}
		else
		{
			animation.isWalkRight = false;
			isMoveRight = false;

		}
	}

	void Update(sf::Time& deltaTime) override
	{
		animation.Update(basicSprite);

		if (!collided)
		{
			if (isMoveUp == true)
			{
				animation.isWalkUp = true;
				basicSprite.move(0, -movementSpeed * deltaTime.asSeconds());

			}

			else if (isMoveDown == true)
			{
				animation.isWalkDown = true;
				basicSprite.move(0, movementSpeed * deltaTime.asSeconds());

			}

			else if (isMoveLeft == true)
			{
				animation.isWalkLeft = true;
				basicSprite.move(-movementSpeed * deltaTime.asSeconds(), 0);

			}

			else if (isMoveRight == true)
			{
				animation.isWalkRight = true;
				basicSprite.move(movementSpeed * deltaTime.asSeconds(), 0);

			}
		}

	}

	Monster playerMonster;

	Item* netCard;

};

class BattleZone
{

public:

	void Init()
	{
		theFont = asset.LoadFont();

		battleSceneTexture.loadFromFile("Assets/battleScene.png");
		battleSceneSprite.setTexture(battleSceneTexture);
		battleSceneSprite.setScale(4, 3);

		attackOptionText.setFont(theFont);
		attackOptionText.setCharacterSize(40);
		attackOptionText.setString("Attack?");
		attackOptionButton = new Button(attackOptionText);

		itemOptionText.setFont(theFont);
		itemOptionText.setCharacterSize(40);
		itemOptionText.setString("Item?");
		itemOptionButton = new Button(itemOptionText);

		runOptionText.setFont(theFont);
		runOptionText.setCharacterSize(40);
		runOptionText.setString("Run?");
		runOptionButton = new Button(runOptionText);

		oponentMoveText.setFont(theFont);
		oponentMoveText.setCharacterSize(40);
		oponentMoveText.setFillColor(sf::Color::Black);
		oponentMoveText.setString("The opponent attacked, \nclick anywhere to continue");


	}

	void CalculateDamage(Monster& attackingMonster, Monster& defendingMonster)
	{
		int damage = 0;
		int basePowwer = attackingMonster.attack.basePower;
		int attack = attackingMonster.stats.physicalDamage;
		int defence = defendingMonster.stats.defence;
		int level = attackingMonster.stats.level;
		int levelDefence = defendingMonster.stats.level;

		float divider = 0;
		divider = defence / attack;

		damage = (level * (basePowwer + attack / pow(2, divider))) / (defence * 3);
		std::cout << "\nthe damage is: " << damage;
		defendingMonster.stats.health -= damage;

	}

	void Update(sf::Vector2f mousePos, Player& player, Monster& opponentMonster)
	{
		if (isPlayersTurn)
		{
			attackOptionButton->CheckCollision(mousePos);
			itemOptionButton->CheckCollision(mousePos);
			runOptionButton->CheckCollision(mousePos);
		}
		battleSceneSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-300, -100));
		attackOptionText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-210, 210));
		itemOptionText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-70, 210));
		runOptionText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-210, 245));
		oponentMoveText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-210, 210));
		player.playerMonster.attack.attackText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(0, 210));
		player.playerMonster.basicSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-210, 50));
		opponentMonster.basicSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(80, -100));

	}

	void FixedUpdate(sf::Vector2f mousePos)
	{
		if (isPlayersTurn)
		{
			attackOptionButton->isPressed = attackOptionButton->CanClick(mousePos);
			itemOptionButton->isPressed = itemOptionButton->CanClick(mousePos);
			runOptionButton->isPressed = runOptionButton->CanClick(mousePos);

		}

	}

	void Drawable(sf::RenderWindow& window, Player& player)
	{
		window.draw(battleSceneSprite);
		if (isPlayersTurn)
		{
			if (!isAttackOption && !isItemOption && !isRunOption)
			{
				window.draw(attackOptionText);
				window.draw(itemOptionText);
				window.draw(runOptionText);
			}
			player.playerMonster.attack.Drawable(window);
		}
		else
		{
			window.draw(oponentMoveText);
		}

	}

	LoadAssets asset;

	sf::Texture battleSceneTexture;
	sf::Sprite battleSceneSprite;

	sf::Font theFont;
	sf::Text attackOptionText;
	sf::Text itemOptionText;
	sf::Text runOptionText;

	sf::Text physicalAttackText;
	sf::Text magicAttackText;

	sf::Text oponentMoveText;

	Button* attackOptionButton = nullptr;
	Button* itemOptionButton = nullptr;
	Button* runOptionButton = nullptr;


	bool isAttackOption = false;
	bool isItemOption = false;
	bool isRunOption = false;

	bool isPlayersTurn = true;

};

class GUI
{

public:
	void Init(Player& player)
	{
		theFont = asset.LoadFont();

		inventoryText.setFont(theFont);
		inventoryText.setCharacterSize(30);
		inventoryText.setFillColor(sf::Color::Black);
		inventoryText.setString("Inventory");

		itemText.setFont(theFont);
		itemText.setCharacterSize(30);
		itemText.setFillColor(sf::Color::Black);
		itemText.setString("Items");

		backButtonTexture.loadFromFile("Assets/exitButton.png");
		backButtonSprite.setTexture(backButtonTexture);
		backButtonSprite.setScale(3, 3);

		inventoryBackButtonSprite.setTexture(backButtonTexture);
		inventoryBackButtonSprite.setScale(3, 3);

		backpackBackButtonSprite.setTexture(backButtonTexture);
		backpackBackButtonSprite.setScale(3, 3);

		inventoryButton = new Button(inventoryText);
		itemButton = new Button(itemText);
		backButton = new Button(backButtonSprite);
		inventroyBackButton = new Button(inventoryBackButtonSprite);
		backpackBackButton = new Button(backpackBackButtonSprite);

		guiTexture.loadFromFile("Assets/GUI.png");
		guiSprite.setTexture(guiTexture);
		guiSprite.setScale(3, 3);

		inventroyTexture.loadFromFile("Assets/monsterMenu.png");
		inventroySprite.setTexture(inventroyTexture);
		inventroySprite.setScale(3, 3);

		backpackTexture.loadFromFile("Assets/backpackGUI.png");
		backpackSprite.setTexture(backpackTexture);
		backpackSprite.setScale(2.5, 2.5);



	}

	void Update(Player& player)
	{
		inventoryText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(75, 50));
		inventoryBackButtonSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(190, -95));
		inventroySprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-200, -100));
		player.playerMonster.basicSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-200, -100));

		itemText.setPosition(player.basicSprite.getPosition() + sf::Vector2f(75, 170));
		backpackBackButtonSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(230, -100));
		backpackSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(-300, -100));

		guiSprite.setPosition(player.basicSprite.getPosition());
		backButtonSprite.setPosition(player.basicSprite.getPosition() + sf::Vector2f(385, 0));

	}

	void MenuEventUpdate(sf::Vector2f mousePosition)
	{
		inventoryButton->isPressed = inventoryButton->CanClick(mousePosition);
		itemButton->isPressed = itemButton->CanClick(mousePosition);
		backButton->isPressed = backButton->CanClickSprite(mousePosition);
	}

	void MenuUpdate(sf::Vector2f mousePosition)
	{
		inventoryButton->CheckCollision(mousePosition);

		itemButton->CheckCollision(mousePosition);

		backButton->CheckSpriteCollision(mousePosition);

	}

	void DrawableMenu(sf::RenderWindow& window)
	{
		window.draw(guiSprite);
		window.draw(inventoryText);
		window.draw(itemText);
		window.draw(backButtonSprite);

	}
	//------------------------------------------------------------------------
	void PlayerMonster(Player& player, sf::RenderWindow& window)
	{
		window.draw(player.playerMonster.basicSprite);
	}

	void InventoryEventUpdate(sf::Vector2f mousePosition)
	{
		inventroyBackButton->isPressed = inventroyBackButton->CanClickSprite(mousePosition);
	}

	void InventoryUpdate(sf::Vector2f mousePosition)
	{

		inventroyBackButton->CheckSpriteCollision(mousePosition);

	}

	void DrawableInventory(sf::RenderWindow& window)
	{
		window.draw(inventroySprite);
		window.draw(inventoryBackButtonSprite);
	}
	//---------------------------------------------------------
	void BackpackEventUpdate(sf::Vector2f mousePosition)
	{
		backpackBackButton->isPressed = backpackBackButton->CanClickSprite(mousePosition);
	}

	void BackpackUpdate(sf::Vector2f mousePosition)
	{
		backpackBackButton->CheckSpriteCollision(mousePosition);

	}

	void DrawableBackpack(sf::RenderWindow& window)
	{
		window.draw(backpackSprite);
		window.draw(backpackBackButtonSprite);
	}

private:


	sf::Texture inventroyTexture;
	sf::Sprite inventroySprite;

	sf::Texture backpackTexture;
	sf::Sprite backpackSprite;

	sf::Texture guiTexture;
	sf::Sprite guiSprite;

	sf::Texture backButtonTexture;
	sf::Sprite backButtonSprite;
	sf::Sprite inventoryBackButtonSprite;
	sf::Sprite backpackBackButtonSprite;

	sf::Font theFont;
	sf::Text inventoryText;
	sf::Text itemText;

	LoadAssets asset;
public:

	Button* inventoryButton = nullptr;
	Button* itemButton = nullptr;
	Button* backButton = nullptr;
	Button* inventroyBackButton = nullptr;
	Button* backpackBackButton = nullptr;

};