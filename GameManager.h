#pragma once
#include "Entity.h"


struct TitleScreen
{
	void Init()
	{
		theFont = asset.LoadFont();
		text.setFont(theFont);
		text.setString("Test");
		text.setCharacterSize(50);
		text.setPosition(sf::Vector2f(100, 100));
		text.setFillColor(sf::Color::Black);
		button = new Button(text);

	}

	void Update(sf::Vector2f mousePos)
	{
		button->CheckCollision(mousePos);

	}

	void FixedUpdate(sf::Vector2f mousePos)
	{
		button->isPressed = button->CanClick(mousePos);

	}

	void Drawable(sf::RenderWindow& window)
	{

		window.draw(text);
	}
public:

	Button* button;

private:


	LoadAssets asset;

	sf::Font theFont;
	sf::Text text;
};

struct GameAreas
{

	void Preload()
	{
		//room 1
		roomOne = new Entity("Assets/room.png", sf::Vector2f(0, 0));
		wallTop = new Entity("Assets/roomCollideableOne.png", sf::Vector2f(64, 0));
		wallLeft = new Entity("Assets/roomWall.png", sf::Vector2f(0, 192));
		wallRight = new Entity("Assets/roomWall.png", sf::Vector2f(584, 192));
		wallBottom = new Entity("Assets/roomWallBottom.png", sf::Vector2f(60, 584));
		collideableTable = new Entity("Assets/roomCollideableTwo.png", sf::Vector2f(260, 310));
		exit = new Entity("Assets/exit.png", sf::Vector2f(260, 560));
		npc = new Entity("Assets/npc1.png", sf::Vector2f(500, 500));

		//outside
		outside = new Entity("Assets/ground.png", sf::Vector2f(0, 0));
		building = new Entity("Assets/House1.png", sf::Vector2f(40, 140));
		door = new Entity("Assets/door.png", sf::Vector2f(148, 340));
		buildingTwo = new Entity("Assets/House.png", sf::Vector2f(500, 240));
		npc2 = new Entity("Assets/npc2.png", sf::Vector2f(250, 500));
		npc3 = new Entity("Assets/npc3.png", sf::Vector2f(400, 500));

	}

	void Init()
	{
		//room 1
		roomOne->Init();
		wallTop->Init();
		wallLeft->Init();
		wallRight->Init();
		wallBottom->Init();
		collideableTable->Init();
		exit->Init();
		npc->Init();

		//outside
		outside->Init();
		building->Init();
		door->Init();
		buildingTwo->Init();
		npc2->Init();
		npc3->Init();

	}

	void CheckCollisions(Player* player, sf::Vector2f& playerOffset)
	{
		if (isOutside && !isInRoom)
		{
			building->collided = building->ComplexCollision(player->basicSprite, playerOffset);
			if (building->collided)
			{
				player->collided = player->ComplexCollision(building->basicSprite, playerOffset);
			}

			buildingTwo->collided = buildingTwo->ComplexCollision(player->basicSprite, playerOffset);
			if (buildingTwo->collided)
			{
				player->collided = player->ComplexCollision(buildingTwo->basicSprite, playerOffset);
			}


			npc2->collided = npc2->ComplexCollision(player->basicSprite, playerOffset);
			if (npc2->collided)
			{
				player->collided = player->ComplexCollision(npc2->basicSprite, playerOffset);
			}

			npc3->collided = npc3->ComplexCollision(player->basicSprite, playerOffset);
			if (npc3->collided)
			{
				player->collided = player->ComplexCollision(npc3->basicSprite, playerOffset);
			}


			door->collided = door->ComplexCollision(player->basicSprite, playerOffset);
			if (door->collided)
			{

				isInRoom = true;
				isOutside = false;
				player->basicSprite.setPosition(sf::Vector2f(255, 460));

			}


		}

		if (isInRoom && !isOutside)
		{
			npc->collided = npc->ComplexCollision(player->basicSprite, playerOffset);
			if (npc->collided)
			{
				player->collided = player->ComplexCollision(npc->basicSprite, playerOffset);
			}

			wallTop->collided = wallTop->ComplexCollision(player->basicSprite, playerOffset);
			if (wallTop->collided)
			{
				player->collided = player->ComplexCollision(wallTop->basicSprite, playerOffset);
			}

			wallLeft->collided = wallLeft->ComplexCollision(player->basicSprite, playerOffset);
			if (wallLeft->collided)
			{
				player->collided = player->ComplexCollision(wallLeft->basicSprite, playerOffset);
			}

			wallRight->collided = wallRight->ComplexCollision(player->basicSprite, playerOffset);
			if (wallRight->collided)
			{
				player->collided = player->ComplexCollision(wallRight->basicSprite, playerOffset);
			}

			wallBottom->collided = wallBottom->ComplexCollision(player->basicSprite, playerOffset);
			if (wallBottom->collided)
			{
				player->collided = player->ComplexCollision(wallBottom->basicSprite, playerOffset);
			}

			collideableTable->collided = collideableTable->ComplexCollision(player->basicSprite, playerOffset);
			if (collideableTable->collided)
			{
				player->collided = player->ComplexCollision(collideableTable->basicSprite, playerOffset);
			}

			exit->collided = exit->ComplexCollision(player->basicSprite, playerOffset);
			if (exit->collided)
			{
				isOutside = true;
				isInRoom = false;
				player->basicSprite.setPosition(sf::Vector2f(150, 410));

			}


		}



	}

