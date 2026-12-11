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

#include <algorithm>
#include <list>
#include <map>

#include <iterator>
#include <numeric>
#include <ranges>


template <typename T>
	requires std::derived_from<T, BasePlayer>

class PlayerTable
{
public:
    explicit PlayerTable(std::string_view name, int bigBlind = 100)
        : m_name{ name }
        , m_bigBlind{ bigBlind }
	{
	}

    void AddToWaitlist(std::string name)
    {
        m_waitlist.push_back(std::move(name));
    }

    [[nodiscard]] bool IsWaiting(std::string_view name) const
    {
        return std::find(m_waitlist.begin(), m_waitlist.end(), std::string{ name })!= m_waitlist.end();
    }

    [[nodiscard]] bool RemoveFromWaitlist(std::string_view name)
    {
        return std::erase(m_waitlist, std::string{ name }) > 0;
    }

    void SortWaitlist()
    {
        m_waitlist.sort();
    }

    [[nodiscard]] std::size_t WaitlistSize() const
    {
        return m_waitlist.size();
    }

    [[nodiscard]] const std::list<std::string>& Waitlist() const
    {
        return m_waitlist;
    }


    void AddWinnings(std::string_view name, Chips amount)
    {
        m_winnings[std::string{ name }] += amount;
    }

    [[nodiscard]] Chips WinningsOf(std::string_view name) const
    {
        const auto it = m_winnings.find(std::string{ name });
        if (it == m_winnings.end())
        {
            return Chips{};
        }

        return it->second;
    }

    [[nodiscard]] bool HasWinnings(std::string_view name) const
    {
        return m_winnings.contains(std::string{ name });
    }

    [[nodiscard]] const std::map<std::string, Chips>& Winnings() const
    {
        return m_winnings;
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
        return std::accumulate(m_players.begin(), m_players.end(), Chips{},
            [](Chips sum, const auto& player) {
                return sum + Chips{ player->GetStack() };
            });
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
        const auto it = std::ranges::find_if(m_players, [name](const auto& player) {
            return player->GetName() == name;
            });

        return it != m_players.end() ? it->get() : nullptr;
    }

    [[nodiscard]] T* Find(int id)
    {
        const auto it = std::ranges::find_if(m_players, [id](const auto& player) {
            return player->GetId() == id;
            });

        return it != m_players.end() ? it->get() : nullptr;
    }

    [[nodiscard]] T* PlayerWithMaxStack()
    {
        const auto it = std::ranges::max_element(m_players, {}, [](const auto& player) {
            return player->GetStack();
            });

        return it != m_players.end() ? it->get() : nullptr;
    }

    [[nodiscard]] T* PlayerWithMinStack()
    {
        const auto it = std::ranges::min_element(m_players, {}, [](const auto& player) {
            return player->GetStack();
            });

        return it != m_players.end() ? it->get() : nullptr;
    }

    [[nodiscard]] std::size_t CountAboveBigBlind() const
    {
        const auto count = std::ranges::count_if(m_players, [this](const auto& player) {
            return player->GetStack() > m_bigBlind;
            });

        return static_cast<std::size_t>(count);
    }

    [[nodiscard]] std::vector<const T*> ActivePlayers() const
    {
        std::vector<const T*> result;

        const auto rawPointers =std::views::transform(m_players , [](const auto& player) -> 
            const T* {return player.get();});

        std::ranges::copy_if(rawPointers, std::back_inserter(result), [](const T* player) {
            return player->GetStack() > 0;
            });

        return result;
    }

    [[nodiscard]] std::vector<std::string> Names() const
    {
        std::vector<std::string> result;
        std::ranges::transform(m_players, std::back_inserter(result), [](const auto& player) {
            return std::string{ player->GetName() };
            });
        return result;
    }

    [[nodiscard]] std::vector<Chips> Stacks() const
    {
        std::vector<Chips> result;
        std::ranges::transform(m_players, std::back_inserter(result), [](const auto& player) {
            return Chips{ player->GetStack() };
            });
        return result;
    }

    void SortByStackDescending()
    {
        std::ranges::sort(m_players, [](const auto& left, const auto& right) {
            return left->GetStack() > right->GetStack();
            });
    }
    std::size_t RemoveBusted()
    {
        return std::erase_if(m_players, [](const auto& player) {
            return player->GetStack() <= 0;
            });
    }

    [[nodiscard]] bool AnyBusted() const
    {
        return std::ranges::any_of(m_players, [](const auto& player) {
            return player->GetStack() <= 0;
            });
    }



    [[nodiscard]] std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_players, {});
    }

    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(PlayerTable<U>& other)
    {
        auto released = other.ReleaseAll();
        std::ranges::move(released, std::back_inserter(m_players));
    }

    [[nodiscard]] const std::vector<std::unique_ptr<T>>& Players() const
    {
        return m_players;
    }

    [[nodiscard]] const std::string& GetName() const
    {
        return m_name;
    }

private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_players;

    std::list<std::string> m_waitlist;
    std::map<std::string, Chips> m_winnings;

    int m_bigBlind{ 100 };
};
