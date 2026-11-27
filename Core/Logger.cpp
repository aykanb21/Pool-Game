#include"Logger.h"

void Logger::Init(bool measurement_logs_active, bool game_logs_active, bool event_logs_active)
{
	m_isMeasurementLogsActive = measurement_logs_active;
	m_isEventLogsActive = event_logs_active;
	m_isGameLogsActive = game_logs_active;

	std::cout << "LOGGER ACTIVE\n" << "Measurement Logger: " << m_isMeasurementLogsActive << std::endl;
	std::cout << "Game Logger: " << m_isGameLogsActive << std::endl;
	std::cout << "Event Logger: " << m_isEventLogsActive << std::endl;
	std::cout << "----------------\n" << std::endl;
}

void Logger::LogMeasurement_Simple(const std::string& message, float measured_value)
{
	if (!m_isMeasurementLogsActive) return;
	std::cout << "Measurement Log: " << message;
	std::cout << " " << measured_value << std::endl;

}

void Logger::LogEvent_Simple(const std::string& message)
{
	if (!m_isEventLogsActive) return;
	std::cout << "Event Log: " << message << std::endl;
}

void Logger::LogGame_Simple(const std::string& message)
{
	if (!m_isGameLogsActive) return;
	std::cout << "Game Log: " << message << std::endl;
}

void Logger::LogGame_CueRelease(int player)
{
	if (!m_isGameLogsActive) return;
	std::cout << "Game Log: Player " << player << " released the cue." << std::endl;
}

void Logger::LogGame_Foul(int player, int foul_type)
{
	if (m_isGameLogsActive)
	{
		if (foul_type == 1) std::cout << "Game Log: Player " << player << " caused a foul. Cue ball is pocketed." << std::endl;
		else if(foul_type == 2) std::cout << "Game Log: Player " << player << " caused a foul. Cue ball touched the wrong suited ball." << std::endl;
		else if(foul_type == 3) std::cout << "Game Log: Player " << player << " No contact between cue ball and play balls." << std::endl;
		else if(foul_type == 4) std::cout << "Game Log: Player " << player << " No contact between play balls and table rails after a cue ball contact." << std::endl;
	}
}

void Logger::LogGame_PocketedBall(int player, int ball_number, int pocket_number)
{
	if (!m_isGameLogsActive) return;
	std::cout << "Game Log: Player " << player << " pocketed ball number " << ball_number << " into the pocket number : " << pocket_number << std::endl;
}

void Logger::LogGame_Score(int player, int score)
{
	if (!m_isGameLogsActive) return;
	std::cout << "Game Log: Player " << player << " score: " << score << std::endl;
}