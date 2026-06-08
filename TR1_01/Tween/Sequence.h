#pragma once

#include "Tween.h"
#include "Tweener.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <functional>
#include <cassert>


class Sequence: public Tween<Sequence> {
public: // メンバ関数

	Sequence() = default;
	~Sequence() override = default;
	Sequence(Sequence &&) = default;


	// Prepend: 先頭に追加 -------------------------------------------------

	// Tweener を先頭に追加する（既存要素の開始時刻をずらす）
	template<typename T>
	Sequence &Prepend(Tweener<T> tween);

	// Sequence をムーブして先頭に追加する
	Sequence &Prepend(Sequence &&seq);

	// Sequence をコピーして先頭に追加する（元の Sequence は保持される）
	Sequence &Prepend(const Sequence &seq);

	// -------------------------------------------------------------------


	// Append: 末尾に追加（順番に実行）----------------------------------------

	// Tweener を末尾に追加する（直前の Append の後ろに続けて実行）
	template<typename T>
	Sequence &Append(Tweener<T> tween);

	// Sequence をムーブして末尾に追加する
	Sequence &Append(Sequence &&seq);

	// Sequence をコピーして末尾に追加する（元の Sequence は保持される）
	Sequence &Append(const Sequence &seq);

	// -------------------------------------------------------------------


	// Join: 直前のAppendと同じ開始時刻に追加（並列実行）-------------------------

	// Tweener を直前の Append と同じ開始時刻に追加する（並列実行）
	template<typename T>
	Sequence &Join(Tweener<T> tween);

	// Sequence をムーブして直前の Append と並列実行する
	Sequence &Join(Sequence &&seq);

	// Sequence をコピーして直前の Append と並列実行する（元の Sequence は保持される）
	Sequence &Join(const Sequence &seq);

	// -------------------------------------------------------------------


	// Insert: 指定時刻に追加 -----------------------------------------------

	// 指定した時刻に Tweener を追加する（秒）
	template<typename T>
	Sequence &Insert(float atPosition, Tweener<T> tween);

	// 指定した時刻に Sequence をムーブして追加する
	Sequence &Insert(float atPosition, Sequence &&seq);

	// 指定した時刻に Sequence をコピーして追加する（元の Sequence は保持される）
	Sequence &Insert(float atPosition, const Sequence &seq);

	// -------------------------------------------------------------------

	
	// インターバルを先頭に追加
	Sequence &PrependInterval(float duration);

	// 空白時間を末尾に追加
	Sequence &AppendInterval(float duration);


private: // インナークラス

	struct SequenceElement {
		std::unique_ptr<TweenBase> tween{};
		float startTime	  = 0.0f;
		float elapsedTime = 0.0f;
	};


private: // メンバ変数

	std::vector<SequenceElement> m_elements{};

	float m_appendPosition		= 0.0f;	// 次の Append の挿入位置（秒）
	float m_lastAppendStartTime = 0.0f;	// 直前の Append の開始時刻（Join で参照する）


private: // メンバ関数

	std::unique_ptr<TweenBase> Clone() const override;

	Sequence &PrependImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDuration);

	Sequence &AppendImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDuration);

	Sequence &JoinImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDuration);

	Sequence &InsertImpl(float atPosition, std::unique_ptr<TweenBase> ptr, float delay, float totalDuration);

	void Update(float deltaTime) override;

	void ApplyStartValue() override;

	void ApplyEndValue() override;

	void OnKillImpl() override;

	void RewindChildren();

	void ShiftElements(float offset);

};



// inline func ====================================================================================

// prepend ---------------------------------------------------------------

template<typename T>
inline Sequence &Sequence::Prepend(Tweener<T> tween) {
	// 無限ループの禁止
	assert(tween.m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	float delay			  = tween.m_delay;
	float totalDur		  = tween.m_duration * tween.m_loops;
	tween.m_delay		  = 0.0f;
	tween.m_delayComplete = true;
	tween.m_autoKill	  = false;

	float offset	= delay + totalDur;
	float startTime = delay;

	ShiftElements(offset);
	m_elements.insert(m_elements.begin(), SequenceElement{ std::make_unique<Tweener<T>>(std::move(tween)), startTime, 0.0f });

	return *this;
}


inline Sequence &Sequence::Prepend(Sequence &&seq) {
	float delay	   = seq.m_delay;
	float totalDur = seq.m_duration * seq.m_loops;

	return PrependImpl(std::make_unique<Sequence>(std::move(seq)), delay, totalDur);
}


inline Sequence &Sequence::Prepend(const Sequence &seq) {
	return PrependImpl(seq.Clone(), seq.m_delay, seq.m_duration * seq.m_loops);
}


inline Sequence &Sequence::PrependImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDuration) {
	// 無限ループの禁止
	assert(ptr->m_loops != -1 && "Cannot add infinite-loop Sequence to Sequence");

	// 子のdelayを無効化
	ptr->m_delay		 = 0.0f;
	ptr->m_delayComplete = true;
	ptr->m_autoKill		 = false;

	float offset	= delay + totalDuration;
	float startTime = delay;

	ShiftElements(offset);
	m_elements.insert(m_elements.begin(), SequenceElement{ std::move(ptr), startTime, 0.0f });

	return *this;
}

