#include"PoolGame.h"

constexpr int TARGET_FPS = 120;
constexpr int FRAME_DELAY = 1000 / TARGET_FPS;
constexpr float PI = 3.1416;
constexpr float RAD_TO_DEG = 180.f / PI;

PoolGame::PoolGame() {};
PoolGame::~PoolGame() { ShutDown(); };

bool PoolGame::Init(const std::string& window_title, int w, int h)
{
	//Initialize Physics
	m_Physics.Init(0.f,0.f);

	//Initialize Logger
	m_Logger.Init(false, true, false);

	//Initialize SDL
	if (!SDL_Init(SDL_INIT_VIDEO)) { std::cerr << "SDL Failed to init." << SDL_GetError() << std::endl; return false; }

	//Initialize TTF
	m_FontManager.Init();

	//Initialize Window
	m_Window = SDL_CreateWindow(window_title.c_str(), w, h, NULL);
	m_WindowWidth = w;
	m_WindowHeight = h;
	if (!m_Window) { std::cerr << "SDL Window failed to init. " << SDL_GetError() << std::endl; return false; }

	//Initialize Renderer
	m_Renderer = SDL_CreateRenderer(m_Window, NULL);
	if (!m_Renderer) { std::cerr << "SDL Renderer failed to init. " << SDL_GetError() << std::endl; return false; }
	SDL_SetRenderLogicalPresentation(m_Renderer, 1280, 720, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	//Initialize Background
	m_Background.Init(*m_Renderer, m_TextureHandler, 1280, 720);

	//Initialize Lighting
	m_LightingManager.Init(*m_Renderer, m_TextureHandler, 300.f, 193.f, 680.f, 377.f, 1280.f,720.f);

	//Initialize Table
	m_Table.Init(m_Physics, *m_Renderer, m_TextureHandler, 300.f, 200.f, 680.f, 377.f);
	m_TableCenter = m_Table.GetTableCenter();

	//Initialize Balls

		//Initialize cue ball
	m_CueBall.Init(m_Physics, *m_Renderer, m_TextureHandler, 0, 434.f, 388.f, m_BallRadius, true);

		//Initialize play balls in respect to their racking positions
	int row_num = 1;
	int ball_num = 0;
	int ball_it = 0;
	float px = 800.f - 2 * m_BallRadius;
	float py = 388.f + m_BallRadius;
	while (row_num < 6)
	{
		py = 388.f + m_BallRadius;
		py -= m_BallRadius * row_num;
		px += 2 * m_BallRadius - 2.f;
		for (int i = 0; i < row_num; i++)
		{
			if (m_PlayBallsInitPosMapper[ball_it] == 'o')
			{
				do
				{
					ball_num = GetRandomBall(1);
				}
				while (ball_num == -1);
				m_isPlayBallInitialized[ball_num] = true;
			}
			else if (m_PlayBallsInitPosMapper[ball_it] == 't')
			{
				do
				{
					ball_num = GetRandomBall(2);
				} 
				while (ball_num == -1);
				m_isPlayBallInitialized[ball_num] = true;
			}
			else if (m_PlayBallsInitPosMapper[ball_it] == 'e')
			{
				ball_num = 7;
				m_isPlayBallInitialized[7] = true;
			}
			m_PlayBalls[ball_num].Init(m_Physics, *m_Renderer, m_TextureHandler, ball_num + 1, px, py, m_BallRadius, false);
			py += 2 * m_BallRadius;
			ball_it++;
		}
		row_num++;
	}


	//Initialize Cue ball guides
	m_ContactGuide.Init(*m_Renderer, m_TextureHandler, 50.f, 50.f);

	//Initialize Font manager
	if (!m_FontManager.Init())
	{
		std::cerr << "Font manager failed to initialize. " << SDL_GetError() << std::endl;
	}

	//Initialize Text Handler
	m_TextHandler.Init(m_FontManager);

	//Initialize Scoreboards
	m_Scoreboard_p1.Init(*m_Renderer, m_TextHandler, m_TextureHandler, 265.f, 50.f, 350.f, 100.f, 1);
	m_Scoreboard_p2.Init(*m_Renderer, m_TextHandler, m_TextureHandler, 668.f, 50.f, 350.f, 100.f, 2);
	

	//Pocketed ball display position setup
	float start_pos = 400.f;
	float start_pos_p1 = 350.f;
	float start_pos_p2 = 700.f;
	/*for (int i = 0; i < 15; i++)
	{
		m_PocketedBallDstPosX[i] = start_pos + i * 25.f;
	}*/
	for (int i = 0; i < 7; i++)
	{
		m_PocketedBallDstP1[i] = start_pos_p1 + i * 25.f;
		m_PocketedBallDstP2[i] = start_pos_p2 + i * 25.f;
	}

	//Initialize Cue
	m_Cue.Init(*m_Renderer, m_TextureHandler, 434.f, 388.f);

	return true;
}

void PoolGame::Run()
{
	Uint64 now = SDL_GetPerformanceCounter();
	Uint64 freq = SDL_GetPerformanceFrequency();
	Uint32 fpsTimer = SDL_GetTicks();
	int frameCnt = 0;

	while (m_isRunning)
	{
		Uint64 newNow = SDL_GetPerformanceCounter();
		float dt = static_cast<float> (newNow - now) / freq;
		now = newNow;
		frameCnt++;
		Uint32 frameStart = SDL_GetTicks();

		ProcessInput();
		Update(dt);
		Render();

		//Delay until 60fps
		Uint32 elapsed = SDL_GetTicks() - frameStart;
		if (m_isGameEnded) EndGame();
		if (elapsed < FRAME_DELAY)
			SDL_Delay(FRAME_DELAY - elapsed);
	}
}

void PoolGame::ProcessInput()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case SDL_EVENT_QUIT:
			m_Logger.LogEvent_Simple("Program ended.");
			m_isRunning = false;
			break;

		case SDL_EVENT_MOUSE_MOTION:
		{
			//SDL_HideCursor();
			float mouseX = event.motion.x;
			float mouseY = event.motion.y;
			SDL_RenderCoordinatesFromWindow(m_Renderer, mouseX, mouseY, &mouseX, &mouseY);
			if (!m_isFoul || !m_isCueBallAtHand)
			{
				if (mouseX < m_Cue.GetCenterPos().x && mouseY < m_Cue.GetCenterPos().y)
				{
					m_Cue.SetAngle(static_cast<double>(
						90 - RAD_TO_DEG * atan((m_Cue.GetCenterPos().x - mouseX) / (m_Cue.GetCenterPos().y - mouseY)
						)));
				}
				else if (mouseX > m_Cue.GetCenterPos().x && mouseY < m_Cue.GetCenterPos().y)
				{
					m_Cue.SetAngle(static_cast<double>(
						180 - RAD_TO_DEG * atan((m_Cue.GetCenterPos().y - mouseY) / (mouseX - m_Cue.GetCenterPos().x)
						)));
					//std::cout << "Cue angle: " << m_Cue.GetAngle() << std::endl;
				}
				else if (mouseX > m_Cue.GetCenterPos().x && mouseY > m_Cue.GetCenterPos().y)
				{
					m_Cue.SetAngle(static_cast<double>(
						270 - RAD_TO_DEG * atan((mouseX - m_Cue.GetCenterPos().x) / (mouseY - m_Cue.GetCenterPos().y)
						)));
					//std::cout << "Cue angle: " << m_Cue.GetAngle() << std::endl;
				}
				else if (mouseX < m_Cue.GetCenterPos().x && mouseY > m_Cue.GetCenterPos().y)
				{
					m_Cue.SetAngle(static_cast<double>(
						360 - RAD_TO_DEG * atan((mouseY - m_Cue.GetCenterPos().y) / (m_Cue.GetCenterPos().x - mouseX)
						)));
					//std::cout << "Cue angle: " << m_Cue.GetAngle() << std::endl;
				}
			}
			if (m_isFoul)
			{
				m_isFoul = false;
				m_isCueBallAtHand = true;
				//m_CueBall.SetDst(mouseX - m_CueBall.GetDstVal().w / 2, mouseY - m_CueBall.GetDstVal().h / 2);
			}
			if (m_isCueBallAtHand)
			{

				//Set cue ball texture position to the mouse position
				m_CueBall.SetDst(mouseX - m_CueBall.GetDstVal().w / 2, mouseY - m_CueBall.GetDstVal().h / 2);
				//Keep the cue ball within table borders
				if (mouseX + m_CueBall.GetDstVal().w / 2 > 945.f) m_CueBall.SetPosX(945.f - m_CueBall.GetDstVal().w);
				if (mouseX - m_CueBall.GetDstVal().w / 2 < 337.f) m_CueBall.SetPosX(337.f);
				if (mouseY - m_CueBall.GetDstVal().h / 2 < 237.f) m_CueBall.SetPosY(237.f);
				if (mouseY + m_CueBall.GetDstVal().h / 2 > 540.f) m_CueBall.SetPosY(540.f - m_CueBall.GetDstVal().h);
			}

			break;
		}
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		{
			//std::cout << "Event logger: Mouse button down at: x= " << mouseX << " y= " << mouseY << " Clicked button code: " << (int)event.button.button << std::endl;
			//std::cout << "Measurement logger: Cue pulled at an angle of: " << m_Cue.GetAngle() << " degrees" << std::endl;
			float mouseX = event.button.x;
			float mouseY = event.button.y;
			SDL_RenderCoordinatesFromWindow(m_Renderer, mouseX, mouseY, &mouseX, &mouseY);
			if ((int)event.button.button == 1 && !m_isBallsMoving)
			{
				if (mouseX > m_ContactGuide.GetDstBackground().x && mouseX < m_ContactGuide.GetDstBackground().x + m_ContactGuide.GetDstBackground().w
					&& mouseY > m_ContactGuide.GetDstBackground().y && mouseY < m_ContactGuide.GetDstBackground().y + m_ContactGuide.GetDstBackground().h)
				{
					m_ContactGuide.SetSelectorDst(mouseX, mouseY);
				}
				else
				{
					m_isCuePulled = true;
					m_isCueReleased = false;
				}
			}
			break;
		}

		case SDL_EVENT_MOUSE_BUTTON_UP:
		{
			float mouseX = event.button.x;
			float mouseY = event.button.y;
			SDL_RenderCoordinatesFromWindow(m_Renderer, mouseX, mouseY, &mouseX, &mouseY);
			if (!m_isCueBallAtHand && m_isCuePulled && !m_isBallsMoving)
			{
				m_Logger.LogMeasurement_Simple("Cue is released at an angle of (in degrees) :", m_Cue.GetAngle());
				m_isCueReleased = true;
				m_isCuePulled = false;
				float Amp = static_cast<float> (1.55f * hypot((mouseX - m_CueBall.GetDstVal().x + m_CueBall.GetDstVal().w / 2), 1.55f * (mouseY - m_CueBall.GetDstVal().y + m_CueBall.GetDstVal().h / 2)));
				if (3.5 * Amp < 1700.f)
				{
					m_CueBall.SetAmplitude(3.5 * Amp); //Sets velocity amplitude: it represents the maximum velocity the cue ball can have.
					m_Logger.LogMeasurement_Simple("Velocity amplitude: ", 3.5 * Amp);
				}

				else
				{
					m_CueBall.SetAmplitude(1700.f);
					m_Logger.LogMeasurement_Simple("Velocity amplitude: ", 1700.f);
				}
				if (m_Cue.GetAngle() > 0 && m_Cue.GetAngle() < 90) //Checks the position of the cue relative to the cue ball.
				{
					m_CueBall.SetDir(1, 1); //Sets direction of the ball movement
					std::cout << "Shot direction: " << "1,1" << std::endl;
					m_CueBall.SetRatio(cos(0.0174 * m_Cue.GetAngle()), sin(0.0174 * m_Cue.GetAngle()));//Sets the coefficient for how much of the maximum velocity the cue ball can have at each dimension. Multiplication by 0.0174 represents degrees to radians conversion.
					m_CueBall.SetVel();//Sets velocity using the direction, ratio and amplitude info 
				}
				else if (m_Cue.GetAngle() > 90 && m_Cue.GetAngle() < 180)
				{
					m_CueBall.SetDir(-1, 1);
					std::cout << "Shot direction: " << "-1,1" << std::endl;
					m_CueBall.SetRatio(cos(0.0174 * (180 - m_Cue.GetAngle())), sin(0.0174 * (180 - m_Cue.GetAngle())));
					m_CueBall.SetVel();
				}
				else if (m_Cue.GetAngle() > 180 && m_Cue.GetAngle() < 270)
				{
					m_CueBall.SetDir(-1, -1);
					std::cout << "Shot direction: " << "-1,-1" << std::endl;
					m_CueBall.SetRatio(cos(0.0174 * (m_Cue.GetAngle() - 180)), sin(0.0174 * (m_Cue.GetAngle() - 180)));
					m_CueBall.SetVel();
				}
				else if (m_Cue.GetAngle() > 270 && m_Cue.GetAngle() < 360)
				{
					m_CueBall.SetDir(1, -1);
					std::cout << "Shot direction: " << "1,-1" << std::endl;
					m_CueBall.SetRatio(cos(0.0174 * (360 - m_Cue.GetAngle())), sin(0.0174 * (360 - m_Cue.GetAngle())));
					m_CueBall.SetVel();
				}
			}
			if (m_isCueBallAtHand)
			{
				m_isCueBallAtHand = false;
				m_CueBall.EnableBody(m_CueBall.GetCenter().x, m_CueBall.GetCenter().y);
			}
			break;
		}
		case SDL_EVENT_KEY_DOWN:
			if (event.key.key == SDLK_ESCAPE)
			{
				m_Logger.LogEvent_Simple("Program ended.");
				m_isRunning = false;
			}
			if (event.key.key == SDLK_F11)
			{
				if (!m_isFullScreen)
				{
					SDL_SetWindowFullscreen(m_Window, 1);
					m_isFullScreen = true;
					m_Logger.LogEvent_Simple("Fullscreen active.");
				}
				else if (m_isFullScreen)
				{
					SDL_SetWindowFullscreen(m_Window, 0);
					m_isFullScreen = false;
					m_Logger.LogEvent_Simple("Fullscreen deactivated.");
				}
			}
			break;
		}
	}
}