	void Drawable(sf::RenderWindow& window)
	{
		if (isInRoom)
		{
			roomOne->Drawable(window);
			wallTop->Drawable(window);
			wallLeft->Drawable(window);
			wallRight->Drawable(window);
			wallBottom->Drawable(window);
			collideableTable->Drawable(window);
			exit->Drawable(window);
			npc->Drawable(window);
		}
		if (isOutside)
		{
			outside->Drawable(window);
			building->Drawable(window);
			door->Drawable(window);
			buildingTwo->Drawable(window);
			npc2->Drawable(window);
			npc3->Drawable(window);
		}
	}
	//room1
	Entity* npc;
	Entity* roomOne;
	Entity* collideableTable;
	Entity* wallTop;
	Entity* wallLeft;
	Entity* wallRight;
	Entity* wallBottom;
	Entity* exit;
	bool isInRoom = true;

	//outside
	Entity* outside;
	Entity* building;
	Entity* door;
	Entity* buildingTwo;
	Entity* npc2;
	Entity* npc3;

	bool isOutside = false;

};

struct Game
{

	void Preload()
	{
		areas.Preload();
		player = new Player("Assets/player.png", sf::Vector2f(400, 200));

		player->netCard = new Item("Assets/empyCardItem.png", sf::Vector2f(0, 0));
		tree = new MonsterTrees("Assets/tree.png", sf::Vector2f(520, 900));

		npcDialougSystem = new DialougSystem(areas.npc->basicSprite);
		npcDialougSystem2 = new DialougSystem(areas.npc2->basicSprite);
		npcDialougSystem3 = new DialougSystem(areas.npc3->basicSprite);

		asset.LoadDialoug();
	}

	void Init()
	{
		Preload();

		areas.Init();

		player->Init();
		tree->Init();

		listOfMonsters.Init();

		player->playerMonster = *listOfMonsters.basicCorruptionMonster;
		player->playerMonster.attack.Init();
		player->playerMonster.isPlayers = true;

		monster2 = listOfMonsters.basicCorruptionMonster;
		monster2->isPlayers = false;

		words = &asset.allWords[0];
		words2 = &asset.allWords[1];
		words3 = &asset.allWords[2];

		words4 = &asset.allWords[3];

		words5 = &asset.allWords[4];
		words6 = &asset.allWords[5];
		words7 = &asset.allWords[6];
		words8 = &asset.allWords[7];

	}

	void CheckCollisions(sf::Time deltaTime)
	{
		sf::Vector2f playerOffset = player->CalculateOffset(deltaTime);

		areas.CheckCollisions(player, playerOffset);

	}