// --------------------------------------------------------------- prepend



// append ----------------------------------------------------------------

template<typename T>
inline Sequence &Sequence::Append(Tweener<T> tween) {
	// 無限ループの禁止
	assert(tween.m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	float delay			  = tween.m_delay;
	float totalDur		  = tween.m_duration * tween.m_loops;
	tween.m_delay		  = 0.0f;
	tween.m_delayComplete = true;
	tween.m_autoKill	  = false;

	float startTime		  = m_appendPosition + delay;
	m_lastAppendStartTime = startTime;
	m_appendPosition	  = startTime + totalDur;
	this->m_duration	  = (std::max)(this->m_duration, m_appendPosition);

	m_elements.push_back(SequenceElement{ std::make_unique<Tweener<T>>(std::move(tween)), startTime, 0.0f });

	return *this;
}


inline Sequence &Sequence::Append(Sequence &&seq) {
	float delay	   = seq.m_delay;
	float totalDur = seq.m_duration * seq.m_loops;

	return AppendImpl(std::make_unique<Sequence>(std::move(seq)), delay, totalDur);
}


inline Sequence &Sequence::Append(const Sequence &seq) {
	return AppendImpl(seq.Clone(), seq.m_delay, seq.m_duration * seq.m_loops);
}


inline Sequence &Sequence::AppendImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDur) {
	// 無限ループの禁止
	assert(ptr->m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	ptr->m_delay		 = 0.0f;
	ptr->m_delayComplete = true;
	ptr->m_autoKill		 = false;

	float startTime		  = m_appendPosition + delay;
	m_lastAppendStartTime = startTime;
	m_appendPosition	  = startTime + totalDur;
	this->m_duration	  = (std::max)(this->m_duration, m_appendPosition);

	m_elements.push_back(SequenceElement{ std::move(ptr), startTime, 0.0f });

	return *this;
}

// ---------------------------------------------------------------- append



// join ------------------------------------------------------------------

template<typename T>
inline Sequence &Sequence::Join(Tweener<T> tween) {
	// 無限ループの禁止
	assert(tween.m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	float delay			  = tween.m_delay;
	float totalDur		  = tween.m_duration * tween.m_loops;
	tween.m_delay		  = 0.0f;
	tween.m_delayComplete = true;
	tween.m_autoKill	  = false;

	float startTime  = m_lastAppendStartTime + delay;
	this->m_duration = (std::max)(this->m_duration, startTime + totalDur);

	m_elements.push_back(SequenceElement{ std::make_unique<Tweener<T>>(std::move(tween)), startTime, 0.0f });

	return *this;
}


inline Sequence &Sequence::Join(Sequence &&seq) {
	float delay    = seq.m_delay;
	float totalDur = seq.m_duration * seq.m_loops;

	return JoinImpl(std::make_unique<Sequence>(std::move(seq)), delay, totalDur);
}


inline Sequence &Sequence::Join(const Sequence &seq) {
	return JoinImpl(seq.Clone(), seq.m_delay, seq.m_duration * seq.m_loops);
}


inline Sequence &Sequence::JoinImpl(std::unique_ptr<TweenBase> ptr, float delay, float totalDuration) {
	// 無限ループの禁止
	assert(ptr->m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	ptr->m_delay		 = 0.0f;
	ptr->m_delayComplete = true;
	ptr->m_autoKill		 = false;

	float startTime  = m_lastAppendStartTime + delay;
	this->m_duration = (std::max)(this->m_duration, startTime + totalDuration);

	m_elements.push_back(SequenceElement{ std::move(ptr), startTime, 0.0f });

	return *this;
}

// ------------------------------------------------------------------ join



// insert ----------------------------------------------------------------

template<typename T>
inline Sequence &Sequence::Insert(float atPosition, Tweener<T> tween) {
	// 無限ループの禁止
	assert(tween.m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	float delay			  = tween.m_delay;
	float totalDur		  = tween.m_duration * tween.m_loops;
	tween.m_delay		  = 0.0f;
	tween.m_delayComplete = true;
	tween.m_autoKill	  = false;

	float startTime  = atPosition + delay;
	this->m_duration = (std::max)(this->m_duration, startTime + totalDur);

	m_elements.push_back(SequenceElement{ std::make_unique<Tweener<T>>(std::move(tween)), startTime, 0.0f });

	return *this;
}


inline Sequence &Sequence::Insert(float atPosition, Sequence &&seq) {
	float delay    = seq.m_delay;
	float totalDur = seq.m_duration * seq.m_loops;

	return InsertImpl(atPosition, std::make_unique<Sequence>(std::move(seq)), delay, totalDur);
}


inline Sequence &Sequence::Insert(float atPosition, const Sequence &seq) {
	return InsertImpl(atPosition, seq.Clone(), seq.m_delay, seq.m_duration * seq.m_loops);
}


inline Sequence &Sequence::InsertImpl(float atPosition, std::unique_ptr<TweenBase> ptr, float delay, float totalDuration) {
	// 無限ループの禁止
	assert(ptr->m_loops != -1 && "Cannot add infinite-loop Tween to Sequence");

	// 子のdelayを無効化
	ptr->m_delay		 = 0.0f;
	ptr->m_delayComplete = true;
	ptr->m_autoKill		 = false;

	float startTime  = atPosition + delay;
	this->m_duration = (std::max)(this->m_duration, startTime + totalDuration);

	m_elements.push_back(SequenceElement{ std::move(ptr), startTime, 0.0f });

	return *this;
}

// ---------------------------------------------------------------- insert



inline Sequence &Sequence::PrependInterval(float duration) {
	ShiftElements(duration);

	return *this;
}


inline Sequence &Sequence::AppendInterval(float duration) {
	m_appendPosition += duration;
	this->m_duration  = (std::max)(this->m_duration, m_appendPosition);

	return *this;
}


inline std::unique_ptr<TweenBase> Sequence::Clone() const {
	Sequence copy{};

	// 親のコピー
	static_cast<TweenBase &>(copy) = static_cast<const TweenBase &>(*this);
	copy.m_appendPosition		   = (std::max)(this->m_appendPosition, this->m_duration);
	copy.m_lastAppendStartTime	   = this->m_lastAppendStartTime;

	// 子のコピー
	for (auto &elem : m_elements) {
		copy.m_elements.push_back(SequenceElement{ elem.tween->Clone(), elem.startTime, elem.elapsedTime });
	}

	return std::make_unique<Sequence>(std::move(copy));
}


inline void Sequence::Update(float deltaTime) {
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

		// アニメーション開始時コールバック
		if (this->m_onStart) {
			this->m_onStart();
		}
	}

	// 親の時間更新
	this->m_position += deltaTime;

	// 子の更新
	for (auto &elem : m_elements) {
		if (!elem.tween->m_isPlaying || elem.tween->m_isComplete) {
			continue;
		}
		if (this->m_position < elem.startTime) {
			continue;
		}

		float childElapsed = this->m_position - elem.startTime; // 子が開始してからの経過時間
		float childDelta   = childElapsed - elem.elapsedTime;	// 前フレームとの差分

		if (childDelta > 0.0f) {
			elem.elapsedTime = childElapsed;
			elem.tween->Update(childDelta);
		}
	}

	// 更新時コールバック
	if (this->m_onUpdate) {
		this->m_onUpdate();
	}

	// 親のループ処理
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

		// 子を初期値に戻す
		RewindChildren();
	}
}


inline void Sequence::ApplyStartValue() {
	RewindChildren();
}


inline void Sequence::ApplyEndValue() {
	for (auto &elem : m_elements) {
		if (!elem.tween->m_isActive || elem.tween->m_isComplete) {
			continue;
		}

		elem.tween->ApplyEndValue();
		elem.tween->m_isComplete = true;
		elem.tween->m_isPlaying  = false;

		// 各ループ完了時コールバック
		if (elem.tween->m_onStepComplete) {
			elem.tween->m_onStepComplete();
		}
		// 全ループ完了時コールバック
		if (elem.tween->m_onComplete) {
			elem.tween->m_onComplete();
		}
	}
}


inline void Sequence::OnKillImpl() {
	for (auto &elem : m_elements) {
		elem.tween->m_isActive  = false;

		// Kill時コールバック
		if (elem.tween->m_onKill) {
			elem.tween->m_onKill();
		}
	}
}


inline void Sequence::RewindChildren() {
	for (auto &elem : m_elements) {
		elem.tween->m_position		 = 0.0f;
		elem.tween->m_completedLoops = 0;
		elem.tween->m_isPlaying		 = true;
		elem.tween->m_isComplete	 = false;
		elem.tween->m_isBackwards	 = false;

		elem.elapsedTime = 0.0f;
	}

	// 逆順で初期値を適用
	for (int i = static_cast<int>(m_elements.size()) - 1; i >= 0; i--) {
        if (m_elements[i].tween->m_isInitialize) {
            m_elements[i].tween->ApplyStartValue();
        }
    }
}


inline void Sequence::ShiftElements(float offset) {
	for (auto &elem : m_elements) {
		elem.startTime += offset;
	}

	this->m_duration	  += offset;
	m_appendPosition	  += offset;
	m_lastAppendStartTime += offset;
}

// ==================================================================================== inline func
