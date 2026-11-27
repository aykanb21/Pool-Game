#pragma once
#include"../Core/PhysicsSystem.h"
#include"../Core/Logger.h"
#include"../Core/FontManager.h"
#include"../Core/LightingManager.h"
#include"../Core/TextureHandler.h"
#include"Background.h"
#include"Ball.h"
#include"Table.h"
#include"Cue.h"
#include"ScoreBoard.h"
#include"ContactGuide.h"
#include<SDL3/SDL.h>
#include<SDL3_image/SDL_image.h>
#include<SDL3_ttf/SDL_ttf.h>
#include<string>
#include<iostream>
#include<math.h>
#include<cstdlib>
#include<ctime>

class PoolGame{
public:
	PoolGame();
	~PoolGame();
	bool Init(const std::string& window_title, int w, int h);
	void ShutDown();
	void Run();

private:
	void ProcessInput();
	void Update(float dt);
	void Render();
	void EndGame();
	void ProcessContacts();
	int GetRandomBall(int suit); //Returns a random ball in given suit (1 for solid, 2 for striped)

private:
	void SwitchTurn();
	int CheckBallSuit(int ball_number);
	float GetPocketedBallDisplayX(int player);
	void RestartGame();
	void RackPlayBalls(bool isFirstRacking);

private:
	SDL_Window* m_Window = nullptr;
	SDL_Renderer* m_Renderer = nullptr;
	bool m_isFullScreen = false;

	int m_WindowWidth = 800;
	int m_WindowHeight = 600;

	//Physics
	PhysicsSystem m_Physics;
	const b2Vec2 m_Stationary = { 0.0f,0.0f };

	//Texture Handler
	TextureHandler m_TextureHandler;

	//Lighting
	LightingManager m_LightingManager;

	//Background
	Background m_Background;

	// Font/Text manager
	FontManager m_FontManager;
	TextHandler m_TextHandler;

	//UI
		//Scoreboards
	ScoreBoard m_Scoreboard_p1;
	ScoreBoard m_Scoreboard_p2;
		//Cue ball guides
	ContactGuide m_ContactGuide;

	//Balls
	char m_PlayBallsInitPosMapper[15] = { 'o','o','t','t','e','o','o','t','o','t','t','o','t','t','o' };
	bool m_isPlayBallInitialized[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
	float m_BallRadius = 10.f;
	Ball m_CueBall;
	Ball m_PlayBalls[15]; //0-6 solid, 8-15 striped, 7 eight ball
	float m_PlayBallsInitPosX[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
	float m_PlayBallsInitPosY[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
	float m_PocketedBallDstPosX[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };

	float m_PocketedBallDstP1[7] = { 0.f,0.f,0.f,0.f,0.f,0.f,0.f };
	float m_PocketedBallDstP2[7] = { 0.f,0.f,0.f,0.f,0.f,0.f,0.f };
	bool m_isPocketedBallDisplayP1Filled[7] = { 0,0,0,0,0,0,0 };
	bool m_isPocketedBallDisplayP2Filled[7] = { 0,0,0,0,0,0,0 };
	int m_PocketedBallsInOrder[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
	float m_PocketedBallDstPosY = 114.f;

	//Table
	Table m_Table;
	b2Vec2 m_TableCenter{ 0,0 };

	//Cue
	Cue m_Cue;

	//Logger
	Logger m_Logger;

	//Game states
	bool m_isPlayMode = false;
	bool m_isTestMode = true;

	int m_PlayerTurn = 1;
	bool m_isOpening = false;
	bool m_isRunning = true;
	bool m_isCuePulled = false;
	bool m_isCueReleased = false;
	bool m_isBallsMoving = false;
	bool m_isFoul = false;
	bool m_isCueBallAtHand = false;
	bool m_isGameEnded = false;
	bool m_isShotResolved = true;
	bool m_isSuitsAssigned = false;
	bool m_isFirstContact = false;

	//Ball states
	bool m_isCueBallIn = false;
	bool m_isPlayBallIn[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }; //Specifies which balls are pocketed
	int m_StoppedBalls = 0; //Number of balls that stopped moving

	//Scores
	int m_PlayerOneScore = 0;
	int m_PlayerTwoScore = 0;

	//Measurement variables
	int m_PocketedBalls = 0; //Total number of balls that are pocketed
	int m_PocketedBallsBeforeShot = 0;
	int m_BallInPocketNumber[15] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };
	int m_PlayerOneSuit = 0; //1 for solids 2 for stripes 0 for undefined
	int m_PlayerTwoSuit = 0;
	float m_BallDistanceToPocket = 0.f; //Variable to track the distance between the center of the ball and the center of the pocket
	int m_GameTurn = 0; //Records how many turns are played
	int m_LastPocketedBall = 0; //Records the ball that is pocketed last
	Ball* m_FirstBallHit = nullptr;
	int m_BallsPocketedInOpening = 0; //Records how many balls are pocketed in the opening round
	int m_PlayerPocketed = 0; //Records who pocketed the last ball
	bool m_RailContact = false; //Flag for ball-rail contact detection
};