void PoolGame::Update(float dt)
{
	m_Physics.Step(dt);

	//Launch the ball after a cue release
	if (m_isCueReleased)
	{
		m_GameTurn++;
		if (m_GameTurn == 1) m_isOpening = true;
		else if (m_isSuitsAssigned) m_isOpening = false;
		std::cout << "TURN " << m_GameTurn << std::endl << "---------" << std::endl;
		m_Logger.LogGame_CueRelease(m_PlayerTurn);
		m_isCueReleased = false;

		//Reset contact flags
		m_isFirstContact = false;
		m_RailContact = false;
		m_FirstBallHit = nullptr;

		m_PocketedBallsBeforeShot = m_PocketedBalls;

		m_CueBall.Launch(m_ContactGuide.GetContactPoint(m_BallRadius));
		m_isBallsMoving = true;
		m_isShotResolved = false;
	}

	//Update cue ball's position after its' launch
	if (!m_isCueBallAtHand && !m_isFoul)
	{
		m_CueBall.Update();
		float dx = m_CueBall.GetCenter().x - m_TableCenter.x;
		float dy = m_CueBall.GetCenter().y - m_TableCenter.y;
		float angle = RAD_TO_DEG * atan2(dy, dx);
		m_CueBall.SetShadowHeight(2 * m_BallRadius * hypot(dx, dy) / (145.f - 2 * m_BallRadius));
		if (m_CueBall.GetHeight_Shadow() > 25.f) m_CueBall.SetShadowHeight(25.f);
		m_CueBall.SetShadowAngle(angle - 90.f);
	}

	//Update play balls and check if any are pocketed
	for (int i = 0; i < 15; i++)
	{
		if (!m_isPlayBallIn[i])
		{
			//Update play ball position
			m_PlayBalls[i].Update();
			//Update play ball shadows
			float dx = m_PlayBalls[i].GetCenter().x - m_TableCenter.x;
			float dy = m_PlayBalls[i].GetCenter().y - m_TableCenter.y;
			float angle = RAD_TO_DEG * atan2(dy, dx);
			m_PlayBalls[i].SetShadowHeight(2 * m_BallRadius * hypot(dx, dy) / (145.f - 2 * m_BallRadius));
			if (m_PlayBalls[i].GetHeight_Shadow() > 25.f) m_PlayBalls[i].SetShadowHeight(25.f);
			m_PlayBalls[i].SetShadowAngle(angle - 90.f);
		}
		

		for (int j = 0; j < 6; j++)
		{
			m_BallDistanceToPocket = hypot(static_cast<double>(m_PlayBalls[i].GetCenter().x - m_Table.GetPocketCenter(j).x), static_cast<double>(m_PlayBalls[i].GetCenter().y - m_Table.GetPocketCenter(j).y));
			if (m_BallDistanceToPocket < 22.f)
			{
				//A ball is pocketed...
				m_Logger.LogGame_PocketedBall(m_PlayerTurn, i + 1, j + 1);
				m_LastPocketedBall = i + 1;
				m_isPlayBallIn[i] = true;
				m_PocketedBallsInOrder[m_PocketedBalls] = i + 1;
				m_PocketedBalls++;
				m_PlayBalls[i].DisableBody(10.f + 20.f * i, 10.f);
				//m_PlayBalls[i].SetDst(m_PocketedBallDstPosX[i],m_PocketedBallDstPosY);

				//Track who pocketed the last ball
				m_PlayerPocketed = m_PlayerTurn;

				//Count how many balls are pocketed in the opening turn
				if (m_GameTurn == 1)
				{
					m_BallsPocketedInOpening++;
				}

				//Suit assignment
				if (!m_isSuitsAssigned && m_GameTurn > 1 && m_PocketedBalls - m_BallsPocketedInOpening != 0)
				{
					m_isSuitsAssigned = true;
					if (i== 7)
					{
						m_Logger.LogGame_Simple("No suits can be assigned to players. 8 ball was pocketed.");
					}
					else if (i < 7)
					{
						if (m_PlayerPocketed == 1)
						{
							m_PlayerOneSuit = 1; 
							m_PlayerTwoSuit = 2;
							m_Logger.LogGame_Simple("Player 1 plays solids. Player 2 plays stripes.");
						}
						else
						{
							m_PlayerOneSuit = 2;
							m_PlayerTwoSuit = 1;
							m_Logger.LogGame_Simple("Player 1 plays stripes. Player 2 plays solids.");

						}
					}
					else if (i > 7)
					{
						if (m_PlayerPocketed == 1)
						{
							m_PlayerOneSuit = 2;
							m_PlayerTwoSuit = 1;
							m_Logger.LogGame_Simple("Player 1 plays stripes. Player 2 plays solids.");
						}
						else
						{
							m_PlayerOneSuit = 1;
							m_PlayerTwoSuit = 2;
							m_Logger.LogGame_Simple("Player 1 plays solids. Player 2 plays stripes.");
						}
					}
				}
			}
		}
	}

	//Check if cue ball is pocketed
	for (int i = 0; i < 6; i++)
	{
		m_BallDistanceToPocket = hypot(static_cast<double>(m_CueBall.GetCenter().x - m_Table.GetPocketCenter(i).x), static_cast<double>(m_CueBall.GetCenter().y - m_Table.GetPocketCenter(i).y));
		if (!m_isCueBallAtHand && m_BallDistanceToPocket < 22.f)
		{
			m_isFoul = true;
			m_Logger.LogGame_Foul(m_PlayerTurn, 1);
			m_CueBall.DisableBody(10.f,10.f); //Disables body and places the body at the given coordinates.
			m_CueBall.SetDst(1.f,1.f);
		}
	}

	//Check contact cases for foul detection
	if (m_isBallsMoving)
	{
		ProcessContacts();
	}

	//Check if eight ball is pocketed
	if (m_isPlayBallIn[7] && !b2Body_IsAwake(m_CueBall.Body()))
	{
		m_isGameEnded = true;
	}
	
	//Check if all of the balls have stopped
	m_StoppedBalls = 0;
	if (!b2Body_IsAwake(m_CueBall.Body()))
	{
		for (int i = 0; i < 15; i++)
		{
			if (!m_isPlayBallIn[i])
			{
				if (!b2Body_IsAwake(m_PlayBalls[i].Body()))
				{
					m_StoppedBalls++;
				}
			}
			else if (m_isPlayBallIn[i]) m_StoppedBalls++;
		}
		if (m_StoppedBalls == 15)
		{
			m_isBallsMoving = false;
		}

		m_Cue.Reset(m_CueBall.GetCenter().x, m_CueBall.GetCenter().y);
	}

	//Checking and updating after a turn concludes
	if (!m_isBallsMoving && !m_isShotResolved)
	{
		m_isShotResolved = true;
		m_ContactGuide.ResetSelector();

		//Check for foul caused by cue ball not making contact with any balls
		if (!m_isFoul && !m_isCueBallAtHand)
		{
			if (!m_isFirstContact)
			{
				m_Logger.LogGame_Foul(m_PlayerTurn, 3);
				m_isFoul = true;
			}
		}
		//Check for foul caused by first cue ball contact to the wrong suit
		if (!m_isOpening && m_isSuitsAssigned && !m_isFoul && !m_isCueBallAtHand && (m_PlayerTurn == 1 && m_PlayerOneScore != 7 || m_PlayerTurn == 2 && m_PlayerTwoScore != 7))
		{
			for (int i = 0; i < 15; i++)
			{
				if (m_FirstBallHit == &m_PlayBalls[i] && m_PlayerTurn == 1 && CheckBallSuit(i + 1) != m_PlayerOneSuit)
				{
					m_Logger.LogGame_Foul(1, 2);
					m_isFoul = true;
				}
				else if (m_FirstBallHit == &m_PlayBalls[i] && m_PlayerTurn == 2 && CheckBallSuit(i + 1) != m_PlayerTwoSuit)
				{
					m_Logger.LogGame_Foul(2, 2);
					m_isFoul = true;
				}
			}
		}

		//Check for foul caused by no rail contact after a ball contact
		bool anyBallPocketed = (m_PocketedBallsBeforeShot < m_PocketedBalls);

		if (!m_isFoul && !m_isCueBallAtHand)
		{
			if (!m_RailContact && !anyBallPocketed)
			{
				m_isFoul = true;
				m_Logger.LogGame_Foul(m_PlayerTurn, 4);
			}
		}

		//Move the turn to the next player if the current player has not pocketed any play balls in their turn or caused a foul
		if (!m_isGameEnded && (m_PocketedBallsBeforeShot == m_PocketedBalls  || m_isFoul || (!m_isGameEnded && m_PocketedBallsBeforeShot != m_PocketedBalls && m_isSuitsAssigned && (m_PlayerTurn == 1 && CheckBallSuit(m_LastPocketedBall) != m_PlayerOneSuit) || (m_PlayerTurn == 2 && CheckBallSuit(m_LastPocketedBall) != m_PlayerTwoSuit))))
		{
			SwitchTurn();
		}

		//Update Player Score
		m_PlayerOneScore = 0;
		m_PlayerTwoScore = 0;
		for (int i = 0; i < 15; i++)
		{
			if ((m_PlayerOneSuit == 1 && i < 7 && m_isPlayBallIn[i]) || (m_PlayerOneSuit == 2 && i > 7 && m_isPlayBallIn[i]))
			{
				m_PlayerOneScore++; 
			}
			else if ((m_PlayerTwoSuit == 1 && i < 7 && m_isPlayBallIn[i]) || (m_PlayerTwoSuit == 2 && i > 7 && m_isPlayBallIn[i]))
			{
				m_PlayerTwoScore++; 
			}
		}
		m_Logger.LogGame_Score(1, m_PlayerOneScore);
		m_Logger.LogGame_Score(2, m_PlayerTwoScore);
		std::cout << std::endl;
	}

	//Fill player's scoreboard
	if (!m_isSuitsAssigned && m_PocketedBallsBeforeShot != m_PocketedBalls)
	{
		for (int i = 0; i < 15; i++)
		{
			if (m_PocketedBallsInOrder[i] != 0)
			{
				m_PlayBalls[m_PocketedBallsInOrder[i] - 1].SetDst(1100, 400);
			}
			else break;
		}
	}
	if (m_isSuitsAssigned && m_PocketedBallsBeforeShot != m_PocketedBalls)
	{
		for (int i = 0; i < 15; i++)
		{
			if (m_PocketedBallsInOrder[i] != 0)
			{
				if (CheckBallSuit(m_PocketedBallsInOrder[i]) == m_PlayerOneSuit)
				{
					m_PlayBalls[m_PocketedBallsInOrder[i] - 1].SetDst(GetPocketedBallDisplayX(1), m_PocketedBallDstPosY);
				}
				else if (CheckBallSuit(m_PocketedBallsInOrder[i]) == m_PlayerTwoSuit)
				{
					m_PlayBalls[m_PocketedBallsInOrder[i] - 1].SetDst(GetPocketedBallDisplayX(2), m_PocketedBallDstPosY);
				}
				else if (CheckBallSuit(m_PocketedBallsInOrder[i]) == 0)
				{
					m_PlayBalls[7].SetDst(627.f, m_PocketedBallDstPosY);
				}
			}
			else if (m_PocketedBallsInOrder[i] == 0) break;
		}
	}
	for (int i = 0; i < 7; i++)
	{
		m_isPocketedBallDisplayP1Filled[i] = false;
		m_isPocketedBallDisplayP2Filled[i] = false;
	}
	

}

