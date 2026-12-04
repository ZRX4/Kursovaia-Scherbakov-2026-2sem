#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <iosfwd>
#include "i_betting_strategy.hpp"

class BasePlayer 
{

public:
	//конструктор и вирт. деструктор
	BasePlayer(std::string_view name, int stack);
	BasePlayer(const BasePlayer& other);
	BasePlayer& operator=(const BasePlayer& other);

	BasePlayer(BasePlayer&&) noexcept			 = default;
	BasePlayer& operator=(BasePlayer&&) noexcept = default;

	virtual ~BasePlayer() noexcept;

	void SitDown(BasePlayer& other) const;

	void SetStrategy(std::unique_ptr<IBettingStrategy> strategy);
	

	//геттеры
	[[nodiscard]] std::string_view GetName() const;
	[[nodiscard]] int GetStack() const;
	[[nodiscard]] int GetId() const;
	[[nodiscard]] bool IsDealer() const;
	[[nodiscard]] std::shared_ptr<std::string> GetNickname() const;

	//виртуальные методы
	virtual std::string Describe() const;
	virtual std::string DecideAction() const = 0;
	virtual std::unique_ptr<BasePlayer> Clone() const = 0;

	static int NextId();

private:

	std::shared_ptr<std::string> m_nickname;
	inline static int s_lastId{ 0 };
	bool m_isDealer{ false };
	std::string m_name;
	int m_id{};
	int m_stack{};



//Защищенный метод для наследников
protected:
	std::unique_ptr<IBettingStrategy> m_strategy; // объект поведения
	std::string Header() const;

};

std::ostream& operator<<(std::ostream& out, const BasePlayer& player);
