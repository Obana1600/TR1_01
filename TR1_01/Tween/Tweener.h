#pragma once

#include "Tween.h"
#include "EaseManager.h"
#include <functional>
#include <type_traits>
#include <memory>


template<typename T>
using ParamType = std::conditional_t<std::is_arithmetic_v<T>, T, const T &>;

template<typename T>
using Getter = std::function<T()>;

template<typename T>
using Setter = std::function<void(ParamType<T>)>;



template <typename T>
class Tweener : public Tween<Tweener<T>> {
public: // メンバ関数

	Tweener(Getter<T> getter, Setter<T> setter, ParamType<T> endValue, float duration);

	~Tweener() override = default;


	// setting -----------------------------------------------------------

	// イージング関数を設定する
	Tweener<T> &SetEase(EaseType easeType);

	// ループ回数とループ時の挙動を設定する（-1で無限ループ）
	Tweener<T> &SetLoops(int loops, LoopType loopType);

	// 終端値を相対値として扱うかを設定設定する
	Tweener<T> &SetRelative(bool isRelative);

	// -------------------------------------------------------------------


private: // メンバ変数

	Getter<T> m_getter = nullptr;
	Setter<T> m_setter = nullptr;

	T m_startValue{};
	T m_endValue{};


private: // メンバ関数

	std::unique_ptr<TweenBase> Clone() const override;

	void Update(float deltaTime) override;

	void ApplyStartValue() override;

	void ApplyEndValue() override;

	T Lerp(ParamType<T> start, ParamType<T> end, float t);

};



// inline func ====================================================================================

template<typename T>
inline Tweener<T>::Tweener(Getter<T> getter, Setter<T> setter, ParamType<T> endValue, float duration) {
	m_getter		 = getter;
	m_setter		 = setter;
	m_endValue		 = endValue;
	this->m_duration = duration;
}



// setting ---------------------------------------------------------------

template<typename T>
inline Tweener<T> &Tweener<T>::SetEase(EaseType easeType) {
	this->m_easeType = easeType;

	return *this;
}


template<typename T>
inline Tweener<T> &Tweener<T>::SetLoops(int loops, LoopType loopType) {
	if (loops < -1) {
		this->m_loops = -1;
	} else if (loops == 0) {
		this->m_loops = 1;
	} else {
		this->m_loops = loops;
	}

	this->m_loopType = loopType;

	return *this;
}


template<typename T>
inline Tweener<T> &Tweener<T>::SetRelative(bool isRelative) {
	this->m_isRelative = isRelative;

	return *this;
}

// --------------------------------------------------------------- setting



template<typename T>
inline std::unique_ptr<TweenBase> Tweener<T>::Clone() const {
	return std::make_unique<Tweener<T>>(*this);
}


template<typename T>
inline void Tweener<T>::Update(float deltaTime) {
	// ディレイ
	if (!this->m_delayComplete) {
		this->m_elapsedDelay += deltaTime;

		if (this->m_elapsedDelay >= this->m_delay) {
			this->m_delayComplete = true;
		} else {
			return;
		}
	}

	// 初期化
	if (!this->m_isInitialize) {
		this->m_isInitialize = true;
		m_startValue = m_getter();

		if (this->m_isRelative) {
			m_endValue = m_startValue + m_endValue;
		}

		// アニメーション開始時コールバック
		if (this->m_onStart) {
			this->m_onStart();
		}
	}

	// 時間更新
	this->m_position += deltaTime;

	// イージング適用
	float evalPos = (std::min)(this->m_position, this->m_duration);
	float t		  = EaseManager::EvaluateUnclamped(*this, evalPos, this->m_duration);
	if (this->m_isBackwards) {
		t = 1.0f - t;
	}
	m_setter(Lerp(m_startValue, m_endValue, t));

	// 更新時コールバック
	if (this->m_onUpdate) {
		this->m_onUpdate();
	}

	// ループ処理
	if (this->m_position >= this->m_duration) {
		this->m_position = 0.0f;
		this->m_completedLoops++;

		// 無限ループでなく、ループ回数に達した
		if (this->m_loops != -1 && this->m_completedLoops >= this->m_loops) {
			this->Complete();

			return;
		}

		// 各ループ完了時コールバック
		if (this->m_onStepComplete) {
			this->m_onStepComplete();
		}

		// yoyoは方向を反転
		if (this->m_loopType == LoopType::Yoyo) {
			this->m_isBackwards = !this->m_isBackwards;
		}
	}
}


template<typename T>
inline void Tweener<T>::ApplyStartValue() {
	m_setter(m_startValue);
}


template<typename T>
inline void Tweener<T>::ApplyEndValue() {
	if (this->m_loopType == LoopType::Incremental && this->m_loops != -1) {
		m_setter(Lerp(m_startValue, m_endValue, static_cast<float>(this->m_loops)));
	} else {
		m_setter(this->m_isBackwards ? m_startValue : m_endValue);
	}
}


template<typename T>
inline T Tweener<T>::Lerp(ParamType<T> start, ParamType<T> end, float t) {
	return start + (end - start) * t;
}

// ==================================================================================== inline func