void PoolGame::Render()
{
	//Background
	SDL_SetRenderDrawColor(m_Renderer, 40, 40, 40, 255);
	SDL_RenderClear(m_Renderer);
	SDL_RenderTexture(m_Renderer, m_Background.GetTex(), nullptr, m_Background.GetDst());

	//Render Table
	SDL_RenderTexture(m_Renderer, m_Table.GetTex(), nullptr, m_Table.GetTableDst());

	//Render Lighting
	SDL_RenderTexture(m_Renderer, m_LightingManager.GetTex_Spotlight(), nullptr, m_LightingManager.GetDst_Spotlight());
	SDL_RenderTexture(m_Renderer, m_LightingManager.GetTex_RoomShadow(), nullptr, m_LightingManager.GetDst_RoomShadow());
	SDL_RenderTexture(m_Renderer, m_LightingManager.GetTex_TableShadow(), nullptr, m_LightingManager.GetDst_TableShadow());

	//Render Scoreboard
	SDL_RenderTexture(m_Renderer, m_Scoreboard_p1.GetTex_Board(), nullptr, m_Scoreboard_p1.GetDstPtr_Board());
	SDL_RenderTextureRotated(m_Renderer, m_Scoreboard_p2.GetTex_Board(), nullptr, m_Scoreboard_p2.GetDstPtr_Board(), 0.0, NULL, SDL_FLIP_HORIZONTAL);
	SDL_RenderTexture(m_Renderer, m_Scoreboard_p1.GetTex_Text(), nullptr, m_Scoreboard_p1.GetDstPtr_Text());
	SDL_RenderTexture(m_Renderer, m_Scoreboard_p2.GetTex_Text(), nullptr, m_Scoreboard_p2.GetDstPtr_Text());
	if (m_PlayerTurn == 1) SDL_RenderTexture(m_Renderer, m_Scoreboard_p1.GetTex_Outline(), nullptr, m_Scoreboard_p1.GetDstPtr_Outline());
	else if (m_PlayerTurn == 2) SDL_RenderTexture(m_Renderer, m_Scoreboard_p2.GetTex_Outline(), nullptr, m_Scoreboard_p2.GetDstPtr_Outline());

	//Render Cue ball guides
	SDL_RenderTexture(m_Renderer, m_ContactGuide.GetTexBackground(), nullptr, m_ContactGuide.GetDstBackgroundPtr());
	SDL_RenderTexture(m_Renderer, m_ContactGuide.GetTexSelector(), nullptr, m_ContactGuide.GetDstSelectorPtr());
	
	//Render Balls
		//Render ball shadows
	for (int i = 0; i < 15; i++)
	{
		if (!m_isPlayBallIn[i] && m_PlayBalls[i].GetHeight_Shadow() > 20.f)
			SDL_RenderTextureRotated(m_Renderer, m_LightingManager.GetTex_BallShadow(), nullptr, m_PlayBalls[i].GetDstPtr_Shadow(), m_PlayBalls[i].GetAngle_Shadow(), m_PlayBalls[i].GetCenterPoint(), SDL_FLIP_NONE);
	}
	if(!m_isFoul && !m_isCueBallAtHand && m_CueBall.GetHeight_Shadow() > 20.f)
		SDL_RenderTextureRotated(m_Renderer, m_LightingManager.GetTex_BallShadow(), nullptr, m_CueBall.GetDstPtr_Shadow(), m_CueBall.GetAngle_Shadow(), m_CueBall.GetCenterPoint(), SDL_FLIP_NONE);
		//Render Play balls
	for (int i = 0; i < 15; i++)
	{
		SDL_RenderTexture(m_Renderer, m_PlayBalls[i].GetTex(), nullptr, m_PlayBalls[i].GetDstPtr());
	}
		//Render Cue ball
	if (!m_isFoul)
	{
		SDL_RenderTexture(m_Renderer, m_CueBall.GetTex(), nullptr, m_CueBall.GetDstPtr());
	}

	//Render Cue
	if (!m_isBallsMoving && !m_isFoul && !m_isCueBallAtHand)
	{
		SDL_RenderTextureRotated(m_Renderer, m_Cue.GetTex(), nullptr, m_Cue.GetDstPtr(), m_Cue.GetAngle(), m_Cue.GetCenterPoint(), SDL_FLIP_NONE);
	}

	//Render present
	SDL_RenderPresent(m_Renderer);

}

