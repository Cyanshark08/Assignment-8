#pragma once
#include "SubApp.h"
#include <deque>

enum class ECard
{
	Two,
	Three,
	Four,
	Five,
	Six,
	Seven,
	Eight,
	Nine,
	Ten,
	Jack,
	Queen,
	King,
	Ace
};

enum class EWarState
{
	Player1Win,
	Player2Win,
	Tie,
	Gameover
};

enum class EPlayer
{
	Null = -1,
	One,
	Two,
};

class WarApp : public SubApp
{
public:
	WarApp();

	void Run() override;

	void Restart() override;

	void Clean() override;

private:
	void HandleInput(char p_Input) override;

	void UpdateState();

	EPlayer GoToWar();

	void ShuffleDecks();

	void DecideWinner(EPlayer p_Winner);

private:
	size_t m_CardsPerSuite{ 0 };
	
	std::deque<ECard> m_Player1Deck;
	std::deque<ECard> m_Player2Deck;

	EWarState m_WarState;

	EPlayer m_Winner;
};

