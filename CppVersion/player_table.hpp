#pragma once

#include "base_player.hpp"
#include "chips.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

template <typename T>
	requires std::derived_from<T, BasePlayer>

class PlayerTable
{
public:
	explicit PlayerTable(std::string_view name)
		: m_name{ name }
	{
	}

	void Add(std::unique_ptr<T> player)
	{
        m_players.push_back(std::move(player));
	}

	[[nodiscard]] std::size_t Size() const
	{
        return m_players.size();
	}

	[[nodiscard]] bool IsEmpty() const
	{
        return m_players.empty();
	}

	[[nodiscard]] Chips TotalStack() const
	{
        Chips total{};
        for (const auto& player : m_players)
        {
            total += Chips{ player->GetStack() };
        }
        return total;
	}

    [[nodiscard]] T& operator[](std::size_t index)
    {
        return *m_players.at(index);
    }

    [[nodiscard]] const T& operator[](std::size_t index) const
    {
        return *m_players.at(index);
    }

    [[nodiscard]] T* Find(std::string_view name)
    {
        for (auto& player : m_players)
        {
            if (player->GetName() == name)
            {
                return player.get();
            }
        }
        return nullptr;
    }

    [[nodiscard]] T* Find(int id)
    {
        for (auto& player : m_players)
        {
            if (player->GetId() == id)
            {
                return player.get();
            }
        }
        return nullptr;
    }

    [[nodiscard]] std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_players, {});
    }

    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(PlayerTable<U>& other)
    {
        for (auto& player : other.ReleaseAll())
        {
            m_players.push_back(std::move(player));
        }
    }

    [[nodiscard]] const std::string& GetName() const
    {
        return m_name;
    }

private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_players;
};