void PoolGame::EndGame()
{
	if (m_isPlayBallIn[7])
	{
		if (m_PlayerTurn == 1)
		{
			if (m_PlayerOneScore == 7)
				m_Logger.LogGame_Simple("Player 1 pocketed all their suits and the 8 ball. Game over. Player 1 won.");
			else
				m_Logger.LogGame_Simple("Player 1 pocketed the 8 ball prematurely. Game over. Player 2 won");
		}
		else if (m_PlayerTurn == 2)
		{
			if (m_PlayerTwoScore == 7)
				m_Logger.LogGame_Simple("Player 2 pocketed all their suits and the 8 ball. Game over. Player 2 won.");
			else
				m_Logger.LogGame_Simple("Player 2 pocketed the 8 ball prematurely. Game over. Player 1 won");
		}
	}
	m_isRunning = false;
}

void PoolGame::ShutDown()
{
	/*m_TextureHandler.ShutDown();*/
	m_Cue.ShutDown();
	m_CueBall.ShutDown();

	for (int i = 0; i < 15; i++)
	{
		m_PlayBalls[i].ShutDown();
	}

	m_Table.ShutDown();
	m_LightingManager.ShutDown();
	m_Background.ShutDown();
	m_Scoreboard_p1.ShutDown();
	m_Scoreboard_p2.ShutDown();
	m_ContactGuide.ShutDown();

	m_TextHandler.ShutDown();

	m_Physics.ShutDown();
	m_FontManager.ShutDown();
	m_TextureHandler.ShutDown();
	if (m_Renderer)
	{
		SDL_DestroyRenderer(m_Renderer);
		m_Renderer = nullptr;
	}
	
	if (m_Window) 
	{
		SDL_DestroyWindow(m_Window); 
		m_Window = nullptr;
	}
	TTF_Quit();
	SDL_Quit();
}

