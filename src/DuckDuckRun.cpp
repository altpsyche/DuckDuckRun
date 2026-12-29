// DuckDuckRun/src/DuckDuckRun.cpp
// Chapter 65b: The engine draws. What is left is the game.
// Chapter 66d: The game is a library, and the player starts it.
// Chapter 66f: A Tiny Complete Game — a duck has to cross the street.
// Chapter 66g: Life — nothing in the room stands still.
// Chapter 70d: Lists and Prefab References — lanes with cars that are different each time.

#include <VizEngine/Game.h>
#include <algorithm>
#include <cmath>
#include <optional>
#include <random>

using namespace VizEngine;  // Nobody includes this file, so the names cannot get in the way of others

// A message to the duck: a car is where you are
struct Hit
{
	float Speed = 0.0f;  // Of the car
};

// The player. It stands on cells of one meter, and hops from one to the next
struct Duck : public Behaviour
{
	float Height = 0.5f;   // Of a hop, in meters
	float HopTime = 0.2f;  // In seconds
	float Side = 5.0f;     // So far it can go to the left and to the right
	glm::vec3 HalfSize = glm::vec3(0.25f, 0.0f, 0.2f);  // For the cars. No height, because it stands on its position

	void OnStart() override
	{
		m_FirstRow = Get<Transform>().Position.z;
		m_Scale = Get<Transform>().Scale;
		Run(Play());
	}

	void OnHit(const Hit& hit, entt::entity)
	{
		if (IsHit) return;  // The car sends it in every step
		IsHit = true;
		StopAll();  // Also in the middle of a hop
		Stretch(1.0f);
		Run(Fly(hit.Speed));
	}

	bool IsHit = false;
	bool HasMoved = false;
	bool HasArrived = false;

private:
	// The camera looks along +z, so the right side of the picture is -x
	static glm::vec3 ReadStep()
	{
		const glm::vec2 wish = Engine::Get().GetActions().GetVector("Hop");
		if (glm::length(wish) < 0.5f) return glm::vec3(0.0f);
		if (std::abs(wish.x) > std::abs(wish.y))
			return glm::vec3(wish.x > 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f);
		return glm::vec3(0.0f, 0.0f, wish.y > 0.0f ? 1.0f : -1.0f);
	}

	// Higher and thinner, or lower and wider. The volume stays the same
	void Stretch(float height)
	{
		const float width = 1.0f / std::sqrt(height);
		Get<Transform>().Scale = m_Scale * glm::vec3(width, height, width);
	}

	// Breathes, and looks around
	void Wait(float time)
	{
		Stretch(1.0f + 0.03f * std::sin(5.0f * time));
		Get<Transform>().Rotation.y = m_Direction + 0.35f * std::sin(1.3f * time) * std::sin(0.7f * time);
	}

	Task Play()
	{
		m_Direction = Get<Transform>().Rotation.y;
		float waiting = 0.0f;
		while (!HasArrived)
		{
			co_await NextStep{};
			const glm::vec3 step = ReadStep();
			const glm::vec3 to = Get<Transform>().Position + step;
			if (step == glm::vec3(0.0f) || std::abs(to.x) > Side || to.z < m_FirstRow)
			{
				Wait(waiting += static_cast<float>(GameClock::StepTime));
				continue;
			}

			HasMoved = true;
			co_await Hop(step);
			HasArrived = Get<Transform>().Position.z > -0.5f;  // The rug begins there
			waiting = 0.0f;
			while (ReadStep() != glm::vec3(0.0f)) co_await NextStep{};  // One press, one hop
		}
	}

	Task Hop(glm::vec3 step)
	{
		const glm::vec3 from = Get<Transform>().Position;
		m_Direction = std::atan2(-step.z, step.x);  // The model looks along +x
		Get<Transform>().Rotation.y = m_Direction;
		for (float t = 0.0f; t < 1.0f; t += static_cast<float>(GameClock::StepTime) / HopTime)
		{
			Get<Transform>().Position = from + step * t;
			Get<Transform>().Position.y = from.y + Height * 4.0f * t * (1.0f - t);
			Stretch(1.0f + 0.25f * std::abs(1.0f - 2.0f * t));  // The faster, the longer. At the top, it is slow
			co_await NextStep{};
		}
		Get<Transform>().Position = from + step;  // Exactly on the cell again

		for (float t = 0.0f; t < 1.0f; t += static_cast<float>(GameClock::StepTime) / 0.1f)
		{
			Stretch(0.7f + 0.3f * t);  // It lands
			co_await NextStep{};
		}
		Stretch(1.0f);
	}

