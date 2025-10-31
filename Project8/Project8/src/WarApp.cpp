#include "WarApp.h"
#include "Input.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <stack>

WarApp::WarApp()
	: SubApp(EAppID::WarApp)
{}

void WarApp::Run()
{
	m_CardsPerSuite = Input::inputInteger("\n\tEnter the Number of Cards per Suite (2..13): ", 2, 13);

	ShuffleDecks();
	//m_CardsPerSuite = 10;
	//m_Player1Deck = { (ECard)0, (ECard)2, (ECard)4, (ECard)5, (ECard)7, (ECard)9, (ECard)6, (ECard)1, (ECard)3, (ECard)8 };

	//m_Player2Deck = { (ECard)0, (ECard)6, (ECard)2, (ECard)5, (ECard)7, (ECard)4, (ECard)3, (ECard)1, (ECard)8, (ECard)9 };

	while (m_WarState != EWarState::Gameover)
	{
		std::cin.get();
		std::cin.clear();

		printf("\n\tPlayer 1 : ");
		for (const auto& ele : m_Player1Deck)
			printf("%d ", (int)ele);

		printf("\n\tPlayer 2 : ");
		for (const auto& ele : m_Player2Deck)
			printf("%d ", (int)ele);

		puts("");

		UpdateState();
		switch (m_WarState)
		{
			case EWarState::Player1Win:
			{
				ECard player2Card = m_Player2Deck.front();
				ECard player1Card = m_Player1Deck.front();

				m_Player2Deck.pop_front();
				m_Player1Deck.pop_front();

				m_Player1Deck.push_back(player2Card);
				m_Player1Deck.push_back(player1Card);

				printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 1 Wins", (int)player1Card, (int)player2Card);
			}
			break;
			case EWarState::Player2Win:
			{
				ECard player2Card = m_Player2Deck.front();
				ECard player1Card = m_Player1Deck.front();

				m_Player1Deck.pop_front();
				m_Player2Deck.pop_front();

				m_Player2Deck.push_back(player1Card);
				m_Player2Deck.push_back(player2Card);

				printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 2 Wins", (int)player1Card, (int)player2Card);
			}
			break;
			case EWarState::Tie:
			{
				ECard player2Card = m_Player2Deck.front();
				ECard player1Card = m_Player1Deck.front();

				printf("\n\tPlayer 1 : %d | Player 2 : %d --> Tie! Begin War...", (int)player1Card, (int)player2Card);

				EPlayer warResult = GoToWar();

				if (warResult == EPlayer::Null)
					break;

				switch (warResult)
				{
				case EPlayer::One:
					printf("\n\tPlayer 1 Wins the War!");
					break;
				case EPlayer::Two:
					printf("\n\tPlayer 2 Wins the War!");
					break;
				}
			}
			break;
		}
	}
	printf("\n\tWinner : Player %c\n\t", m_Winner == EPlayer::One ? '1' : '2');

	std::system("pause");
}

void WarApp::Restart()
{}

void WarApp::Clean()
{}

void WarApp::HandleInput(char p_Input)
{}

void WarApp::UpdateState()
{
	if (m_Player1Deck.empty() || m_Player2Deck.empty()) // If any of the decks are empty, the game has ended
		m_WarState = EWarState::Gameover;
	else if (m_Player1Deck.front() > m_Player2Deck.front()) // If the 1st player has a larger card, then player 1 wins
		m_WarState = EWarState::Player1Win;
	else if (m_Player1Deck.front() < m_Player2Deck.front()) // If the 2nd player has a larger card, then player 2 wins
		m_WarState = EWarState::Player2Win;
	else if (m_Player1Deck.front() == m_Player2Deck.front()) // If both players' card is the same, then they tie (go to war)
		m_WarState = EWarState::Tie;
}

