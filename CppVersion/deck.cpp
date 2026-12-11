#include "deck.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
#include <array>

namespace poker {

	bool Deck::IsValidSize(std::size_t size) {
		return size > 0 && size <= STANDARD_DECK_SIZE;
	}


	Deck::Deck(std::size_t size) {
		if (!IsValidSize(size)) {
			// ПРОВЕРКА ПРАВИЛА: сообщаем и откатываемся к безопасному размеру
			std::cerr << "[Deck] Неверный размер колоды: " << size
				<< ". Использую " << DEMO_DECK_SIZE << "\n";
			size = DEMO_DECK_SIZE;
		}


		std::cout << "[Deck ctor] Создаю колоду на " << size << " карт\n";
		m_cards.reserve(size);

		constexpr std::array<Card::Suit, 4> SUITS{
			Card::Suit::eHearts,
			Card::Suit::eDiamonds,
			Card::Suit::eClubs,
			Card::Suit::eSpades
		};

		constexpr std::array<Card::Rank, 13> RANKS{
			Card::Rank::eTwo,
			Card::Rank::eThree,
			Card::Rank::eFour,
			Card::Rank::eFive,
			Card::Rank::eSix,
			Card::Rank::eSeven,
			Card::Rank::eEight,
			Card::Rank::eNine,
			Card::Rank::eTen,
			Card::Rank::eJack,
			Card::Rank::eQueen,
			Card::Rank::eKing,
			Card::Rank::eAce
		};
		// Заполняем колоду первыми size картами (для демо — просто по одной масти)
		std::size_t created = 0;
		for (const Card::Suit suit : SUITS)
		{
			for (const Card::Rank rank : RANKS)
			{
				if (created == size)
				{
					break;
				}
				m_cards.emplace_back(suit, rank);
				++created;
			}
			if (created == size)
			{
				break;
			}
		}
	}

	Deck:: ~Deck() {
		std::cout << "[Deck dtor] Уничтожаю колоду (" << m_cards.size() << " карт)\n";
		// m_cards — вектор по значению; при уничтожении Deck
		// автоматически вызываются деструкторы всех Card (композиция)
	}

	void Deck::Shuffle() {
		std::random_device rd;
		std::mt19937 gen(rd());
		std::shuffle(m_cards.begin(), m_cards.end(), gen);
		m_nextToDeal = 0;
		std::cout << "[Deck] Перемешано\n";
	}

	Card Deck::DealOne() {
		if (m_nextToDeal >= m_cards.size()) {
			std::cerr << "[Deck] Колода пуста! Возвращаю пустую карту\n";
			return Card{};
		}
		return m_cards[m_nextToDeal++];
	}

	void Deck::Reset() {
		m_nextToDeal = 0;
		Shuffle();
	}

	void Deck::PrintAll() const {
		std::cout << "[Deck] Содержимое: ";
		for (const auto& c : m_cards) {
			std::cout << c.ToString() << " ";
		}
		std::cout << "\n";
	}

}//namespace poker