	void Update(sf::Vector2f& mousePos)
	{
		timeDuration = mainClock.getElapsedTime();

		CheckCollisions(timeDuration);

		if (areas.isInRoom)
		{
			npcDialougSystem->CheckSpriteCollision(mousePos);
		}

		if (areas.isOutside)
		{
			npcDialougSystem2->CheckSpriteCollision(mousePos);
			npcDialougSystem3->CheckSpriteCollision(mousePos);
		}

		if (!player->collided)
		{
			player->Update(timeDuration);
			player->sound.PlaySound();
		}

		mainClock.restart().asSeconds();
	}

	void LateUpdate(sf::Vector2f& mousePos)
	{

		tree->FixedUpdate(mousePos);

		//npc1
		//------------------------------------------------------------------
		npcDialougSystem->CanClickSprite(mousePos);

		if (npcDialougSystem->conversationState == npcDialougSystem->Start)
		{
			npcDialougSystem->setDialoug(*words);
		}
		if (npcDialougSystem->conversationState == npcDialougSystem->Middle)
		{
			npcDialougSystem->setDialoug(*words2);
		}
		if (npcDialougSystem->conversationState == npcDialougSystem->End)
		{
			npcDialougSystem->setDialoug(*words3);
		}
		if (npcDialougSystem->conversationState == npcDialougSystem->Close)
		{
			npcDialougSystem->Reset();
		}

		//npc2
		//--------------------------------------------------------------------

		npcDialougSystem2->CanClickSprite(mousePos);
		if (npcDialougSystem2->conversationState == npcDialougSystem2->Start)
		{
			npcDialougSystem2->setDialoug(*words4);
		}
		if (npcDialougSystem2->conversationState == npcDialougSystem2->Middle)
		{
			npcDialougSystem2->Reset();
		}

		//npc3
		//--------------------------------------------------------------------
		npcDialougSystem3->CanClickSprite(mousePos);
		if (!hasGivenItem) 
		{
			if (npcDialougSystem3->conversationState == npcDialougSystem3->Start)
			{
				npcDialougSystem3->setDialoug(*words5);
			}
			if (npcDialougSystem3->conversationState == npcDialougSystem3->Middle)
			{
				npcDialougSystem3->setDialoug(*words6);
			}
			if (npcDialougSystem3->conversationState == npcDialougSystem3->End)
			{
				npcDialougSystem3->setDialoug(*words7);
			}
			if (npcDialougSystem3->conversationState == npcDialougSystem3->Close)
			{
				npcDialougSystem3->Reset();			
				player->netCard->hasItem = true;
				hasGivenItem = true;
				player->netCard->isAwarded = true;
				player->netCard->SetImageButton(sf::Vector2f(player->basicSprite.getPosition()));
			}
			

		}
		else if (hasGivenItem) 
		{
			if (npcDialougSystem3->conversationState == npcDialougSystem3->Start)
			{
				npcDialougSystem3->setDialoug(*words8);
			}

			if (npcDialougSystem3->conversationState == npcDialougSystem3->Close)
			{
				npcDialougSystem3->Reset();
			}

		}
		

	}

	void FixedUpdate()
	{
		if (!player->netCard->isAwarded) 
		{
			player->KeyPress();
		}

		
	}

	void Drawable(sf::RenderWindow& window)
	{
		player->camera.Update(window, player->basicSprite);

		areas.Drawable(window);
		player->Drawable(window);
		
		if (areas.isInRoom)
		{
			npcDialougSystem->Drawable(window);
		}

		if (areas.isOutside)
		{
			npcDialougSystem2->Drawable(window);
			npcDialougSystem3->Drawable(window);
			tree->Drawable(window);
		}

		player->netCard->AwardItem(window);

	}

	void BattleUpdate()
	{
		player->playerMonster.Update(timeDuration);
		monster2->Update(timeDuration);
	}

