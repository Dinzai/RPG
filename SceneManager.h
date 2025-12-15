#include <iostream>

class States 
{

	int CheckWindowState()
	{
		if (isDrawing)
		{
			return Draw;
		}
		else if (!isDrawing)
		{
			return Clear;
		}
	}

public:

	int IncrimentGameState() 
	{
		currentGameState++;
		nextGameState = currentGameState;


		return nextGameState;
	}

	int DecrementGameState()
	{
		currentGameState--;
		nextGameState = currentGameState;


		return nextGameState;
	}

	void DebugWindowState() 
	{
		windowState = CheckWindowState();

		if(windowState == Draw)
		{

			std::cout << " is drawing state: "  << currentGameState << ".";

		}
		else if (windowState == Clear)
		{
			std::cout << " not drawing state: " << ".";
		}

	}

	enum WindowState 
	{
		Clear,
		Draw
	};

	enum GameState 
	{
		TitleScreen = 2,
		MainScene,
		Menu,
		InventoryScene,
		BackpackScene, 
		BattleScene

	};

private:
	int windowState = 0;	
	int nextGameState = 0;

public:
	int currentGameState = TitleScreen;
	bool isDrawing = false;

};