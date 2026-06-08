#pragma once

#include <memory>
#include <functional>


// ループ時の挙動
enum class LoopType {
	Restart,		// 最初から再生し直す
	Yoyo,			// ループするたびに反転
	Incremental		// 終端値を加算しながらループする
};


// イージング関数の種類
enum class EaseType {
	Linear,

	InSine,
	OutSine,
	InOutSine,

	InQuad,
	OutQuad,
	InOutQuad,

	InCubic,
	OutCubic,
	InOutCubic,

	InQuart,
	OutQuart,
	InOutQuart,

	InQuint,
	OutQuint,
	InOutQuint,

	InExpo,
	OutExpo,
	InOutExpo,

	InCirc,
	OutCirc,
	InOutCirc,

	InElastic,
	OutElastic,
	InOutElastic,

	InBack,
	OutBack,
	InOutBack,

	InBounce,
	OutBounce,
	InOutBounce,

	Random,

	NumCount
};



class TweenBase {
public: // メンバ関数

	virtual ~TweenBase() = default;


	virtual void Update(float deltaTime) = 0;

	virtual std::unique_ptr<TweenBase> Clone() const = 0;


	// getter -----------------------------------

	bool IsActive() const {
		return m_isActive;
	}

	bool IsPlaying() const {
		return m_isPlaying;
	}

	bool IsComplete() const {
		return m_isComplete;
	}

	// ------------------------------------------


protected: // メンバ変数

	// フレンドクラス
	friend class Sequence;
	friend class EaseManager;

	// state
	bool m_isActive		= true;		// 有効か（Killされるとfalse）
	bool m_isPlaying	= true;		// 再生中か
	bool m_isComplete	= false;	// 完了したか
	bool m_isBackwards	= false;	// 逆再生中か（Yoyoループの折り返し時）
	bool m_isRelative	= false;	// 終端値を相対値として扱うか
	bool m_isInitialize = false;	// 初期化されたか（初回Updateでtrue）

	// param
	float m_position	 = 0.0f;	// 現在の再生位置（秒）
	float m_duration	 = 0.0f;	// 1ループの長さ（秒）
	int m_loops			 = 1;		// ループ回数（-1で無限）
	int m_completedLoops = 0;		// 完了したループ数

	// setting
	LoopType m_loopType  = LoopType::Restart;	// ループ時の挙動
	EaseType m_easeType  = EaseType::OutQuad;	// イージング関数の種類
	float m_delay		 = 0.0f;	// 再生開始前のディレイ（秒）
	float m_elapsedDelay = 0.0f;	// ディレイの経過時間（秒）
	bool m_delayComplete = false;	// ディレイが完了したか
	bool m_autoKill		 = true;	// 完了時に自動でKillするか

	// callBack
	std::function<void()> m_onPlay{};			// 再生開始時に呼び出される
	std::function<void()> m_onPause{};			// 一時停止時
	std::function<void()> m_onRewind{};			// 巻き戻し時
	std::function<void()> m_onStart{};			// アニメーション開始時
	std::function<void()> m_onUpdate{};			// 毎フレーム更新時
	std::function<void()> m_onStepComplete{};	// 各ループ終了時
	std::function<void()> m_onComplete{};		// 全ループ完了時
	std::function<void()> m_onKill{};			// Kill時


protected: // メンバ関数

	virtual void ApplyStartValue() = 0;

	virtual void ApplyEndValue() = 0;

	virtual void OnKillImpl() {
	}

};