EPlayer WarApp::GoToWar()
{
	bool warResolved = false;

	constexpr const size_t cardsDrawnForWar{ 3 };

	std::stack<ECard> player1;
	std::stack<ECard> player2;

	while (!warResolved)
	{

		for (size_t i = 0; i < cardsDrawnForWar; i++)
		{
			if (m_Player1Deck.empty())
				break;
			player1.push(m_Player1Deck.front());
			m_Player1Deck.pop_front();
		}

		for (size_t i = 0; i < cardsDrawnForWar; i++)
		{
			if (m_Player2Deck.empty())
				break;
			player2.push(m_Player2Deck.front());
			m_Player2Deck.pop_front();
		}

		if (player1.top() > player2.top())
		{
			while(!player1.empty())
			{
				m_Player1Deck.push_back(player1.top());
				player1.pop();
			}

			while (!player2.empty())
			{
				m_Player1Deck.push_back(player2.top());
				player2.pop();
			}

			warResolved = true;
			return EPlayer::One;
		}

		if (player1.top() < player2.top())
		{
			while (!player1.empty())
			{
				m_Player2Deck.push_back(player1.top());
				player1.pop();
			}

			while (!player2.empty())
			{
				m_Player2Deck.push_back(player2.top());
				player2.pop();
			}

			warResolved = true;
			return EPlayer::Two;
		}

		//if (player1.top() != player2.top() && m_Player1Deck.empty() && m_Player2Deck.empty())
		//{
		//	if (player1.top() > player2.top())
		//	{
		//		printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 1 Wins", (int)player1.top(), (int)player2.top());

		//		DecideWinner(EPlayer::One);
		//		m_WarState = EWarState::Gameover;
		//		return EPlayer::One;
		//	}

		//	if (player1.top() < player2.top())
		//	{
		//		printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 2 Wins", (int)player1.top(), (int)player2.top());

		//		DecideWinner(EPlayer::Two);
		//		m_WarState = EWarState::Gameover;
		//		return EPlayer::Two;
		//	}
		//}

		if (player1.top() == player2.top() && m_Player1Deck.empty() && m_Player2Deck.empty())
		{
			do
			{
				player1.pop();
				player2.pop();

				if (player2.empty() && player1.empty())
				{
					ShuffleDecks();
					return EPlayer::Null;
				}

				if (player1.empty() && !player2.empty())
				{
					printf("\n\tPlayer 1 has Run Out of Cards!");

					DecideWinner(EPlayer::Two);
					m_WarState = EWarState::Gameover;
					return EPlayer::Two;
				}

				if (player2.empty() && !player1.empty())
				{
					printf("\n\tPlayer 2 has Run Out of Cards!");

					DecideWinner(EPlayer::One);
					m_WarState = EWarState::Gameover;
					return EPlayer::One;
				}

				if(player1.top() > player2.top())
				{
					printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 1 Wins", (int)player1.top(), (int)player2.top());

					DecideWinner(EPlayer::One);
					m_WarState = EWarState::Gameover;
					return EPlayer::One;
				}

				if (player1.top() < player2.top())
				{
					printf("\n\tPlayer 1 : %d | Player 2 : %d --> Player 2 Wins", (int)player1.top(), (int)player2.top());

					DecideWinner(EPlayer::Two);
					m_WarState = EWarState::Gameover;
					return EPlayer::Two;
				}

			} 
			while (!player1.empty() && !player2.empty());

			warResolved = true;
		}

	}

	return EPlayer::Null;
}

void WarApp::ShuffleDecks()
{
	m_Player1Deck.resize(m_CardsPerSuite * 2);
	m_Player2Deck.resize(m_CardsPerSuite * 2);

	std::deque<ECard> mainDeck;
	mainDeck.resize(m_CardsPerSuite * 4);

	//for (size_t i = 0; i < m_CardsPerSuite; i++)
	//	m_Player1Deck[i] = (ECard)i;

	//for (size_t i = 0; i < m_CardsPerSuite; i++)
	//	m_Player2Deck[i] = (ECard)i;

	for (size_t i = 0; i < m_CardsPerSuite * 4; i++)
		mainDeck[i] = ECard(i % (int)m_CardsPerSuite);

	//std::default_random_engine rng1(std::chrono::high_resolution_clock::now().time_since_epoch().count());
	//std::default_random_engine rng2(std::chrono::high_resolution_clock::now().time_since_epoch().count() + 3.14159E10);

	//std::shuffle(m_Player1Deck.begin(), m_Player1Deck.end(), rng1);
	//std::shuffle(m_Player2Deck.begin(), m_Player2Deck.end(), rng2);

	std::default_random_engine rng(std::chrono::high_resolution_clock::now().time_since_epoch().count());
	std::shuffle(mainDeck.begin(), mainDeck.end(), rng);

	for (size_t i = 0; i < m_CardsPerSuite * 2; i++)
		m_Player1Deck[i] = mainDeck[i];

	for (size_t i = 0; i < m_CardsPerSuite * 2; i++)
		m_Player2Deck[i] = mainDeck[i + m_CardsPerSuite * 2];
}

void WarApp::DecideWinner(EPlayer p_Winner)
{
	m_Winner = p_Winner;
}
