#pragma once

#include "TweenBase.h"
#include <memory>
#include <functional>


template<typename Derived>
class Tween: public TweenBase {
public: // メンバ関数

	~Tween() override = default;


	// control -----------------------------------------------------------

	// 再生を開始する
	Derived &Play();

	// 再生を一時停止する
	Derived &Pause();

	// 即座に完了させる
	Derived &Complete();

	// 強制終了する
	Derived &Kill(bool callComplete = false);

	// 最初から再生し直す
	Derived &Restart(bool includeDelay = true);

	// 再生位置を先頭に戻す
	Derived &Rewind(bool includeDelay = true);

	// -------------------------------------------------------------------


	// setting -----------------------------------------------------------

	// 再生開始前のディレイを設定する（秒）
	Derived &SetDelay(float delay);

	// ループ回数を設定する（-1で無限ループ）
	Derived &SetLoops(int loops);

	// 完了時に自動でKillするかを設定する
	Derived &SetAutoKill(bool autoKill);

	// -------------------------------------------------------------------


	// callback ----------------------------------------------------------

	// 再生開始時のコールバックを設定する
	Derived &OnPlay(std::function<void()> action);

	// 一時停止時のコールバックを設定する
	Derived &OnPause(std::function<void()> action);

	// 巻き戻し時のコールバックを設定する
	Derived &OnRewind(std::function<void()> action);

	// アニメーション開始時のコールバックを設定する
	Derived &OnStart(std::function<void()> action);

	// 毎フレーム更新時のコールバックを設定する
	Derived &OnUpdate(std::function<void()> action);

	// 各ループ完了ごとのコールバックを設定する
	Derived &OnStepComplete(std::function<void()> action);

	// 全ループ完了時のコールバックを設定する
	Derived &OnComplete(std::function<void()> action);

	// Kill時のコールバックを設定する
	Derived &OnKill(std::function<void()> action);

	// -------------------------------------------------------------------


protected: // メンバ関数

	std::unique_ptr<TweenBase> Clone() const override = 0;

	void Update(float deltaTime) override = 0;

	void ApplyStartValue() override = 0;

	void ApplyEndValue() override = 0;


private: // メンバ関数

	Derived &Self() {
		return static_cast<Derived &>(*this);
	}

};



// inline func ====================================================================================

// control ---------------------------------------------------------------

template<typename Derived>
inline Derived &Tween<Derived>::Play() {
	if (!m_isActive) {
		return Self();
	}

	m_isPlaying = true;

	// 再生時コールバック
	if (m_onPlay) {
		m_onPlay();
	}

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::Pause() {
	if (!m_isActive) {
		return Self();
	}

	m_isPlaying = false;

	// 一時停止時コールバック
	if (m_onPause) {
		m_onPause();
	}

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::Complete() {
	if (!m_isActive) {
		return Self();
	}
	if (m_loops == -1) {
		return Self();
	}

	ApplyEndValue();
	m_isComplete = true;
	m_isPlaying	 = false;

	// 各ループ完了時コールバック
	if (m_onStepComplete) {
		m_onStepComplete();
	}
	// 全ループ完了時コールバック
	if (m_onComplete) {
		m_onComplete();
	}

	if (m_autoKill) {
		Kill(false);
	}

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::Kill(bool callComplete) {
	if (!m_isActive) {
		return Self();
	}

	if (callComplete) {
		Complete();
		return Self();
	}

	m_isActive = false;

	OnKillImpl();

	// Kill時コールバック
	if (m_onKill) {
		m_onKill();
	}

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::Restart(bool includeDelay) {
	Rewind(includeDelay);
	Play();

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::Rewind(bool includeDelay) {
	if (!m_isActive) {
		return Self();
	}

	bool rewinded = false;

	// ディレイの処理
	if (m_delay > 0.0f) {
		if (includeDelay) {
			rewinded		= m_elapsedDelay > 0.0f;
			m_elapsedDelay	= 0.0f;
			m_delayComplete = false;
		} else {
			rewinded		= !m_delayComplete;
			m_elapsedDelay  = m_delay;
			m_delayComplete = true;
		}
	}

	// すでに巻き戻されたか判定
	if (m_position > 0.0f || m_completedLoops > 0) {
		rewinded = true;
	}

	m_position		 = 0.0f;
	m_completedLoops = 0;
	m_isPlaying		 = false;
	m_isComplete	 = false;
	m_isBackwards	 = false;

	// 初期値を適用
	if (m_isInitialize) {
		ApplyStartValue();
	}

	// 巻き戻し時コールバック
	if (rewinded && m_onRewind) {
		m_onRewind();
	}

	return Self();
}

// --------------------------------------------------------------- control


// setting ---------------------------------------------------------------

template<typename Derived>
inline Derived &Tween<Derived>::SetDelay(float delay) {
	m_delay			= delay;
	m_delayComplete = m_delay <= 0.0f;

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::SetLoops(int loops) {
	if (loops < -1) {
		m_loops = -1;
	} else if (loops == 0) {
		m_loops = 1;
	} else {
		m_loops = loops;
	}

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::SetAutoKill(bool autoKill) {
	m_autoKill = autoKill;

	return Self();
}

// --------------------------------------------------------------- setting


// callBack --------------------------------------------------------------

template<typename Derived>
inline Derived &Tween<Derived>::OnPlay(std::function<void()> action) {
	m_onPlay = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnPause(std::function<void()> action) {
	m_onPause = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnRewind(std::function<void()> action) {
	m_onRewind = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnStart(std::function<void()> action) {
	m_onStart = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnUpdate(std::function<void()> action) {
	m_onUpdate = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnStepComplete(std::function<void()> action) {
	m_onStepComplete = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnComplete(std::function<void()> action) {
	m_onComplete = std::move(action);

	return Self();
}


template<typename Derived>
inline Derived &Tween<Derived>::OnKill(std::function<void()> action) {
	m_onKill = std::move(action);

	return Self();
}

// -------------------------------------------------------------- callBack

// ==================================================================================== inline func