void PoolGame::SwitchTurn()
{
	if (m_PlayerTurn == 1)
	{
		m_PlayerTurn = 2;
		m_Logger.LogGame_Simple("Player 2's turn.");
	}
	else if (m_PlayerTurn == 2)
	{
		m_PlayerTurn = 1;
		m_Logger.LogGame_Simple("Player 1's turn.");
	}
}

int PoolGame::CheckBallSuit(int ball_number)
{
	if (ball_number < 8) return 1; //Solid 
	else if (ball_number > 8) return 2; //Stripes
	else return 0; //Undefined (8 ball)
}

void PoolGame::ProcessContacts()
{
	const auto& contacts = m_Physics.GetContacts();

	//std::cout << "Contacts: " << contacts.size() << std::endl;

	for (const auto& contact : contacts)
	{
		auto* dataA = (BodyUserData*)b2Body_GetUserData(contact.bodyA);
		auto* dataB = (BodyUserData*)b2Body_GetUserData(contact.bodyB);

		/*std::cout << "dataA: " << dataA << " dataB: " << dataB << std::endl;
		std::cout << "TypeA: " << dataA->type << " TypeB: " << dataB->type << std::endl;*/

		//std::cout << "ballA: " << ballA << " ballB: " << ballB << std::endl;
		if (!dataA || !dataB) continue;

		if (!m_isFirstContact)
		{
			if (dataA->type == BODY_BALL && dataB->type == BODY_BALL)
			{
				Ball* ballA = (Ball*)dataA->object;
				Ball* ballB = (Ball*)dataB->object;

				if (ballA == &m_CueBall)
				{
					m_FirstBallHit = ballB;
					m_isFirstContact = true;
					//std::cout << "First contact detected." << std::endl;
				}
				else if (ballB == &m_CueBall)
				{
					m_FirstBallHit = ballA;
					m_isFirstContact = true;
					//std::cout << "First contact detected." << std::endl;
				}
			}
		}
		if (m_isFirstContact && !m_RailContact)
		{
			if ((dataA->type == BODY_BALL && dataB->type == BODY_RAIL) ||
				(dataB->type == BODY_BALL && dataA->type == BODY_RAIL))
			{
				m_RailContact = true;
			}
		}
	}
}