	void BattleDrawable(sf::RenderWindow& window)
	{
		player->playerMonster.DrawableHealth(player->basicSprite.getPosition() + sf::Vector2f(435, 388), window);
		player->playerMonster.Drawable(window);

		monster2->DrawableHealth(player->basicSprite.getPosition() + sf::Vector2f(146, 186), window);
		monster2->Drawable(window);
	}

	void BackpackDrawable(sf::RenderWindow& window) 
	{
		player->netCard->Init();
		player->netCard->SetPosition(player->basicSprite.getPosition() + sf::Vector2f(10, -45));
		player->netCard->SetText(player->basicSprite.getPosition() + sf::Vector2f(-245, -80), "NetCard");
		player->netCard->AwardItem(window);
	}

	GameAreas areas;

	MonsterTrees* tree;

	Player* player;
	Monster* monster2;
	AllMonsters listOfMonsters;

	DialougSystem* npcDialougSystem;
	DialougSystem* npcDialougSystem2;
	DialougSystem* npcDialougSystem3;

	LoadAssets asset;

	std::string* words;
	std::string* words2;
	std::string* words3;

	std::string* words4;

	std::string* words5;
	std::string* words6;
	std::string* words7;

	std::string* words8;

	sf::Clock mainClock;
	sf::Time timeDuration;

	bool hasGivenItem = false;

};

struct TheScene
{