	// Back to the row where it has started, with two somersaults
	Task Fly(float speed)
	{
		const glm::vec3 from = Get<Transform>().Position;
		const glm::vec3 to(from.x + 0.5f * speed, 0.0f, m_FirstRow);
		for (float t = 0.0f; t < 1.0f; t += static_cast<float>(GameClock::StepTime) / 0.8f)
		{
			Get<Transform>().Position = glm::mix(from, to, t) + glm::vec3(0.0f, 2.0f * 4.0f * t * (1.0f - t), 0.0f);
			Get<Transform>().Rotation.z = glm::radians(720.0f) * t;
			co_await NextStep{};
		}
		Get<Transform>().Position = to;
		Get<Transform>().Rotation.z = 0.0f;
	}

	float m_FirstRow = 0.0f;
	float m_Direction = 0.0f;
	glm::vec3 m_Scale = glm::vec3(1.0f);
};

// Drives along x. At the end of its lane, it comes back on the other side
struct Car : public Behaviour
{
	float Speed = 2.0f;   // Meters per second. Negative: to -x
	float Range = 11.0f;  // Half of the lane
	glm::vec3 HalfSize = glm::vec3(0.8f, 0.5f, 0.4f);

	void OnFixedUpdate(float step) override
	{
		glm::vec3& position = Get<Transform>().Position;
		position.x += Speed * step;
		if (std::abs(position.x) > Range && position.x * Speed > 0.0f)
		{
			position.x -= std::copysign(2.0f * Range, Speed);
			GetScene().SkipSmoothing(GetEntity());  // It has not driven back through the picture
		}

		for (auto [entity, duck, transform] : GetScene().GetRegistry().view<Duck, Transform>().each())
		{
			const glm::vec3 distance = glm::abs(transform.Position - position);
			if (glm::all(glm::lessThan(distance, HalfSize + duck.HalfSize)))
				Messages::Send(GetScene(), entity, Hit{ Speed }, GetEntity());
		}
	}

	// For the editor: what hits the duck
	void DrawShape(const ShapeInput& input) const
	{
		const glm::mat4 place = glm::translate(glm::mat4(1.0f), glm::vec3(input.Matrix[3]));
		input.Lines.Box(glm::scale(place, 2.0f * HalfSize), glm::vec4(1.0f, 0.3f, 0.2f, 1.0f));
	}
};

// Creates the cars of one row when the level starts. They come at random, from a list of prefabs
struct Lane : public Behaviour
{
	std::vector<std::shared_ptr<const Prefab>> Cars;  // More often in the list, more often in the street
	float Speed = 3.0f;    // Of all of them. Negative: to -x
	float MinGap = 4.0f;   // In meters, from the middle of a car to the next one
	float MaxGap = 8.0f;

	void OnStart() override
	{
		if (Cars.empty()) return;
		static std::mt19937 s_Random{ std::random_device{}() };
		std::uniform_int_distribution<size_t> pickCar(0, Cars.size() - 1);
		std::uniform_real_distribution<float> pickGap(MinGap, std::max(MinGap, MaxGap));

		const float range = Car().Range;
		const float first = -range + pickGap(s_Random) - MinGap;
		// The last car is also the one before the first, because it comes back on the other side
		for (float x = first; x <= first + 2.0f * range - MinGap; x += pickGap(s_Random))
		{
			const entt::entity entity = AddPrefab(GetScene(), Cars[pickCar(s_Random)]);
			Car* car = Find<Car>(entity);
			if (!car) continue;  // The prefab is missing, or it is no car
			car->Speed = Speed;
			Transform& transform = *Find<Transform>(entity);
			transform.Position = Get<Transform>().Position + glm::vec3(x, 0.0f, 0.0f);
			transform.Rotation.y = Speed < 0.0f ? glm::radians(180.0f) : 0.0f;
			GetScene().GetRegistry().emplace<Transient>(entity);  // Not in a file, or the lane would create them twice
		}
	}

	// For the editor, where the lane has no cars: the way of the cars, and the smallest and the largest gap
	void DrawShape(const ShapeInput& input) const
	{
		const glm::vec3 center(input.Matrix[3]);
		const float range = Car().Range;
		const float direction = Speed < 0.0f ? -1.0f : 1.0f;
		const glm::vec3 start = center - glm::vec3(direction * range, 0.0f, 0.0f);
		const glm::vec4 yellow(1.0f, 0.8f, 0.2f, 1.0f);
		input.Lines.Line(start, start + glm::vec3(direction * 2.0f * range, 0.0f, 0.0f), yellow);
		input.Lines.Arrow(center, center + glm::vec3(0.5f * Speed, 0.0f, 0.0f), yellow);  // So far in half a second
		for (float gap : { MinGap, MaxGap })
		{
			const glm::vec3 place = start + glm::vec3(direction * gap, 0.0f, 0.0f);
			input.Lines.Line(place - glm::vec3(0.0f, 0.0f, 0.4f), place + glm::vec3(0.0f, 0.0f, 0.4f), yellow);
		}
	}
};