int PoolGame::GetRandomBall(int suit)
{
	int ball_num = NULL;
	if (suit == 1)
	{
		ball_num = rand() % 7;
		if (m_isPlayBallInitialized[ball_num])
		{
			return -1;
		}
	}
	else if (suit == 2)
	{
		ball_num = (rand() % 7) + 8;
		if (m_isPlayBallInitialized[ball_num])
		{
			return -1;
		}
	}
	return ball_num;
}

float PoolGame::GetPocketedBallDisplayX(int player)
{
	if (player == 1)
	{
		for (int i = 0; i < 7; i++)
		{
			if (!m_isPocketedBallDisplayP1Filled[i])
			{
				m_isPocketedBallDisplayP1Filled[i] = true;
				return m_PocketedBallDstP1[i];
			}
		}
	}
	else if (player == 2)
	{
		for (int i = 0; i < 7; i++)
		{
			if (!m_isPocketedBallDisplayP2Filled[i])
			{
				m_isPocketedBallDisplayP2Filled[i] = true;
				return m_PocketedBallDstP2[i];
			}
		}
	}
}

void PoolGame::RestartGame()
{
	m_Logger.LogGame_Simple("Game restarted.");
	m_CueBall.DisableBody(10.f, 10.f);
	for (int i = 0; i < 15; i++)
	{
		m_PlayBalls[i].DisableBody(10.f * i, 10.f);
	}
	m_CueBall.SetDst(434.f, 388.f);
	m_CueBall.EnableBody(m_CueBall.GetCenter().x, m_CueBall.GetCenter().y);
	RackPlayBalls(false);

}