	void Scene()
	{
		sf::RenderWindow window(sf::VideoMode(800, 600), "");//, sf::Style::Fullscreen);

		state.isDrawing = true;
		state.DebugWindowState();

		title.Init();
		game.Init();
		battleZone.Init();
		gui.Init(*game.player);

		while (window.isOpen())
		{

			sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

			if (state.currentGameState == state.TitleScreen)
			{
				title.Update(mousePos);
			}

			if (state.currentGameState == state.MainScene)
			{
				if (!game.player->netCard->isAwarded) 
				{
					gui.Update(*game.player);
					game.Update(mousePos);
					game.tree->LateUpdate(mousePos, state);
				}
				if (game.player->netCard->isAwarded) 
				{
					game.player->netCard->LateAwardUpdate(mousePos);
				}
				
			}

			if (state.currentGameState == state.Menu)
			{
				gui.MenuUpdate(mousePos);
			}

			if (state.currentGameState == state.InventoryScene)
			{
				gui.InventoryUpdate(mousePos);
			}

			if (state.currentGameState == state.BackpackScene)
			{
				gui.BackpackUpdate(mousePos);				
				game.player->netCard->LateUpdate(mousePos);
			}

			if (state.currentGameState == state.BattleScene)
			{
				battleZone.Update(mousePos, *game.player, *game.monster2);
				game.BattleUpdate();
				game.player->playerMonster.attack.LateUpdate(mousePos);
			}

			sf::Event event;
			while (window.pollEvent(event))
			{

				if (event.type == sf::Event::Closed)
				{
					window.close();
				}
				if (event.type == sf::Event::MouseButtonPressed)
				{
					if (state.currentGameState == state.MainScene)
					{
						if (!game.player->netCard->isAwarded)
						{
							game.LateUpdate(mousePos);
							
						}

						if (game.player->netCard->isAwarded)
						{
							game.player->netCard->FixedAwardUpdate(mousePos);
							if (game.player->netCard->imageButton->isPressed) 
							{
								game.player->netCard->isAwarded = false;
								game.player->netCard->imageButton->isPressed = false;
							}
						}

					}

					title.FixedUpdate(mousePos);

					if (title.button->isPressed == true)
					{
						state.IncrimentGameState();
						state.DebugWindowState();
					}

					if (state.currentGameState == state.Menu)
					{
						gui.MenuEventUpdate(mousePos);

						if (gui.inventoryButton->isPressed == true)
						{
							state.IncrimentGameState();
							state.DebugWindowState();
							gui.inventoryButton->isPressed = false;
						}


						if (gui.itemButton->isPressed == true)
						{
							state.IncrimentGameState();
							state.IncrimentGameState();
							state.DebugWindowState();
							gui.itemButton->isPressed = false;
						}

						if (gui.backButton->isPressed == true)
						{
							state.DecrementGameState();
							state.DebugWindowState();
							gui.backButton->isPressed = false;
						}

					}

					if (state.currentGameState == state.InventoryScene)
					{
						gui.InventoryEventUpdate(mousePos);

						if (gui.inventroyBackButton->isPressed == true)
						{
							state.DecrementGameState();
							state.DecrementGameState();
							state.DebugWindowState();
						}

					}

					if (state.currentGameState == state.BackpackScene)
					{
						gui.BackpackEventUpdate(mousePos);
						if (game.player->netCard->hasItem)
						{
							game.player->netCard->FixedUpdate(mousePos);
						}
						
						if (gui.backpackBackButton->isPressed == true)
						{
							state.DecrementGameState();
							state.DecrementGameState();
							state.DecrementGameState();
							state.DebugWindowState();
						}

					}

					if (state.currentGameState == state.BattleScene)
					{
						battleZone.FixedUpdate(mousePos);

						if (battleZone.attackOptionButton->isPressed)
						{
							battleZone.isAttackOption = true;
							game.player->playerMonster.attack.isAttackActive = true;
						}
						if (battleZone.isPlayersTurn)
						{
							if (battleZone.isAttackOption == true)
							{
								if (game.player->playerMonster.attack.isAttackActive = true)
								{
									game.player->playerMonster.attack.FixedUpdate(mousePos);
									if (game.player->playerMonster.attack.attackButton->isPressed)
									{
										battleZone.CalculateDamage(game.player->playerMonster, *game.monster2);
										if (game.monster2->stats.health <= 0)
										{
											state.DecrementGameState();
											state.DecrementGameState();
											state.DecrementGameState();
											state.DecrementGameState();
											state.DebugWindowState();
										}
										game.player->playerMonster.attack.isAttackActive = false;
										battleZone.isAttackOption = false;
										battleZone.isPlayersTurn = false;
									}

								}

							}

						}
						else
						{
							battleZone.CalculateDamage(*game.monster2, game.player->playerMonster);
							battleZone.isPlayersTurn = true;
							battleZone.isAttackOption = false;
						}
					}

				}
				if (event.type == sf::Event::KeyPressed)
				{
					if (state.currentGameState == state.MainScene)
					{
						game.FixedUpdate();
						if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
						{
							state.IncrimentGameState();
							state.DebugWindowState();
						}
					}
				}
				if (event.type == sf::Event::KeyReleased)
				{
					if (state.currentGameState == state.MainScene)
					{
						game.FixedUpdate();
					}
				}

			}
			if (state.isDrawing == true)
			{
				clearClock.restart();

				if (state.currentGameState == state.TitleScreen)
				{
					window.clear(sf::Color::Red);
					title.Drawable(window);
					window.display();
				}

				if (state.currentGameState == state.MainScene)
				{
					window.clear();
					game.Drawable(window);
					window.display();
				}

				if (state.currentGameState == state.Menu)
				{
					gui.DrawableMenu(window);
					window.display();
				}

				if (state.currentGameState == state.InventoryScene)
				{
					window.clear(sf::Color::Cyan);
					gui.DrawableInventory(window);
					gui.PlayerMonster(*game.player, window);
					window.display();

				}

				if (state.currentGameState == state.BackpackScene)
				{
					window.clear(sf::Color::Cyan);
					gui.DrawableBackpack(window);
					game.BackpackDrawable(window);												
					window.display();

				}

				if (state.currentGameState == state.BattleScene)
				{
					window.clear(sf::Color::White);
					battleZone.Drawable(window, *game.player);
					game.BattleDrawable(window);
					window.display();
				}

			}
			//clear
			if (state.isDrawing == false)
			{
				if (clearClock.getElapsedTime().asSeconds() > clearTimer)
				{
					state.isDrawing = true;
				}

				window.clear();

				window.display();
			}

		}

	}

private:

	TitleScreen title;
	Game game;
	BattleZone battleZone;
	GUI gui;
	States state;

	int clearTimer = 0.5f;
	sf::Clock clearClock;


};
