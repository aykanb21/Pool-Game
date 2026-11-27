#pragma once
#include<iostream>
#include<string>

class Logger {
public:
	void Init(bool measurement_logs_active, bool game_logs_active, bool event_logs_active);
	void LogMeasurement_Simple(const std::string& message, float measured_value);
	void LogEvent_Simple(const std::string& message);
	void LogGame_Simple(const std::string& message);
	void LogGame_Foul(int player, int foul_type); //1- Cue ball pocketed, 2- Cue ball touched the wrong suit first, 3- No contact between cue ball and play balls, 4- No contact between any balls and table rails
	void LogGame_PocketedBall(int player, int ball_number, int pocket_number);
	void LogGame_CueRelease(int player);
	void LogGame_Score(int player, int score);

private:

	//Main log type activations
	bool m_isMeasurementLogsActive = true;
	bool m_isEventLogsActive = true;
	bool m_isGameLogsActive = true;

	//Sub log type activations
	bool m_isFoul = false;
	bool m_isPocketed = false;
	bool m_isCueRelease = false;
};