void PoolGame::RackPlayBalls(bool isFirstRacking)
{
	int row_num = 1;
	int ball_num = 0;
	int ball_it = 0;
	float px = 800.f - 2 * m_BallRadius;
	float py = 388.f + m_BallRadius;
	while (row_num < 6)
	{
		py = 388.f + m_BallRadius;
		py -= m_BallRadius * row_num;
		px += 2 * m_BallRadius - 2.f;
		for (int i = 0; i < row_num; i++)
		{
			if (m_PlayBallsInitPosMapper[ball_it] == 'o')
			{
				do
				{
					ball_num = GetRandomBall(1);
				} while (ball_num == -1);
				m_isPlayBallInitialized[ball_num] = true;
			}
			else if (m_PlayBallsInitPosMapper[ball_it] == 't')
			{
				do
				{
					ball_num = GetRandomBall(2);
				} while (ball_num == -1);
				m_isPlayBallInitialized[ball_num] = true;
			}
			else if (m_PlayBallsInitPosMapper[ball_it] == 'e')
			{
				ball_num = 7;
				m_isPlayBallInitialized[7] = true;
			}
			if(isFirstRacking)
				m_PlayBalls[ball_num].Init(m_Physics, *m_Renderer, m_TextureHandler, ball_num + 1, px, py, m_BallRadius, false);
			else if (!isFirstRacking)
			{
				m_PlayBalls[ball_num].SetDst(px, py);
				m_PlayBalls[ball_num].EnableBody(m_PlayBalls[ball_num].GetCenter().x, m_PlayBalls[ball_num].GetCenter().y);
			}
			py += 2 * m_BallRadius;
			ball_it++;
		}
		row_num++;
	}
}