// Waits on the rug for the duck, and is happy when it comes
struct Duckling : public Behaviour
{
	void OnStart() override
	{
		m_Scale = Get<Transform>().Scale;
		m_Time = Get<Transform>().Position.x;  // Not all three at the same time
	}

	void OnUpdate(float deltaTime) override
	{
		Transform& transform = Get<Transform>();
		bool isHappy = false;
		for (auto [entity, duck, place] : GetScene().GetRegistry().view<Duck, Transform>().each())
		{
			isHappy = duck.HasArrived;
			transform.Rotation.y = std::atan2(transform.Position.z - place.Position.z, place.Position.x - transform.Position.x);
		}

		m_Time += deltaTime * (isHappy ? 9.0f : 3.0f);
		const bool isRestless = std::sin(0.23f * m_Time) > 0.5f;
		const float jump = (isHappy ? 1.0f : isRestless ? 0.4f : 0.0f) * std::max(0.0f, std::sin(m_Time));
		transform.Position.y = 0.45f * jump;

		const float height = 1.0f + 0.25f * jump + 0.03f * std::sin(1.5f * m_Time);
		transform.Scale = m_Scale * glm::vec3(1.0f / std::sqrt(height), height, 1.0f / std::sqrt(height));
	}

private:
	float m_Time = 0.0f;
	glm::vec3 m_Scale = glm::vec3(1.0f);
};

// Moves a little around the place that it has in the file
struct Sway : public Behaviour
{
	glm::vec3 Move = glm::vec3(0.0f);  // In meters
	glm::vec3 Turn = glm::vec3(0.0f);  // In radians, in the file in degrees
	float Speed = 1.0f;

	void OnStart() override
	{
		m_Position = Get<Transform>().Position;
		m_Rotation = Get<Transform>().Rotation;
		m_Time = static_cast<float>(entt::to_integral(GetEntity()) % 100);  // Each one begins somewhere else
	}

	void OnUpdate(float deltaTime) override
	{
		m_Time += deltaTime * Speed;
		const float wave = std::sin(m_Time) + 0.5f * std::sin(2.3f * m_Time);
		Get<Transform>().Position = m_Position + Move * wave;
		Get<Transform>().Rotation = m_Rotation + Turn * wave;
	}

private:
	float m_Time = 0.0f;
	glm::vec3 m_Position = glm::vec3(0.0f);
	glm::vec3 m_Rotation = glm::vec3(0.0f);
};

// The light of a flame. Two waves that do not fit together never look the same
struct Flicker : public Behaviour
{
	float Strength = 0.12f;  // Part of the light

	void OnStart() override { m_Diffuse = Get<PointLight>().Diffuse; }

	void OnUpdate(float deltaTime) override
	{
		m_Time += deltaTime;
		const float wave = std::sin(9.0f * m_Time) * std::sin(5.3f * m_Time) + 0.5f * std::sin(23.0f * m_Time);
		Get<PointLight>().Diffuse = m_Diffuse * (1.0f + Strength * wave);
	}

private:
	float m_Time = 0.0f;
	glm::vec3 m_Diffuse = glm::vec3(0.0f);
};

// The camera goes a part of the way with the duck, and shakes when a car hits it
struct FollowDuck : public Behaviour
{
	float Part = 0.35f;   // 0: stands still, 1: the duck stays at its place in the picture
	float Shake = 0.25f;  // In meters

	void OnStart() override { m_Home = Get<Transform>().Position; }

	void OnUpdate(float deltaTime) override
	{
		for (auto [entity, duck, place] : GetScene().GetRegistry().view<Duck, Transform>().each())
		{
			const glm::vec3 position(place.Position.x, 0.0f, place.Position.z);
			if (!m_Start) m_Start = position;
			if (!duck.IsHit)
				m_Way += (Part * (position - *m_Start) - m_Way) * (1.0f - std::exp(-3.0f * deltaTime));
			else
				m_SinceHit += deltaTime;
		}

		const float shake = m_SinceHit > 0.0f ? Shake * std::exp(-6.0f * m_SinceHit) : 0.0f;
		Get<Transform>().Position = m_Home + m_Way
			+ shake * glm::vec3(std::sin(61.0f * m_SinceHit), std::sin(47.0f * m_SinceHit), 0.0f);
	}

private:
	glm::vec3 m_Home = glm::vec3(0.0f);
	std::optional<glm::vec3> m_Start;
	glm::vec3 m_Way = glm::vec3(0.0f);
	float m_SinceHit = 0.0f;
};

// The rules of the game, from top to bottom
struct Level : public Behaviour
{
	SceneLink Next;  // The next level. Empty: this is the last one

	void OnStart() override { Run(Play()); }

	void OnUpdate(float) override
	{
		GameClock& clock = Engine::Get().GetClock();
		if (Engine::Get().GetActions().IsPressed("Pause")) clock.SetPaused(!clock.IsPaused());

		const std::string text = clock.IsPaused() ? "Pause. Escape: go on" : m_Text;
		if (text.empty()) return;
		UIManager& ui = Engine::Get().GetUIManager();
		ui.StartOverlay("Game");
		ui.Text("%s", text.c_str());
		ui.EndWindow();
	}

private:
	Task Play()
	{
		const entt::entity player = GetScene().GetRegistry().view<Duck>().front();
		if (player == entt::null) co_return;  // A scene without a duck
		const auto duck = [this, player]() -> const Duck& { return *Find<Duck>(player); };

		m_Text = "Hop to the rug: W A S D or the arrow keys";
		co_await Until{ [=] { return duck().HasMoved; } };
		m_Text.clear();

		co_await Until{ [=] { return duck().IsHit || duck().HasArrived; } };
		SceneRuntime& runtime = Engine::Get().GetSceneRuntime();
		if (duck().IsHit)
		{
			s_Tries++;
			m_Text = "Ouch!";
			co_await Seconds{ 1.2f };
			runtime.SwitchScene(runtime.GetScenePath());
		}
		else if (!Next.Path.empty())
		{
			m_Text = "You made it!";
			co_await Seconds{ 1.2f };
			runtime.SwitchScene(Next.Path);
		}
		else
		{
			m_Text = "You win! Tries: " + std::to_string(s_Tries) + ". Space: play again";
			co_await Until{ [] { return Engine::Get().GetActions().IsPressed("Start"); } };
			s_Tries = 1;
			runtime.SwitchScene(Paths::GetStartScene());
		}
	}

	std::string m_Text;
	static inline int s_Tries = 1;  // Not in the scene, because the scene goes with every try
};

VP_GAME(SceneRuntime&)
{
	ComponentRegistry::Register<Duck>("Duck")
		.Field("Height", &Duck::Height, { 0.0f, 3.0f })
		.Field("HopTime", &Duck::HopTime, { 0.05f, 2.0f })
		.Field("Side", &Duck::Side, { 0.0f, 20.0f })
		.Receives<&Duck::OnHit>();
	ComponentRegistry::Register<Car>("Car")
		.Field("Speed", &Car::Speed, { -10.0f, 10.0f })
		.Field("Range", &Car::Range, { 1.0f, 50.0f })
		.Shape<&Car::DrawShape>()
		.Icon("\xEF\x86\xB9");  // f1b9 car
	ComponentRegistry::Register<Lane>("Lane")
		.Field("Cars", &Lane::Cars)
		.Field("Speed", &Lane::Speed, { -10.0f, 10.0f })
		.Field("MinGap", &Lane::MinGap, { 2.0f, 20.0f })
		.Field("MaxGap", &Lane::MaxGap, { 2.0f, 20.0f })
		.Shape<&Lane::DrawShape>()
		.Icon("\xEF\x80\x98");  // f018 road
	ComponentRegistry::Register<Duckling>("Duckling");
	ComponentRegistry::Register<Sway>("Sway")
		.Field("Move", &Sway::Move)
		.Degrees("Turn", &Sway::Turn)
		.Field("Speed", &Sway::Speed, { 0.0f, 50.0f });
	ComponentRegistry::Register<Flicker>("Flicker")
		.Field("Strength", &Flicker::Strength, { 0.0f, 1.0f });
	ComponentRegistry::Register<FollowDuck>("FollowDuck")
		.Field("Part", &FollowDuck::Part, { 0.0f, 1.0f })
		.Field("Shake", &FollowDuck::Shake, { 0.0f, 1.0f });
	ComponentRegistry::Register<Level>("Level")
		.Field("Next", &Level::Next);
}
